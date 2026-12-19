#include "Remote.h"
#include "GameWindow.h"
#include "TicTacToeView.h"
#include "RaceView.h"
#include "ClickerView.h"

#if AUI_DEBUG && __has_include(<AUI/Remote/ARemoteDebug.h>)
#include <AUI/Json/AJson.h>
#include <AUI/Remote/ARemoteDebug.h>
#include "kn/Lang.h"
#include "kn/Registry.h"
#define KN_REMOTE_DEBUG 1
#endif

namespace kn {

#if KN_REMOTE_DEBUG
namespace {

const char* toString(Wait w) {
    switch (w) {
        case Wait::CLICK: return "click";
        case Wait::CHOICE: return "choice";
        case Wait::ENDING: return "ending";
        case Wait::MENU: return "menu";
        case Wait::FINISHED: return "finished";
        case Wait::NONE: break;
    }
    return "none";
}

AJson stateJson(const GameWindow& w) {
    const auto& d = w.director();
    AJson panels = AJson::Array {};
    for (const auto& p : d.page().panels) {
        AJson bubbles = AJson::Array {};
        for (const auto& b : p.bubbles) bubbles.push_back(AString(b.speaker.empty() ? b.text : b.speaker + ": " + b.text));
        AJson panel { { "bg", AString(p.bg) }, { "bubbles", bubbles } };
        if (p.depthCard) panel["depthCard"] = p.depthCard->resource;
        panels.push_back(std::move(panel));
    }
    AJson options = AJson::Array {};
    for (const auto& o : d.options()) options.push_back(AString(o));
    AJson choices = AJson::Array {};
    for (const auto& c : d.position().choices) choices.push_back(int(c.index));
    return AJson {
        { "state", AString(w.state()) },
        { "entry", AString(w.entry()) },
        { "wait", toString(d.wait()) },
        { "steps", int(d.position().steps) },
        { "choices", choices },
        { "chapter", d.page().chapterTitle ? AString(*d.page().chapterTitle) : AString {} },
        { "panels", panels },
        { "options", d.wait() == Wait::CHOICE ? options : AJson::Array {} },
        { "music", AString(d.music()) },
        { "lang", AString(toString(lang())) },
        { "frames", int(w.gameView()->framesRendered()) },
        { "animating", w.gameView()->isAnimating() },
        { "skipping", w.skipping() },
        { "seen", int(w.persist().seen.size()) },
        { "error", AString(w.lastError()) },
        { "page", int(w.currentPage()) },
        { "history", int(w.history().size()) },
        { "slots", [&] {
             AJson slots = AJson::Array {};
             for (const auto& [n, slot] : w.persist().slots) slots.push_back(int(n));
             return slots;
         }() },
    };
}

/// Clicks through until a choice that `indices` doesn't cover, an ending, or `maxClicks`.
void autoplay(GameWindow& w, const AJson& indices, size_t maxClicks) {
    size_t next = 0;
    for (size_t clicks = 0; clicks < maxClicks;) {
        auto wait = w.director().wait();
        if (wait == Wait::CLICK && w.state() == "game") {
            w.advance();
            ++clicks;
        } else if (wait == Wait::CHOICE && (w.state() == "choice" || w.state() == "minigame" || w.state() == "credits") && indices.isArray() && next < indices.asArray().size()) {
            w.chooseOption(indices.asArray()[next++].asInt());
        } else {
            break;
        }
    }
}

}   // namespace
#endif

void startRemoteDebug(const _<GameWindow>& window) {
#if KN_REMOTE_DEBUG
    auto remote = ARemoteDebug::start(ARemoteDebug::Options::fromEnvironment());
    _weak<GameWindow> weak = window;
    auto ok = [] { return AFuture<AJson>::fromValue(AJson { { "ok", true } }); };

    remote->registerFunction("game.state",
                             "returns { state, entry, wait, steps, choices, chapter, panels, options, music, frames, "
                             "animating, error }; frames must not grow while nothing animates",
                             [weak](const AJson&) {
                                 auto w = weak.lock();
                                 return AFuture<AJson>::fromValue(w ? stateJson(*w) : AJson {});
                             });
    remote->registerFunction("game.sandboxes", "returns the names of KN_SANDBOX entry points", [](const AJson&) {
        AJson list = AJson::Array {};
        for (const auto& [name, fn] : sandboxes()) list.push_back(AString(name));
        return AFuture<AJson>::fromValue(list);
    });
    remote->registerFunction("game.jump",
                             "arguments: { sandbox?: string } - starts a sandbox (or the main story if omitted)",
                             [weak](const AJson& args) {
                                 auto w = weak.lock();
                                 bool found = w && w->newGame(args.contains("sandbox")
                                                                  ? args["sandbox"].asString().toStdString()
                                                                  : AString {});
                                 return AFuture<AJson>::fromValue(AJson { { "ok", found } });
                             });
    remote->registerFunction("game.lang", "arguments: { lang: \"ru\" | \"en\" } - the language of the text on screen",
                             [weak](const AJson& args) {
                                 auto w = weak.lock();
                                 auto l = langFromString(args["lang"].asString());
                                 if (w && l) w->overrideLang(*l);
                                 return AFuture<AJson>::fromValue(AJson { { "ok", bool(w && l) } });
                             });
    remote->registerFunction("game.advance", "arguments: { count?: int } - clicks N times", [weak, ok](const AJson& args) {
        if (auto w = weak.lock()) autoplay(*w, AJson {}, args.contains("count") ? args["count"].asInt() : 1);
        return ok();
    });
    remote->registerFunction("game.skip", "arguments: { on: bool } - the skip mode on/off (like Tab)",
                             [weak, ok](const AJson& args) {
                                 if (auto w = weak.lock()) {
                                     if (args["on"].asBool()) w->startSkip(true);
                                     else w->stopSkip();
                                 }
                                 return ok();
                             });
    remote->registerFunction("game.choose", "arguments: { index: int }", [weak, ok](const AJson& args) {
        if (auto w = weak.lock()) w->chooseOption(args["index"].asInt());
        return ok();
    });
    remote->registerFunction(
        "game.interact",
        "arguments: { points?: [[x, y], ...], release?: bool } - kn::interact: the finger goes down, through the points "
        "(fractions of the image of the panel) and up (release: false keeps it down, for a hold; then points: [] lets it "
        "go); returns { gesture: tap|find|stir|rub|drag|hold|wipe, progress }, gesture \"\" when none is awaited",
        [weak](const AJson& args) {
            auto w = weak.lock();
            if (!w || !w->gameView()->interacting()) {
                return AFuture<AJson>::fromValue(AJson { { "gesture", "" }, { "progress", 0 } });   // a null result never comes back
            }
            if (args.contains("points")) {
                std::vector<glm::vec2> points;
                for (const auto& p : args["points"].asArray()) points.emplace_back(float(p.asArray()[0].asNumber()), float(p.asArray()[1].asNumber()));
                w->gameView()->interactPath(points, !args.contains("release") || args["release"].asBool());
            }
            const auto& style = w->director().choiceStyle();
            const AString kind = !style.interact ? "" : kn::match(style.interact->gesture,
                [](const gesture::Tap&) { return AString("tap"); }, [](const gesture::Find&) { return AString("find"); }, [](const gesture::Stir&) { return AString("stir"); }, [](const gesture::Rub&) { return AString("rub"); },
                [](const gesture::Drag&) { return AString("drag"); }, [](const gesture::Hold&) { return AString("hold"); },
                [](const gesture::Wipe&) { return AString("wipe"); });
            return AFuture<AJson>::fromValue(AJson { { "gesture", kind }, { "progress", w->gameView()->interactProgress() } });
        });
    remote->registerFunction(
        "game.tictactoe",
        "arguments: { cell?: 0..8, next?: bool } - plays a cell (row by row) or presses the button under a finished "
        "game; returns { phase, board: \"x.o......\", game, won, lost } or {} when no tic-tac-toe is on",
        [weak](const AJson& args) {
            auto w = weak.lock();
            auto game = w ? w->ticTacToe() : nullptr;
            if (!game) return AFuture<AJson>::fromValue(AJson(AJson::Object {}));
            if (args.contains("cell")) game->press(args["cell"].asInt());
            if (args.contains("next") && args["next"].asBool()) game->press(-1);
            AString board;
            for (auto m : game->board()) board += m == ttt::Mark::X ? "x" : m == ttt::Mark::O ? "o" : ".";
            return AFuture<AJson>::fromValue(AJson {
                { "phase", game->phaseName() },
                { "board", board },
                { "game", int(game->game()) },
                { "won", int(game->won()) },
                { "lost", int(game->lost()) },
            });
        });
    remote->registerFunction(
        "game.clicker",
        "arguments: { hits?: int, hand?: \"left\"|\"right\", giveUp?: bool, finish?: \"won\"|\"gave_up\"|\"timeout\", "
        "advance?: bool, answer?: \"fight\"|\"back\" } - "
        "hits the foe that many times (in the middle of him, with that fist, left by default), presses the button under him or ends the fight at once (timeout: the clock runs out, "
        "he swings); after a win with a sequel, advance shows its next line and answer presses one of its two buttons; returns { phase, hp, maxHp, hits, timeLeft, onPace, paceNeeded, taunt } or {} when no clicker is on (onPace: the "
        "clicks a second would beat him before the clock, the pace stems are up; paceNeeded: the clicks a second he still wants; taunt: his line up now)",
        [weak](const AJson& args) {
            auto w = weak.lock();
            auto fight = w ? w->clicker() : nullptr;
            if (!fight) return AFuture<AJson>::fromValue(AJson(AJson::Object {}));
            if (args.contains("hits")) {
                const auto hand = args.contains("hand") && args["hand"].asString() == "right" ? ui::ClickerView::Hand::RIGHT
                                                                                              : ui::ClickerView::Hand::LEFT;
                for (int i = 0; i < args["hits"].asInt(); ++i) fight->hitMiddle(hand);
            }
            if (args.contains("giveUp") && args["giveUp"].asBool()) fight->giveUp();
            if (args.contains("finish")) {
                const auto how = args["finish"].asString();
                if (how == "timeout") fight->timeOut();
                else fight->finish(how == "gave_up" ? clicks::Outcome::GAVE_UP : clicks::Outcome::WON);
            }
            // the sequel (ClickerSequel): the next line, the buttons at its end
            if (args.contains("advance") && args["advance"].asBool()) fight->advance();
            if (args.contains("answer")) fight->answer(args["answer"].asString() == "fight");
            const auto& f = fight->fight();
            return AFuture<AJson>::fromValue(AJson {
                { "phase", fight->phaseName() },
                { "hp", int(std::ceil(f.hp())) },
                { "maxHp", int(f.maxHp()) },
                { "hits", int(f.hits()) },
                { "timeLeft", fight->timeLeft() },
                { "onPace", fight->onPace() },
                { "paceNeeded", std::isfinite(fight->paceNeeded()) ? fight->paceNeeded() : -1.f },
                { "taunt", fight->taunt().valueOr("") },
            });
        });
    remote->registerFunction("game.achievement",
                             "arguments: { id: string } - shows the «получено достижение» card of that achievement "
                             "without storing it; returns { ok }",
                             [weak](const AJson& args) {
                                 auto w = weak.lock();
                                 const bool shown = w && w->showAchievementCard(args["id"].asString());
                                 return AFuture<AJson>::fromValue(AJson { { "ok", shown } });
                             });
    remote->registerFunction(
        "game.race",
        "arguments: { finish?: { first: bool, frames: int, fast?: bool } } - ends the race at once with that result (fades out); "
        "returns { phase, place, lap, speed, s, frames, touch, focused } or {} when no race is on",
        [weak](const AJson& args) {
            auto w = weak.lock();
            auto race = w ? w->raceView() : nullptr;
            if (!race) return AFuture<AJson>::fromValue(AJson(AJson::Object {}));
            if (args.contains("finish")) {
                const auto& f = args["finish"];
                const unsigned frames = unsigned(f.contains("frames") ? f["frames"].asInt() : 0);
                race->finish({ .first = f.contains("first") && f["first"].asBool(), .frames = frames,
                               .laggy = frames > 0 && float(frames) / 100.f < kart::LAGGY_FPS,
                               .fast = f.contains("fast") && f["fast"].asBool() });
            }
            const auto& r = race->race();
            return AFuture<AJson>::fromValue(AJson {
                { "phase", race->phaseName() },
                { "place", int(r.place(kart::Race::PLAYER)) },
                { "lap", int(r.lap(kart::Race::PLAYER)) },
                { "speed", r.player().speed },
                { "draft", r.player().draft },
                { "s", r.player().s },
                { "frames", int(race->frames()) },
                { "touch", race->touchControls() },
                { "focused", race->hasFocus() },
            });
        });
    remote->registerFunction(
        "game.replay",
        "arguments: { sandbox?: string, choices: int[] } - new game, clicks through and picks the given option "
        "indices; stops at the first uncovered choice or an ending",
        [weak](const AJson& args) {
            auto w = weak.lock();
            if (!w) return AFuture<AJson>::fromValue(AJson(AJson::Object {}));
            w->newGame(args.contains("sandbox") ? args["sandbox"].asString().toStdString() : AString {});
            autoplay(*w, args.contains("choices") ? args["choices"] : AJson {}, 100000);
            return AFuture<AJson>::fromValue(stateJson(*w));
        });
    remote->registerFunction("game.menu", "arguments: { open: bool } - opens/closes the in-game menu (like Esc)",
                             [weak, ok](const AJson& args) {
                                 if (auto w = weak.lock()) {
                                     if (args["open"].asBool()) w->openGameMenu();
                                     else w->closeGameMenu();
                                 }
                                 return ok();
                             });
    remote->registerFunction("game.history", "returns [{ chapter, lines: string[] }] of every page, current one too",
                             [weak](const AJson&) {
                                 AJson list = AJson::Array {};
                                 if (auto w = weak.lock()) {
                                     for (const auto& p : w->history()) {
                                         AJson lines = AJson::Array {};
                                         for (const auto& b : p.lines) lines.push_back(AString(b.text));
                                         list.push_back(AJson { { "chapter", AString(p.chapter) }, { "lines", lines } });
                                     }
                                 }
                                 return AFuture<AJson>::fromValue(list);
                             });
    remote->registerFunction("game.jumpPage", "arguments: { index: int } - jumps to a page of game.history",
                             [weak](const AJson& args) {
                                 auto w = weak.lock();
                                 bool done = w && w->jumpToPage(args["index"].asInt());
                                 AJson result = w ? stateJson(*w) : AJson {};
                                 result["ok"] = done;
                                 return AFuture<AJson>::fromValue(result);
                             });
    remote->registerFunction(
        "game.edit",
        "`--edit`: returns { on, items: [{ kind: panel|bubble, panel, bubble, origin, text, x, y, w, h, selected }] } - "
        "the panels and text boxes of the page in window coordinates, to drag them",
        [weak](const AJson&) {
            auto w = weak.lock();
            AJson items = AJson::Array {};
            if (w) {
                for (const auto& i : w->gameView()->editItems()) {
                    const auto pos = glm::vec2(w->gameView()->getPositionInWindow()) + i.pos;
                    items.push_back(AJson { { "kind", i.screen ? "screen" : i.bubble ? "bubble" : "panel" }, { "panel", int(i.panel) },
                                            { "bubble", int(i.bubbleIndex) }, { "origin", AString(i.origin) },
                                            { "text", AString(i.text) }, { "x", pos.x }, { "y", pos.y },
                                            { "w", i.size.x }, { "h", i.size.y }, { "selected", i.selected } });
                }
            }
            return AFuture<AJson>::fromValue(AJson { { "on", w && w->editMode() }, { "items", items } });
        });
    remote->registerFunction(
        "game.editToolbar",
        "`--edit`: returns the buttons of the selected text box: [{ row, label, active, enabled }]",
        [weak](const AJson&) {
            auto w = weak.lock();
            AJson list = AJson::Array {};
            if (!w) return AFuture<AJson>::fromValue(list);
            for (const auto& row : w->gameView()->editToolbarRows.value()) {
                for (const auto& b : row.tools) {
                    list.push_back(AJson { { "row", AString(row.title) }, { "label", AString(b.label) }, { "active", b.active }, { "enabled", b.enabled } });
                }
            }
            return AFuture<AJson>::fromValue(list);
        });
    remote->registerFunction("game.save", "arguments: { slot: int } - saves the current position (in game)",
                             [weak](const AJson& args) {
                                 auto w = weak.lock();
                                 bool done = w && w->saveTo(args["slot"].asInt());
                                 return AFuture<AJson>::fromValue(AJson { { "ok", done } });
                             });
    remote->registerFunction("game.focusLost", "the window goes to the background as if another one took the focus",
                             [weak, ok](const AJson&) {
                                 if (auto w = weak.lock()) w->onFocusLost();
                                 return ok();
                             });
    remote->registerFunction("game.load", "arguments: { slot: int }", [weak](const AJson& args) {
        auto w = weak.lock();
        bool done = w && w->loadFrom(args["slot"].asInt());
        return AFuture<AJson>::fromValue(AJson { { "ok", done } });
    });
#else
    (void) window;
#endif
}

}   // namespace kn
// Kuni was here 😸
