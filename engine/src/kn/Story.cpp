#include "Story.h"
#include "Lang.h"
#include "Director.h"
#include "Resources.h"
#include "edit/Callers.h"
#include <AUI/Logging/ALogger.h>

namespace kn {

void Line::await_suspend(std::coroutine_handle<> h) { Director::current().suspendClick(h, std::move(bubble)); }

void Beat::await_suspend(std::coroutine_handle<> h) { Director::current().suspendClick(h, std::nullopt); }

void BlankPage::await_suspend(std::coroutine_handle<> h) {
    auto& d = Director::current();
    d.blankPage();
    d.suspendClick(h, std::nullopt);
}

using edit::originOf;

namespace {
/// The id a picture is shown as (kn::wear); none: empty.
AString shown(Ref<Image> image) { return image ? Director::current().worn(image->id) : AString {}; }
}   // namespace

void wear(AStringView suffix) {
    if (Director::running()) Director::current().wear(suffix);
}

bool wearing(AStringView suffix) { return Director::running() && Director::current().wearing(suffix); }

void retheme(Retheme r) {
    if (Director::running()) Director::current().retheme(AString(r.from), AString(r.to));
}

Line Character::operator()(Say say, Where where) const {
    AString key;
    if (!say.args.empty()) {
        key = say.text;
        say.text = formatText(key, say.args);
    }
    return { Bubble { .kind = say.kind, .speaker = AString(id), .text = std::move(say.text), .at = say.at,
                      .spot = say.spot, .speakerName = AString(name), .join = say.join, .width = say.width,
                      .target = std::move(say.target), .noTail = say.noTail, .tailAt = say.tailAt, .origin = originOf(where),
                      .key = std::move(key), .args = std::move(say.args) } };
}

Line narrate(AString text, Spot spot, Where where) {
    return { Bubble { .kind = BubbleKind::NARRATION, .text = std::move(text), .spot = spot, .origin = originOf(where) } };
}

Line narrate(AString text, Point at, Where where) {
    return { Bubble { .kind = BubbleKind::NARRATION, .text = std::move(text), .at = at, .origin = originOf(where) } };
}

Line narrate(AString text, Point at, float width, Where where) {
    return { Bubble { .kind = BubbleKind::NARRATION, .text = std::move(text), .at = at, .width = width,
                      .origin = originOf(where) } };
}

Line sfx(AString text, Where where) {
    return { Bubble { .kind = BubbleKind::SFX, .text = std::move(text), .origin = originOf(where) } };
}

Line sfx(AString text, Point at, Where where) {
    return { Bubble { .kind = BubbleKind::SFX, .text = std::move(text), .at = at, .origin = originOf(where) } };
}

Line sfx(AString text, Point at, float width, Where where) {
    return { Bubble { .kind = BubbleKind::SFX, .text = std::move(text), .at = at, .width = width, .origin = originOf(where) } };
}



void page(Transition enter) {
    auto& d = Director::current();
    d.newPage();
    d.setTransition(enter);
}

namespace {
void applyRetouch(Panel& p, const Retouch& r, const std::source_location& where) {
    if (r.rect) p.rect = *r.rect;
    if (r.quad) p.quad = *r.quad;
    if (r.focus) p.focus = *r.focus;
    if (r.zoom) p.zoom = *r.zoom;
    p.retouchOrigin = originOf(where);
}
}   // namespace

void panel(PanelArgs a, std::source_location where) {
    auto* scene = detail::gRunning;
    const int ordinal = scene ? scene->panels++ : 0;
    auto& p = Director::current().newPanel({
        .rect = a.rect,
        .quad = a.quad,
        .bg = shown(a.bg),
        .tone = a.tone,
        .focus = a.focus,
        .zoom = a.zoom,
        .border = a.border,
        .silent = a.silent,
        .clear = a.clear,
        .ignoreValidationErrors = a.ignoreValidationErrors,
        .depthCard = std::move(a.depthCard),
        .origin = originOf(where),
        .story = { .rect = a.rect, .quad = a.quad, .focus = a.focus, .zoom = a.zoom },
        .sceneOrdinal = ordinal,
    });
    if (scene) {
        for (const auto& [r, at] : scene->retouches) {
            if (r.panel == ordinal) applyRetouch(p, r, at);
        }
    }
    if (edit::recordingCallers()) p.callers = edit::captureCallers();
}

void retouch(Retouch r, std::source_location where) { applyRetouch(Director::current().currentPanel(), r, where); }

void vn(VnArgs a, std::source_location where) {
    auto& d = Director::current();
    d.newPage();
    d.setTransition(a.enter);
    d.newPanel({
        .rect = { 0, 0, 1, 1 },
        .bg = shown(a.bg),
        .tone = a.tone,
        .focus = a.focus,
        .zoom = a.zoom,
        .border = false,
        .vn = true,
        .nameDecay = a.nameDecay,
        .origin = originOf(where),
    });
    for (const auto& f : a.flicker) {
        if (f) Director::current().currentPanel().flicker.push_back(shown(f));
    }
    if (a.sprite) {
        layer({ .image = a.sprite, .pos = a.spritePos, .h = a.spriteH, .as = a.as });
    }
}

void layer(LayerArgs a) {
    Director::current().currentPanel().layers.push_back({
        .image = shown(a.image),
        .pos = a.pos,
        .h = a.h,
        .flip = a.flip,
        .anchorCenter = a.center,
        .as = a.as ? AString(a.as->id) : AString {},
    });
}

void lag(LagArgs a) {
    auto& p = Director::current().currentPanel();
    p.lag = Lag { .face = shown(a.face), .facePos = a.facePos, .faceH = a.faceH };
}

void fx(Fx effect) { Director::current().currentPanel().fx.push_back(effect); }
void fx(Fx effect, Point head) {
    auto& p = Director::current().currentPanel();
    p.fx.push_back(effect);
    p.head = head;
}

void screen(Screen s, Where where) {
    auto& panel = Director::current().currentPanel();
    if (!panel.screen) panel.screenOrigin = originOf(where);
    panel.screen = std::move(s);
}

void screenArea(Rect area) { Director::current().currentPanel().screenArea = area; }

void screenCorners(Quad corners) { Director::current().currentPanel().screenCorners = corners; }

void Chapter::await_suspend(std::coroutine_handle<> h) {
    auto& d = Director::current();
    d.chapterCard(std::move(args));
    d.suspendClick(h, std::nullopt);
}

void pov(Pov who) { Director::current().setPov(who); }

void music(AStringView id, std::source_location where) {
    auto& d = Director::current();
    d.setMusic(d.themed(id), originOf(where));
}

void stopMusic(std::source_location where) { Director::current().setMusic({}, originOf(where)); }

void sound(AStringView id, std::source_location where) { Director::current().playSound(AString(id), originOf(where)); }

void soundLoop(AStringView intro, AStringView loop, std::source_location where) {
    Director::current().setLoopSound(AString(intro), AString(loop), originOf(where));
}

uint32_t roll(uint32_t n) { return Director::current().roll(n); }
void minigame(bool on, AStringView title, MinigameBy by) { Director::current().setMinigame(on, AString(title), by); }
bool minigameSeen() { return Director::current().minigameSeen(); }

ChoiceAwaiter<ttt::Outcome> ticTacToe(TicTacToeArgs args) {
    if (args.games == 0) throw std::logic_error("kn::ticTacToe: no games to play");
    // one option per outcome, in the order of the enum (the UI chooses `size_t(outcome)`): the texts are the replay guard
    // of the save, never shown
    std::vector<Option<ttt::Outcome>> outcomes {
        { .text = "Крестики-нолики: Куни выиграла", .pick = ttt::Outcome::KUNI_WON },
        { .text = "Крестики-нолики: Куни проиграла", .pick = ttt::Outcome::KUNI_LOST },
        { .text = "Крестики-нолики: ничья", .pick = ttt::Outcome::DRAW },
    };
    return choice(std::move(outcomes), { .from = ChoiceFrom::PLAYER, .ticTacToe = std::move(args) });
}

ChoiceAwaiter<clicks::Outcome> clicker(ClickerArgs args) {
    if (args.stats.hp <= 0 || args.damage <= 0) throw std::logic_error("kn::clicker: a foe with no hp or hits that do nothing");
    // one option per outcome, in the order of the enum (the UI chooses `size_t(outcome)`): the texts are the replay guard
    // of the save, never shown
    std::vector<Option<clicks::Outcome>> outcomes {
        { .text = "Кликер: победа", .pick = clicks::Outcome::WON },
        { .text = "Кликер: сдался", .pick = clicks::Outcome::GAVE_UP },
    };
    if (args.sequel) {
        // won, and then the one who came after him: fought, or let be (WON is never chosen then)
        outcomes.push_back({ .text = "Кликер: в бой", .pick = clicks::Outcome::FIGHT_ON });
        outcomes.push_back({ .text = "Кликер: отступил", .pick = clicks::Outcome::BACK_DOWN });
    }
    return choice(std::move(outcomes), { .from = ChoiceFrom::PLAYER, .clicker = std::move(args) });
}

RaceAwaiter race(RaceArgs args) {
    if (args.laps == 0) throw std::logic_error("kn::race: no laps to drive");
    return { std::move(args) };
}

void RaceAwaiter::await_suspend(std::coroutine_handle<> h) {
    // the text is the replay guard of the save, never shown; the index chosen is the result
    detail::suspendChoice({ "Гонка" }, {}, { .from = ChoiceFrom::PLAYER, .race = args }, h);
}

kart::Result RaceAwaiter::await_resume() { return kart::decode(uint32_t(detail::takeChoice())); }

CreditsAwaiter credits(CreditsArgs args, std::source_location where) {
    if (args.lines.empty()) throw std::logic_error("kn::credits: nothing to roll");
    if (args.music.empty()) throw std::logic_error("kn::credits: no music to time the roll by");
    return { .args = std::move(args), .origin = originOf(where) };
}

void CreditsAwaiter::await_suspend(std::coroutine_handle<> h) {
    // the song starts with the roll: the roll is as long as one play of it
    Director::current().setMusic(args.music, origin);
    // the text is the replay guard of the save, never shown
    detail::suspendChoice({ "Титры" }, {}, { .from = ChoiceFrom::PLAYER, .credits = args }, h);
}

void CreditsAwaiter::await_resume() { detail::takeChoice(); }

void fog(Rect zone) { Director::current().currentPanel().fog = Fog { .zone = zone }; }

namespace detail {
Interaction interactionHere(Gesture gesture, size_t option) {
    auto& d = Director::current();
    if (std::holds_alternative<gesture::Wipe>(gesture) && !d.currentPanel().fog) {
        throw std::logic_error("kn::interact: gesture::Wipe on a panel with no kn::fog");
    }
    return { .gesture = std::move(gesture), .panel = d.page().panels.size() - 1, .option = option };
}
}   // namespace detail

// KAWAI!! KAWAI KAWAI

InteractAwaiter interact(Gesture gesture, AStringView what, AString prompt) {
    // what was rubbed, pulled or held stays so: its last frame is the panel's art from now on
    const auto* frames = match(
        gesture, [](const gesture::Rub& g) { return &g.frames; }, [](const gesture::Drag& g) { return &g.frames; },
        [](const gesture::Hold& g) { return &g.frames; },
        [](const gesture::Stir& g) { return g.turns < 1.f ? &g.frames : nullptr; },   // a key: turned stays turned
        [](const auto&) -> const std::vector<Ref<Image>>* { return nullptr; });
    AOptional<AString> after;
    if (frames && !frames->empty()) after = shown(frames->back());
    std::vector<Option<Interacted>> done { { .text = "Жест: " + AString(what), .pick = Interacted {}, .gesture = std::move(gesture) } };
    return { .choice = choice(std::move(done), { .prompt = std::move(prompt) }), .after = std::move(after) };
}

void InteractAwaiter::await_resume() {
    choice.await_resume();
    auto& panel = Director::current().currentPanel();
    if (auto& fog = panel.fog) fog->wiped = true;
    if (after) panel.bg = *after;
}

void remember(const Character& who, AStringView customText) {
    Director::current().playSound("remember");   // every toast rings, whoever raises it
    Director::current().toast(customText.empty() ? AString(who.name) + " это запомнит." : AString(customText));
}

void achievement(const Achievement& a) { Director::current().achievement(a); }

void Ending::await_suspend(std::coroutine_handle<> h) { Director::current().suspendEnding(std::move(args), h); }

void ToMenu::await_suspend(std::coroutine_handle<>) { Director::current().suspendMenu(); }

void runaway(Runaway button) { Director::current().setRunaway(std::move(button)); }

void unlock(AStringView id) { Director::current().unlock(AString(id)); }
void doom() { Director::current().doom(); }
void invariantBroken(AString what) { Director::current().invariantBroken(std::move(what)); }
bool unlocked(AStringView id) { return Director::current().unlocked(AString(id)); }

bool nudityEnabled() { return Director::current().recordedCondition("settings_nudity", res::extrasEnabled()); }

namespace detail {
void suspendChoice(std::vector<AString> options, std::vector<AString> crossedOut, ChoiceStyle style,
                   std::coroutine_handle<> h) {
    Director::current().suspendChoice(std::move(options), std::move(crossedOut), std::move(style), h);
}
size_t takeChoice() { return Director::current().takeChoice(); }
}   // namespace detail

}   // namespace kn
