#pragma once

#include "kn/Page.h"
#include "kn/Story.h"
#include "story/events/Ch7.h"

#include <algorithm>
#include <iterator>
#include <vector>

namespace story::gym {

/// Where Yara's garage stands after her call of chapter 11 (03_yara_garage): her offer of the gym on Tuesday night
/// (06_homebody, `offer`) and her talk between the sets on Thursday (08_hood/GymThursday.cpp) read it. The gym is only
/// after her call (yaraOffersGym): a cold Yara (ch7::YaraQuiet) never offers it, so there is no «unknown» garage.
enum class Garage {
    HERS,       // she rented it herself, or he said «открывайся» and she called Valera
    THINKING,   // «может, и правда вернуться»: mum, the law school, she has not called
};

inline Garage garageOf(const Ch7Result& ch7) {
    const auto* called = std::get_if<ch7::YaraCalled>(&ch7.yara);
    if (!called) {
        kn::invariantBroken("Yara's gym without her call of chapter 11 (yaraOffersGym)");
        return Garage::THINKING;
    }
    if (called->garageRented) return Garage::HERS;
    if (called->future && std::holds_alternative<ch7::FutureOpen>(*called->future)) return Garage::HERS;
    return Garage::THINKING;
}

/// Tuesday night, after the walk: she keeps the workshop's promise as a question he may turn down (ch7::GymOffer).
inline std::vector<kn::Notification> offer() {
    return {
        { "Яра", "не спишь?" },
        { "Яра", "помнишь, обещала взять тебя в качалку?" },
        { "Яра", "завтра в 7. у остановки, над аптекой. пойдёшь?" },
        { "Яра", "не хочешь — так и скажи. я спрашиваю, а не записываю." },
    };
}

/// His answers (the quoted options of ch7::GymOffer, typed word for word) and hers to each.
constexpr auto YES = "давай. буду в семь";
constexpr auto NO = "не, качалка — это не моё. спасибо, что позвала";

inline std::vector<kn::Notification> herAnswer(bool yes) {
    if (yes) return { { "Яра", "принято. будешь блины подавать. для начала." } };
    return { { "Яра", "ок. честно — это я ценю." }, { "Яра", "передумаешь — я там по утрам. спокойной." } };
}

/// The thread after «давай», as he reads it again at Wednesday's dawn («для начала»).
inline std::vector<kn::Notification> offerAccepted() {
    auto r = offer();
    r.push_back(kn::mine(YES));
    std::ranges::copy(herAnswer(true), std::back_inserter(r));
    return r;
}

}   // namespace story::gym
