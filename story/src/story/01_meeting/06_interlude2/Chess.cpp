// II.3½ `e2e4` 💬 🎮: the chess one from «Галерея чатов» (ch3Gallery) comes back at night with chess again. She is
// tired and says no; he offers tic-tac-toe, and this time she says yes herself. No choice of the story: the minigame
// (kn::ticTacToe, docs/STORY_API.md «Миниигры») is the player's, three games; a match she wins (more games won than
// lost; a drawn game counts for nobody) is TicTacToeWon, a drawn match is a draw, not a loss. The epilogue remembers him
// (chatsFate).
#include "story/01_meeting/03_list/Common.h"
#include "story/Achievements.h"
#include "story/01_meeting/03_list/PhoneBed.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/06_interlude2/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

namespace {

// after the match: her answer in the chat and her thought, alone with it
struct After {
    const char* his;
    const char* hers;
    Ref<Image> panel;
    Point focus;
    const char* thought;
    Point thoughtAt = { 0.76f, 0.2f };
    Point thoughtTail = { 0.6f, 0.5f };
};

Scene<> after(const After& a) {
    page();
    phoneBed({ 0, 0, 1, 0.5f }, sc::chat("01:21", { { "e2e4", a.his }, { "Kuni~", a.hers } }), 1.f, { 0.5f, 0.5f }, CLOSE);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = a.panel, .focus = a.focus });
    co_await kuni(Say { .text = a.thought, .kind = BubbleKind::THOUGHT, .at = a.thoughtAt, .tailAt = a.thoughtTail });
    music("night_kuni");   // the night of the interlude goes on (kn::Audio resumes it where it paused)
}

}   // namespace

Scene<ttt::Outcome> inv2Chess(Ledger& L) {
    page();
    // the chat first (right), her thought on it second: the bed on the right was read before «крестики-нолики» (w17 b)
    phoneBedChatFirst({ 0, 0, 1, 0.5f }, sc::chat("01:02", { { "e2e4", "не спишь? партию?" }, { "Kuni~", "иди спать, я устала и хочу спать" },
                                                          { "e2e4", "ок. тогда крестики-нолики?" }, { "e2e4", "три партии. без часов" } }),
                      1.2f, { 0.6f, 0.4f });
    co_await kuni(Say { .text = "ну ок, это хоть не шахматы. тут я ёбаный гроссмейстер.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.25f }, .tailAt = Point { 0.55f, 0.4f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::phone_bed_close, .focus = { 0.55f, 0.45f } });
    music("tictactoe");   // she says yes herself: the game's calm loop starts on her «давай»
    co_await kuni(Say { .text = "ок. но если проиграешь — отстанешь.", .at = Point { 0.2f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.3875f, 0.35f } });   // a column like the English one, not a wide oval (w18 b)

    minigame(true, "Крестики-нолики", MinigameBy::KUNI);
    page();
    const auto outcome = co_await ticTacToe({
        .table = img::interlude2::ttt_table,
        .opponent = "e2e4",
        .player = "Куни-чан",
        .playerAvatar = img::interlude2::ttt_kuni_avatar,
        .games = meeting::interlude2::TIC_TAC_TOE_GAMES,
    });
    minigame(false);

    switch (outcome) {
        case ttt::Outcome::KUNI_WON:
            achievement(achievements::BEAT_E2E4);
            L.apply(meeting::interlude2::TicTacToeWon {});
            co_await after({ .his = "ты меня сделала. реванш в шахматы?", .hers = "очко в мою пользу) реванш не дам, иди учи матчасть)", .panel = img::interlude2::pillow_laugh,
                             .focus = { 0.5f, 0.5f }, .thought = "ура, я великий стратег. внесу в резюме.",
                             .thoughtAt = { 0.38f, 0.17f }, .thoughtTail = { 0.36f, 0.38f } });   // on the wall over her head: far right it hung by nobody (w17 b)
            break;
        case ttt::Outcome::DRAW:
            co_await after({ .his = "ничья. ещё раз как-нибудь?", .hers = "ну норм. как-нибудь чисто поржать — можно.", .panel = img::interlude2::phone_bed_ceiling,
                             .focus = { 0.58f, 0.58f }, .thought = "закономерно. наша тактика — «пиздец» на обеих сторонах." });
            break;
        case ttt::Outcome::KUNI_LOST:
            achievement(achievements::LOST_TO_E2E4);
            co_await after({ .his = "gg. ещё как-нибудь?", .hers = "всё, я спать. ты победил, наслаждайся.", .panel = img::interlude2::phone_bed_ceiling, .focus = { 0.58f, 0.58f },
                             .thought = "ладно, бывает. буду делать вид что поддалась." });
            break;
    }
    co_return outcome;
}

}   // namespace story

KN_SANDBOX(inv2_chess) {
    story::Ledger L;
    co_await story::inv2Chess(L);
}
