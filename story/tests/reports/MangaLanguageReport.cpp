// How much of the manga visual language each part of the story uses: motion and emotion effects (manpu: hearts,
// dots, sparkles ...), sound effects, shaped panels, close-ups, pauses and breaths between text boxes (`join`, explicit
// placement), splash pages, monotony of layouts. The author hand-polished the prologue, chapter 1 and chapter 2: they are
// the BASELINE; a part that falls far below it is listed as a lag. Numbers do not replace the reader (the review reads
// the same things by eye); they make the lag visible without the author's eye.
//
// Always passes. KN_MANGA_REPORT=<file.md> writes the table (tools/review/manga_report.sh does that).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>

#include "infra/SharedWalk.h"

#include <cstdlib>
#include <fstream>
#include <map>
#include <set>
#include <sstream>

namespace {

struct Stats {
    size_t pages = 0, panels = 0, shaped = 0, closeups = 0, splash = 0, sameAsPrevious = 0;
    size_t fx = 0, manpu = 0, bubbles = 0, sfx = 0, thought = 0, shout = 0, whisper = 0, joined = 0, placed = 0, longText = 0;
    size_t textLen = 0;
};

/// "02_world/01_wedding/Mei.cpp:19" -> "02_world"; the act of the scene is the part of the story
std::string partOf(const kn::Page& page) {
    for (const auto& p : page.panels) {
        if (p.origin.empty()) continue;
        std::string s = p.origin.toStdString();
        if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
        return s.substr(0, s.find('/'));
    }
    return "?";
}

std::string layoutOf(const kn::Page& page) {
    std::ostringstream o;
    for (const auto& p : page.panels) o << int(p.rect.x * 100) << "," << int(p.rect.y * 100) << "," << int(p.rect.w * 100) << "," << int(p.rect.h * 100) << ";";
    return o.str();
}

struct Collector {
    std::shared_ptr<std::map<std::string, Stats>> stats = std::make_shared<std::map<std::string, Stats>>();
    std::shared_ptr<std::set<std::string>> seenPages = std::make_shared<std::set<std::string>>();
    std::shared_ptr<std::map<std::string, std::string>> previousLayout = std::make_shared<std::map<std::string, std::string>>();

    /// Final states only: a page is counted once, when the next page starts; the check sees every click, so the last
    /// state of each distinct page is kept and counted at the end by `finish`.
    std::shared_ptr<std::map<std::string, kn::Page>> latest = std::make_shared<std::map<std::string, kn::Page>>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (page.isVn() || page.chapterTitle || page.panels.empty()) return {};
        std::string key;
        for (const auto& p : page.panels) key += p.origin.toStdString() + ";";
        // the same page reached with more panels/bubbles replaces its earlier state (prefix keys are different, so the
        // key is the origin of the FIRST panel plus the branch's panel count at the end: keep the largest)
        const std::string first = page.panels.front().origin.toStdString();
        auto it = latest->find(first);
        size_t bubbles = 0;
        for (const auto& p : page.panels) bubbles += p.bubbles.size();
        auto count = [](const kn::Page& pg) { size_t n = pg.panels.size() * 1000; for (const auto& p : pg.panels) n += p.bubbles.size(); return n; };
        if (it == latest->end() || count(page) >= count(it->second)) (*latest)[first] = page;
        return {};
    }

    void finish() const {
        std::string prev;
        for (const auto& [first, page] : *latest) {
            auto& s = (*stats)[partOf(page)];
            ++s.pages;
            const auto layout = layoutOf(page);
            if (layout == prev) ++s.sameAsPrevious;
            prev = layout;
            if (page.panels.size() == 1 && page.panels[0].rect.h * page.panels[0].rect.w >= 0.85f) ++s.splash;
            for (const auto& p : page.panels) {
                ++s.panels;
                if (!p.quad.isRect()) ++s.shaped;
                if (p.zoom >= 1.5f) ++s.closeups;
                for (auto f : p.fx) {
                    ++s.fx;
                    if (f == kn::Fx::HEARTS || f == kn::Fx::DOTS || f == kn::Fx::SPARKLE || f == kn::Fx::FLASH || f == kn::Fx::SWEAT || f == kn::Fx::VEIN || f == kn::Fx::GLOOM) ++s.manpu;
                }
                for (const auto& b : p.bubbles) {
                    ++s.bubbles;
                    s.textLen += b.text.length();
                    if (b.text.length() > 90) ++s.longText;
                    if (b.kind == kn::BubbleKind::SFX) ++s.sfx;
                    if (b.kind == kn::BubbleKind::THOUGHT) ++s.thought;
                    if (b.kind == kn::BubbleKind::SHOUT) ++s.shout;
                    if (b.kind == kn::BubbleKind::WHISPER) ++s.whisper;
                    if (b.join) ++s.joined;
                    if (b.at) ++s.placed;
                }
            }
        }
    }
};

double per(size_t n, size_t d) { return d ? double(n) / double(d) : 0.0; }

}   // namespace

static const Collector& collector() {
    static const Collector c;
    return c;
}

const size_t MANGA = walk::add("Story.MangaLanguageReport", [] { return kn::ExploreCheck(collector()); });

TEST(Story, MangaLanguageReport) {
    walk::reports(MANGA);
    const auto& c = collector();
    c.finish();

    // (name, value per part, what it is about)
    struct Metric { const char* name; const char* about; double (*get)(const Stats&); };
    static const Metric METRICS[] = {
        { "effects/page", "fx: dots, hearts, sparkles, vignette, focus, rain", [](const Stats& s) { return per(s.fx, s.pages); } },
        { "manpu/page", "emotion marks only (hearts, dots, sparkles, flash)", [](const Stats& s) { return per(s.manpu, s.pages); } },
        { "sfx/page", "sound-effect lettering", [](const Stats& s) { return per(s.sfx, s.pages); } },
        { "shaped panels %", "non-rectangular panels", [](const Stats& s) { return 100 * per(s.shaped, s.panels); } },
        { "close-ups %", "zoom >= 1.5", [](const Stats& s) { return 100 * per(s.closeups, s.panels); } },
        { "joined boxes %", "breaths / long lines split into several boxes", [](const Stats& s) { return 100 * per(s.joined, s.bubbles); } },
        { "placed boxes %", "text boxes the author placed by hand (pauses, spacing)", [](const Stats& s) { return 100 * per(s.placed, s.bubbles); } },
        { "thought+shout+whisper %", "bubble kinds other than speech/narration", [](const Stats& s) { return 100 * per(s.thought + s.shout + s.whisper, s.bubbles); } },
        { "long boxes % (>90 chars)", "walls of text (lower is better)", [](const Stats& s) { return 100 * per(s.longText, s.bubbles); } },
        { "splash pages %", "one panel across the page", [](const Stats& s) { return 100 * per(s.splash, s.pages); } },
        { "same layout as previous %", "monotony (lower is better)", [](const Stats& s) { return 100 * per(s.sameAsPrevious, s.pages); } },
        { "panels/page", "", [](const Stats& s) { return per(s.panels, s.pages); } },
    };
    // baseline: the hand-polished parts
    Stats base;
    for (const char* b : { "00_prologue", "01_meeting" }) {
        if (!c.stats->count(b)) continue;
        const auto& s = c.stats->at(b);
        base.pages += s.pages; base.panels += s.panels; base.shaped += s.shaped; base.closeups += s.closeups;
        base.splash += s.splash; base.sameAsPrevious += s.sameAsPrevious; base.fx += s.fx; base.manpu += s.manpu;
        base.bubbles += s.bubbles; base.sfx += s.sfx; base.thought += s.thought; base.shout += s.shout;
        base.whisper += s.whisper; base.joined += s.joined; base.placed += s.placed; base.longText += s.longText;
    }
    std::ostringstream md;
    md << "# Манга-язык по частям истории\n\nБаза (эталон, вручную): prologue + ch1 + ch2. Ячейка `×0.4` = 40% от базы; "
          "помечены **жирным**, если отстают меньше чем на 60% базы (для «ниже лучше» метрик: хуже в 1.67 раза).\n\n| часть | страниц |";
    for (const auto& m : METRICS) md << " " << m.name << " |";
    md << "\n| --- | --- |";
    for (size_t i = 0; i < std::size(METRICS); ++i) md << " --- |";
    md << "\n";
    auto row = [&](const std::string& name, const Stats& s, bool compare) {
        md << "| " << name << " | " << s.pages << " |";
        for (const auto& m : METRICS) {
            const double v = m.get(s), b = m.get(base);
            char buf[64];
            std::snprintf(buf, sizeof(buf), "%.2f", v);
            std::string cell = buf;
            if (compare && b > 0) {
                const bool lowerIsBetter = std::string(m.about).find("lower is better") != std::string::npos;
                const double ratio = v / b;
                const bool lag = lowerIsBetter ? ratio > 1.67 : ratio < 0.6;
                std::snprintf(buf, sizeof(buf), " ×%.1f", ratio);
                cell += buf;
                if (lag && s.pages >= 8) cell = "**" + cell + "**";
            }
            md << " " << cell << " |";
        }
        md << "\n";
    };
    row("БАЗА", base, false);
    for (const auto& [part, s] : *c.stats) row(part, s, true);
    md << "\nПояснения: ";
    for (const auto& m : METRICS) if (*m.about) md << "`" << m.name << "`: " << m.about << "; ";
    md << "\n";
    if (const char* out = std::getenv("KN_MANGA_REPORT")) std::ofstream(out) << md.str();
    SUCCEED() << md.str();
}
