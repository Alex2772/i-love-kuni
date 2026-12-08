#pragma once

#include <AUI/Common/AString.h>
#include <AUI/Common/SharedPtr.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <utility>
#include <vector>

namespace kn {

/// One choice the player made. The text guards replay against story edits.
struct ChoiceRecord {
    uint32_t index = 0;
    AString text;
    bool operator==(const ChoiceRecord&) const = default;
};

/**
 * @brief The choices of a Position: a list of ChoiceRecord that is copied in O(1).
 * @details
 * Every page of the history log keeps the position it starts at (PageRecord::start), and a long route has hundreds of
 * pages with a hundred choices each: as plain vectors, the copies of one playthrough grew with pages × choices and were
 * the most of its time. Here the copies share one append-only buffer, each sees its own prefix of it. An append at the
 * end of the buffer goes in place; an append behind someone else's (the log of a copy that went another way) copies
 * the prefix first. A slot is written once, by whoever claims it, so copies on several threads are safe (kn::explore).
 */
class ChoiceLog {
    class Buffer {
    public:
        [[nodiscard]] const ChoiceRecord& operator[](size_t i) const {
            const auto [segment, offset] = locate(i);
            return mSegments[segment][offset];
        }

        /// Puts `record` at `at` if that is the end of the buffer (nobody claimed the slot yet); false: it is taken,
        /// `record` is left as it was.
        [[nodiscard]] bool tryAppend(size_t at, ChoiceRecord&& record) {
            if (size_t expected = at; !mClaimed.compare_exchange_strong(expected, at + 1, std::memory_order_acq_rel)) return false;
            const auto [segment, offset] = locate(at);
            if (offset == 0) mSegments[segment] = std::make_unique<ChoiceRecord[]>(size_t(1) << segment);
            mSegments[segment][offset] = std::move(record);
            return true;
        }

    private:
        /// Segment k holds 2^k slots, so the slots never move and a new one never touches the old ones.
        static constexpr std::pair<size_t, size_t> locate(size_t i) {
            const auto segment = size_t(std::bit_width(i + 1)) - 1;
            return { segment, i + 1 - (size_t(1) << segment) };
        }

        std::atomic<size_t> mClaimed = 0;
        std::array<std::unique_ptr<ChoiceRecord[]>, 64> mSegments;
    };

public:
    using value_type = ChoiceRecord;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;
    using reference = const ChoiceRecord&;
    using const_reference = const ChoiceRecord&;

    class Iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = ChoiceRecord;
        using difference_type = std::ptrdiff_t;
        using pointer = const ChoiceRecord*;
        using reference = const ChoiceRecord&;

        Iterator() = default;
        Iterator(const Buffer* buffer, size_t index) : mBuffer(buffer), mIndex(index) {}

        reference operator*() const { return (*mBuffer)[mIndex]; }
        pointer operator->() const { return &**this; }
        reference operator[](difference_type n) const { return *(*this + n); }
        Iterator& operator++() { return *this += 1; }
        Iterator operator++(int) { return std::exchange(*this, *this + 1); }
        Iterator& operator--() { return *this -= 1; }
        Iterator operator--(int) { return std::exchange(*this, *this - 1); }
        Iterator& operator+=(difference_type n) {
            mIndex = size_t(difference_type(mIndex) + n);
            return *this;
        }
        Iterator& operator-=(difference_type n) { return *this += -n; }
        friend Iterator operator+(Iterator i, difference_type n) { return i += n; }
        friend Iterator operator+(difference_type n, Iterator i) { return i += n; }
        friend Iterator operator-(Iterator i, difference_type n) { return i -= n; }
        friend difference_type operator-(const Iterator& a, const Iterator& b) { return difference_type(a.mIndex) - difference_type(b.mIndex); }
        bool operator==(const Iterator& o) const noexcept { return mIndex == o.mIndex; }
        auto operator<=>(const Iterator& o) const noexcept { return mIndex <=> o.mIndex; }

    private:
        const Buffer* mBuffer = nullptr;
        size_t mIndex = 0;
    };
    using iterator = Iterator;
    using const_iterator = Iterator;

    ChoiceLog() = default;
    ChoiceLog(std::initializer_list<ChoiceRecord> records) {
        for (const auto& r : records) push_back(r);
    }
    ChoiceLog(const std::vector<ChoiceRecord>& records) {
        for (const auto& r : records) push_back(r);
    }
    /// A plain vector for the code that keeps one (GameWindow::EditedPage).
    operator std::vector<ChoiceRecord>() const { return { begin(), end() }; }

    [[nodiscard]] size_t size() const noexcept { return mSize; }
    [[nodiscard]] bool empty() const noexcept { return mSize == 0; }
    [[nodiscard]] const ChoiceRecord& operator[](size_t i) const { return (*mBuffer)[i]; }
    [[nodiscard]] const ChoiceRecord& front() const { return (*this)[0]; }
    [[nodiscard]] const ChoiceRecord& back() const { return (*this)[mSize - 1]; }
    [[nodiscard]] Iterator begin() const noexcept { return { mBuffer.get(), 0 }; }
    [[nodiscard]] Iterator end() const noexcept { return { mBuffer.get(), mSize }; }

    void push_back(ChoiceRecord record) {
        if (mBuffer && mBuffer->tryAppend(mSize, std::move(record))) {
            ++mSize;
            return;
        }
        // a fresh log, or another copy appended past this one's prefix: a buffer of its own
        auto own = _new<Buffer>();
        for (size_t i = 0; i < mSize; ++i) (void) own->tryAppend(i, ChoiceRecord((*this)[i]));
        (void) own->tryAppend(mSize, std::move(record));
        mBuffer = std::move(own);
        ++mSize;
    }

    void resize(size_t size) {
        if (size <= mSize) {
            mSize = size;   // the slots behind stay in the buffer for the copies that see them
            return;
        }
        while (mSize < size) push_back({});
    }

    void clear() noexcept {
        mBuffer = nullptr;
        mSize = 0;
    }

    bool operator==(const ChoiceLog& o) const { return mSize == o.mSize && std::equal(begin(), end(), o.begin()); }
    friend bool operator==(const ChoiceLog& log, const std::vector<ChoiceRecord>& v) {
        return log.size() == v.size() && std::equal(log.begin(), log.end(), v.begin());
    }

private:
    _<Buffer> mBuffer;
    size_t mSize = 0;
};

}   // namespace kn
