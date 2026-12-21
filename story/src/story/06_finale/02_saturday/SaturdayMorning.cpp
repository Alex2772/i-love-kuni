// Saturday morning in IRL. After the party, he comes round; after a night with Yara, she has her gym and helmet to paint.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/02_saturday/Images.h"
#include "story/99_endings/paw/Images.h"

using namespace kn;

namespace story {

Scene<> c7SaturdayMorning(const Ledger& L) {
    stopMusic();
    page(Transition::FADE);
    const bool party = L.parties > 0;
    if (party) {
        panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::saturday::sat_ceiling });
        co_await papik(Say { .text = "бля. вертолёты.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.62f }, .tailAt = Point { 0.78f, 1.05f } });   // the trail down off the frame: he lies in the bed under the camera (Story.ThoughtHasItsThinker)
    }
    panel({ .rect = party ? Rect { 0.5f, 0.38f, 0.5f, 0.62f } : Rect { 0, 0, 1, 0.5f },
            .bg = img::saturday::sat_foot, .focus = { 0.5f, 0.65f }, .silent = true });
    co_await beat();
    panel({ .rect = party ? Rect { 0, 0.38f, 0.5f, 0.62f } : Rect { 0, 0.5f, 1, 0.5f },
            .bg = img::paw::phone_hand_day, .focus = { 0.5f, 0.42f }, .zoom = party ? 1.15f : 1.55f });
    screen({ .kind = ScreenKind::PHONE, .title = "09:42", .date = "суббота" }); screenArea({ 0.42f, 0.1966f, 0.172f, 0.5414f });
    co_await beat();

    if (!L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME)) co_return;

    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::saturday::sat_yara_dress, .focus = { 0.5f, 0.45f } });
    KN_RECALLS(L, Moment::PAPIK_SAID_YES_TO_YARAS_GYM, "«в зал идёшь?»: the next session at ten on Saturday (Gym.cpp membership)");
    co_await yara(Say { .text = "в зал идёшь?", .at = Point { 0.48f, 0.17f }, .width = 0.24f, .tailAt = Point { 0.69f, 0.36f } });
    co_await papik(Say { .text = "сегодня пас.", .at = Point { 0.17f, 0.8f }, .tailAt = Point { 0.08f, 1.05f } });

    panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::saturday::sat_yara_door, .focus = { 0.55f, 0.5f } });
    co_await yara(Say { .text = "ладно. мне ещё шлем красить. отсыпайся.", .at = Point { 0.45f, 0.65f }, .width = 0.4f,
                        .tailAt = Point { 0.675f, 0.4375f } });
}

}   // namespace story

KN_SANDBOX(c7_saturday_morning) {
    story::Ledger L;
    L.apply(story::finale_act::friday::PartyAttended {});
    co_await story::c7SaturdayMorning(L);
}

KN_SANDBOX(c7_saturday_morning_yara) {
    story::Ledger L;
    L.apply(story::beforeparty::homebody::GymYes {}, story::finale_act::friday::PartyAttended {}, story::finale_act::friday::YaraHome {});
    co_await story::c7SaturdayMorning(L);
}

KN_SANDBOX(c7_saturday_morning_home) {
    story::Ledger L;
    L.apply(story::finale_act::friday::FridaySkip {});
    co_await story::c7SaturdayMorning(L);
}
