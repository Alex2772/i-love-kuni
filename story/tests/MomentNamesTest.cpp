// The names of `Moment` values come from magic_enum (vendor/magic_enum): the `--edit` side panel shows them.
#include <gtest/gtest.h>

#include <magic_enum.hpp>
#include <story/events/Ledger.h>

TEST(MomentNames, ComeFromTheEnum) {
    using story::Moment;
    EXPECT_EQ(magic_enum::enum_name(Moment::PAPIK_GAVE_KUNI_HIS_SHIRT), "PAPIK_GAVE_KUNI_HIS_SHIRT");
    EXPECT_EQ(magic_enum::enum_name(Moment::KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT), "KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT");
}

TEST(MomentNames, EveryValueHasOne) {
    for (auto m : magic_enum::enum_values<story::Moment>()) {
        EXPECT_FALSE(magic_enum::enum_name(m).empty()) << int(m);
    }
    // Flags<E> holds 64 bits; magic_enum must see every value of the enum (its default range is [-128, 128])
    EXPECT_LE(magic_enum::enum_count<story::Moment>(), 64u);
}
