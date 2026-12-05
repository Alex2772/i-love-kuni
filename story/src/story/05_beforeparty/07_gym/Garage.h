#pragma once

#include "story/events/Ch7.h"

namespace story::gym {

/// Where Yara's garage stands after her chat of chapter 11 (03_yara_garage): her invitation to the gym on Tuesday night
/// (07_gym) and her talk between the sets on Thursday (08_hood/GymThursday.cpp) read it.
enum class Garage {
    HERS,       // she rented it herself, or he said «открывайся» and she called Valera
    THINKING,   // «может, и правда вернуться»: mum, the law school, she has not called
    UNKNOWN,    // «ок, поняла»: he never asked how she was
};

inline Garage garageOf(const Ch7Result& ch7) {
    const auto* called = std::get_if<ch7::YaraCalled>(&ch7.yara);
    if (!called) return Garage::UNKNOWN;
    if (called->garageRented) return Garage::HERS;
    if (called->future && std::holds_alternative<ch7::FutureOpen>(*called->future)) return Garage::HERS;
    return Garage::THINKING;
}

}   // namespace story::gym
