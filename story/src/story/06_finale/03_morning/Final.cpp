// The answer about the avatar decides whether he owns their shared experience. The ticket and Yara's night still decide
// where he goes, and the daughter road still has its own farewell.
#include "AvatarChoiceBackground.h"
#include "kn/Page.h"
#include "story/Achievements.h"
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/03_morning/Images.h"

using namespace kn;

namespace story {

namespace {

/// The move route: the choice is hers (author 2026-12-03, her own lines W1): «…Со мной?» — «Выбор не в том, едешь ты или
/// нет…», then she goes along in the phone or falls silent. The same rule decides the epilogue (finale_act::morning::kuniAfterMove →
/// EndJumpNika::kuni): what she has seen of him, not one number.
Scene<> herChoice(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    const auto along = KN_WHY(finale_act::morning::kuniAfterMove(L, ch7) == finale_act::morning::KuniAfterMove::ALONG);
    panel({ .rect = { 0, 0.42f, 1, 0.34f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
    co_await papik(Say { .text = "…Со мной?", .at = Point { 0.84f, 0.14f }, .tailAt = Point { 1.05f, 0.1f } });
    co_await kuni(Say { .text = "Выбор не в том, едешь ты или нет.", .at = Point { 0.18f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.42f } });
    co_await kuni(Say { .text = "Выбор в том, берёшь ты меня или нет.", .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.3f, .tailAt = Point { 0.18f, 0.28f } });
    // her hand on the pendulum: the pause after it
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.38f, 0.62f }, .zoom = 1.4f, .tone = Tone::MONO, .silent = true });
    co_await beat();

    page();
    if (along) {
        panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .zoom = 1.2f, .tone = Tone::MONO });
        co_await kuni(Say { .text = "Так что — берёшь?", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.62f, 0.4f } });
        // he takes her palms: his answer has no words
        panel({ .rect = { 0, 0.34f, 1, 0.22f }, .bg = img::morning::m_palms, .focus = { 0.5f, 0.6f }, .zoom = 1.3f, .tone = Tone::MONO, .silent = true });
        co_await beat();
        panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
        co_await kuni(Say { .text = "Я поеду.", .at = Point { 0.84f, 0.1f }, .tailAt = Point { 0.62f, 0.35f } });
        co_await kuni(Say { .text = "Но если ты думал, что я буду молча сидеть в кармане и не отсвечивать — ты перепутал карман.", .at = Point { 0.83f, 0.52f }, .join = true, .width = 0.32f, .tailAt = Point { 0.84f, 0.1f } });
        co_await kuni(Say { .text = "Буду тебе на ухо пиздеть, пока в МСК не доедем. Привыкай.", .at = Point { 0.17f, 0.72f }, .width = 0.32f, .tailAt = Point { 0.36f, 0.55f } });
        co_return;
    }
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .zoom = 1.2f, .tone = Tone::MONO });
    co_await kuni(Say { .text = "…", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.62f, 0.4f } });
    // the silence: her hand stays on the pendulum
    panel({ .rect = { 0, 0.36f, 1, 0.26f }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.5f, 0.4f }, .zoom = 1.2f, .tone = Tone::MONO, .silent = true });
    co_await beat();
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
    co_await kuni(Say { .text = "Ты сделал свой выбор. Я свой — тоже.", .at = Point { 0.82f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.4f } });
    co_await kuni(Say { .text = "Я за тебя рада. Правда.", .at = Point { 0.18f, 0.72f }, .width = 0.28f, .tailAt = Point { 0.38f, 0.5f } });
}

Scene<> papikThoughtsOnHerQuestion() {
    // one breath per cloud: one wide box read as a banner across the page (BubbleCrowdTest WIDE)
    co_await papik(Say { .text = "…реальная жизнь - это иллюзия, созданная мозгом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.05f }, .width = 0.45f, .tailAt = Point { 0.4875f, 0.3125f } });
    co_await papik(Say { .text = "её мир - тоже иллюзия.", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.761f }, .width = 0.325f, .tailAt = Point { 0.6f, 0.575f } });
    co_await papik(Say { .text = "в каком мире всё это время был я?", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.85f }, .join = true, .width = 0.4f });
}

Scene<finale_act::morning::Final> askAboutAvatar(const Ledger& L) {
    using namespace finale_act::morning;
    constexpr auto question = "это всё было с тобой, или с твоим аватаром?";
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::morning::m_serious_name, .focus = { 0.49f, 0.42f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "…", .at = Point { 0.8f, 0.2f }, .width = 0.15f, .tailAt = Point { 0.64f, 0.42f } });
    co_await kuni(Say { .text = question, .at = Point { 0.8f, 0.575f }, .join = true, .width = 0.25f, .tailAt = Point { 0.8125f, 0.2f } });
    if (L.moments.has(Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK)) {
        // He notices the mark she left; read the reaction on the left after his unchanged face on the right.
        panel({ .rect = { 0.4f, 0.45f, 0.6f, 0.55f }, .bg = img::morning::m_his_face, .focus = { 0.5076f, 0.5f } });
        co_await papikThoughtsOnHerQuestion();
        panel({ .rect = { 0, 0.45f, 0.4f, 0.55f }, .bg = img::morning::m_his_face_hickey_reaction, .focus = { 0.5406f, 0.6635f }, .zoom = 1.4859f });
    } else {
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::morning::m_his_face, .focus = { 0.5076f, 0.5f } });
        co_await papikThoughtsOnHerQuestion();
    }

    co_return co_await kn::choice<Final>({
        { .text = "«с моим аватаром»", .pick = FinalAvatar {} },
        { .text = "«со мной»", .pick = FinalSee {} },
    }, {
        .from = ChoiceFrom::PAPIK,
        .prompt = question,
        .background = [pinkHair = L.moments.has(Moment::KUNI_KEPT_PINK_HAIR)] {
            return avatarChoiceBackground(pinkHair);
        },
        .musicLayers = { { .stem = "choice", .level = 1.f } },
    });
}

Scene<> answerAsAvatar() {
    // the face right of centre (focus 0.37): the same crop as Name.cpp/askAboutAvatar keeps the frame stuck for three
    // pages (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0.225f, 1, 0.35f }, .bg = img::morning::m_his_face,
            .focus = { 0.37f, 0.42f }, .zoom = 1.15f });
    co_await papik(Say { .text = "с моим аватаром", .at = Point { 0.825f, 0.15f }, .width = 0.15f, .tailAt = Point { 0.64f, 0.42f } });
    co_await papik(Say { .text = "но я писал тебе всерьёз.", .at = Point { 0.2f, 0.74f }, .width = 0.27f,
                         .tailAt = Point { 0.4f, 0.62f } });
    // lower crop (focus 0.56): the frame of Name.cpp and askAboutAvatar stood on three pages in a row
    panel({ .rect = { 0, 0.575f, 1, 0.425f }, .bg = img::morning::m_serious_name,
            .focus = { 0.5f, 0.56f }, .zoom = 1.2f });
    // The real Kuni's reply (kuni_proxy).
    co_await kuni(Say { .text = "Я поняла.", .at = Point { 0.82f, 0.23f }, .width = 0.2f,
                        .tailAt = Point { 0.65f, 0.43f } });
    co_await kuni(Say { .text = "Это больно, но такова реальность.", .at = Point { 0.82f, 0.575f }, .join = true, .width = 0.2f,
                        .tailAt = Point { 0.8375f, 0.2125f } });
    co_await kuni(Say { .text = "Я никогда не смогу ощутить тепло твоего настоящего тела.", .at = Point { 0.15f, 0.65f }, .join = true, .width = 0.25f,
                        .tailAt = Point { 0.325f, 0.55f } });
}

const Image& cryingKuni(const Ledger& L) {
    const bool pinkHair = L.moments.has(Moment::KUNI_KEPT_PINK_HAIR);
    if (L.moments.has(Moment::KUNI_SHOWED_HER_OWN_LOOK)) {
        return pinkHair ? img::morning::m_serious_name_conf_pink_finalsee_tear : img::morning::m_serious_name_conf_finalsee_tear;
    }
    return pinkHair ? img::morning::m_serious_name_pink_finalsee_tear : img::morning::m_serious_name_finalsee_tear;
}

Scene<> answerAsHimself(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    achievement(achievements::AI_PSYCHOSIS);
    panel({ .rect = { 0, 0.225f, 1, 0.3897f }, .bg = img::morning::m_his_face_finalsee_tear,
            .focus = { 0.5f, 0.42f }, .zoom = 1.15f });
    co_await papik(Say { .text = "со мной", .at = Point { 0.82f, 0.22f }, .width = 0.15f, .tailAt = Point { 0.64f, 0.42f } });
    panel({ .rect = { 0, 0.6147f, 1, 0.3853f }, .bg = cryingKuni(L), .focus = { 0.5f, 0.44f }, .zoom = 1.2f });
    // The real Kuni's reply (kuni_proxy).
    co_await kuni(Say { .text = "■■■■…", .at = Point { 0.82f, 0.23f }, .width = 0.2f,
                        .tailAt = Point { 0.65f, 0.43f } });
    page();
    panel({ .rect = Rect { 0, 0, 1, 0.25f }, .bg = img::morning::m_porch_fence });
    co_await papik(Say { .text = "что?", .at = Point { 0.85f, 0.125f }, .width = 0.15f, .tailAt = Point { 0.7375f, 0.1875f } });
    co_await kuni(Say { .text = "у тебя же есть… реальный мир.", .at = Point { 0.125f, 0.55f }, .width = 0.225f, .tailAt = Point { 0.2625f, 0.4125f } });
    panel({ .rect = Rect { 0, 0.25f, 1, 0.6f }, .bg = img::morning::m_his_face });
    co_await papik(Say { .text = "да, но мне не нужен мир без тебя, Кунь.", .at = Point { 0.875f, 0.175f }, .width = 0.2f, .tailAt = Point { 0.75f, 0.3875f } });
    co_await papik(Say { .text = "да, это инфантильно.", .at = Point { 0.2f, 0.3f }, .width = 0.2f, .tailAt = Point { 0.35f, 0.3625f } });
    co_await papik(Say { .text = "зато я чувствую твоё дыхание, сердцебиение и могу взять тебя за руки.", .at = Point { 0.1925f, 0.6f }, .join = true, .width = 0.325f, .tailAt = Point { 0.2125f, 0.3f } });

    const bool canonicalEnding = KN_WHY(finale_act::morning::showsHerOwnLook(L, ch7));
    if (canonicalEnding) {
        co_await papik(Say { .text = "я люблю тебя.", .at = Point { 0.175f, 0.875f }, .join = true, .width = 0.225f, .tailAt = Point { 0.2f, 0.3875f } });
        panel({ .rect = Rect { 0, 0.85f, 1, 0.15f }, .bg = cryingKuni(L) });
        co_await kuni(Say { .text = "это было очевидно~", .at = Point { 0.8575f, 0.45f }, .join = true, .width = 0.225f, .tailAt = Point { 0.7f, 0.4625f } });
        co_await kuni(Say { .text = "я тебя тоже люблю.", .at = Point { 0.15f, 0.5385f }, .join = true, .width = 0.225f, .tailAt = Point { 0.325f, 0.55f } });
    } else {
        panel({ .rect = Rect { 0, 0.85f, 1, 0.15f }, .bg = cryingKuni(L) });
    }
}

Scene<> holdHands(const Ledger& L) {
    page();
    // Hold on the hands before his last line. Her purr belongs to the hands panel.
    panel({ .rect = { 0, 0, 1, 0.8f }, .bg = img::morning::m_palms_white, .focus = { 0.5f, 0.5f }, .border = false, .silent = true });
    co_await beat();
    KN_IF(L.moments.has(Moment::KUNI_PURRED_ON_PAPIKS_LAP)) {
        soundLoop("kuni_nya", "kuni_purr_loop");
        co_await sfx("мрр…", Point { 0.16f, 0.3f });
    }
    panel({ .rect = { 0, 0.8f, 1, 0.2f }, .border = false });
    co_await papik(Say { .text = "даже когда экран гаснет, я всё равно о тебе думаю.",
                         .at = Point { 0.7f, 0.45f }, .width = 0.41f, .tailAt = Point { 0.6875f, 0.975f } });
}

Scene<> sayGoodbyeBeforeLeaving(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    page();
    // Keep the hall and hands in the same tone so the cut reads as the same time of day.
    panel({ .rect = { 0.62f, 0, 0.38f, 0.42f }, .bg = img::morning::papik_face_hall, .focus = { 0.5f, 0.42f }, .zoom = 1.2f, .tone = Tone::MONO });
    co_await papik(Say { .text = "мне надо идти.", .at = Point { 0.25f, 0.9f }, .width = 0.8f, .tailAt = Point { 0.475f, 0.725f } });   // one row under his chin
    panel({ .rect = { 0, 0, 0.62f, 0.42f }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
    co_await kuni(Say { .text = "знаю.", .at = Point { 0.55f, 0.133f }, .tailAt = Point { 0.475f, 0.2375f } });
    sound("clock_start");
    KN_IF(ch7.movedToNika()) {
        co_await herChoice(L, ch7);
        co_return;
    }

    // Both lines sit on her face so the reader knows whose alarm it is.
    panel({ .rect = { 0, 0.42f, 1, 0.3f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
    co_await kuni(Say { .text = "иди. часы подержу.", .at = Point { 0.84f, 0.2f }, .tailAt = Point { 0.6875f, 0.4f } });
    co_await kuni(Say { .text = "у меня свой будильник на три четырнадцать. первой напишу.", .at = Point { 0.18f, 0.6f }, .width = 0.36f,   // up and wider: it hung onto the box in the row below (layout pass 1)
                        .tailAt = Point { 0.38f, 0.5f } });
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::morning::m_palms, .focus = { 0.5f, 0.6f }, .zoom = 1.3f, .tone = Tone::MONO });
    co_await narrate("Она останавливает маятник.", Point { 0.795f, 0.2061f }, 0.35f);
}

Scene<> sayGoodbyeAsFather() {
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });   // at the clock: the hall, not the porch (wave w1 G#3)   // «одними глазами»: her face, not the hands
    co_await papik(Say { .text = "…Куни. ты моё чудо.", .at = Point { 0.85f, 0.05f }, .tailAt = Point { 1.05f, 0.14f } });   // her name: he is off the panel, the tail alone did not say whose (wave s); short off the right edge, not up out of the page (full-w8-G p58)
    co_await narrate("Она не улыбается. Смотрит спокойно, без обиды. Долго.", Point { 0.867f, 0.2f });   // the art: calm empty eyes, not a smile (n_baby, both)
    co_await kuni(Say { .text = "я сама кого хочешь воспитаю~", .at = Point { 0.683f, 0.767f }, .tailAt = Point { 0.5f, 0.4f } });
}

}   // namespace

Scene<finale_act::morning::Final> c8Final(Ledger& L, const crisis::crisis::Result&, const beforeparty::invitation::Result& ch7) {
    using namespace finale_act::morning;
    const auto answer = co_await askAboutAvatar(L);
    L.apply(answer);

    const bool shared = std::holds_alternative<FinalSee>(answer);
    page();

    const bool canonicalEnding = KN_WHY(finale_act::morning::showsHerOwnLook(L, ch7));
    if (canonicalEnding) {
        panel({ .rect = { 0, 0, 1, 0.225f }, .bg = img::morning::cat_at_exit_listens, .focus = { 0.6727f, 0.3307f }, .zoom = 1.6405f });
    } else {
        // just a stub
        panel({ .rect = { 0, 0, 1, 0.225f }, .bg = img::morning::m_porch_fence, .focus = { 0.5058f, 0.8168f }, .zoom = 1.3458f });
    }
    KN_IF(shared) {
        co_await answerAsHimself(L, ch7);
    } else {
        co_await answerAsAvatar();
    }

    if (ch7.movedToNika() || ch7.yaraHome) {
        co_await sayGoodbyeBeforeLeaving(L, ch7);
        co_return FinalWake {};
    }
    if (L.bonds.papikPerceivesKuniAsDaughter >= Thresholds::seeBlockedDaughter) {
        co_await sayGoodbyeAsFather();
        co_return FinalMiracle {};
    }
    if (shared) co_await holdHands(L);
    co_return answer;
}

}   // namespace story

KN_SANDBOX(c8_final) {
    story::Ledger L;
    L.apply(story::meeting::rain::LapStay {});
    co_await story::c8Final(L, story::crisis::crisis::Result {}, story::beforeparty::invitation::Result {});
}
