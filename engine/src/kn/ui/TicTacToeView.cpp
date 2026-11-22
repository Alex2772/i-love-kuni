#include "TicTacToeView.h"

#include <set>

#include "kn/Lang.h"
#include "kn/layout/BubbleText.h"
#include "kn/layout/PageLayout.h"
#include "kn/ui/render/Draw.h"

#include <AUI/Render/RenderHints.h>
#include <AUI/Thread/AEventLoop.h>
#include <AUI/Util/ARandom.h>

#include <algorithm>
#include <cmath>
#include <numbers>

using namespace std::chrono_literals;

namespace kn::ui {
namespace {

constexpr auto FADE = 700ms;          // black in, black out: each half of a crossing
constexpr auto GRID_TIME = 600ms;     // the grid is pencilled in
constexpr auto MARK_TIME = 260ms;     // a ✕ or a ○ is drawn
constexpr auto STRIKE_TIME = 350ms;   // the winning three is struck through
constexpr auto THINK_MIN = 450ms;     // the opponent «thinks» this long at least…
constexpr auto THINK_SPREAD = 650ms;  // …and up to this much more

const AColor WOOD { 0.23f, 0.15f, 0.09f };            // no picture yet: the table is this
const AColor PAPER { 0.96f, 0.94f, 0.88f };
const AColor GRAPHITE { 0.22f, 0.22f, 0.26f, 0.92f };   // the grid
const AColor KUNI_INK { 0.2f, 0.25f, 0.62f };           // the player's ✕: the blue of her hair
const AColor HIS_INK { 0.62f, 0.13f, 0.13f };           // the opponent's ○: a red pen
const AColor INK { 0.1f, 0.1f, 0.12f };
const AColor DIM { 0.42f, 0.42f, 0.46f };

float secs(std::chrono::steady_clock::duration d) { return std::chrono::duration<float>(d).count(); }
float progress(TicTacToeView::Clock::time_point since, std::chrono::milliseconds length) {
    return glm::clamp(secs(TicTacToeView::Clock::now() - since) / secs(length), 0.f, 1.f);
}

/// A pencil line: the polyline `points`, `width` px thick, drawn up to `t` of its length (0..1).
using Polyline = std::vector<glm::vec2>;

float length(const Polyline& p) {
    float l = 0;
    for (size_t i = 1; i < p.size(); ++i) l += glm::distance(p[i - 1], p[i]);
    return l;
}

/// The strokes drawn one after another, the whole set up to `t` of its length.
draw::SdShape pencil(const std::vector<Polyline>& strokes, float width, float t) {
    float total = 0;
    for (const auto& s : strokes) total += length(s);
    float left = total * glm::clamp(t, 0.f, 1.f);
    draw::SdShape shape;
    for (const auto& s : strokes) {
        for (size_t i = 1; i < s.size() && left > 0; ++i) {
            const float seg = glm::distance(s[i - 1], s[i]);
            const glm::vec2 end = seg <= left ? s[i] : glm::mix(s[i - 1], s[i], left / seg);
            left -= seg;
            // the pencil presses less at the ends of a line
            const float k = float(i) / float(s.size() - 1);
            const float press = 0.75f + 0.25f * std::sin(k * std::numbers::pi_v<float>);
            shape.parts.push_back(draw::SdCapsule { .a = s[i - 1], .b = end, .radius = width * 0.5f * press });
        }
    }
    return shape;
}

/// A hand-drawn line from `a` to `b`: a slight bow and a tremor, the same every frame (`seed`).
Polyline handLine(glm::vec2 a, glm::vec2 b, float wobble, size_t seed, int points = 8) {
    const glm::vec2 d = b - a, n = glm::normalize(glm::vec2(-d.y, d.x));
    const float bow = (draw::rnd(seed, 0) - 0.5f) * 2.f * wobble;
    Polyline p;
    for (int i = 0; i <= points; ++i) {
        const float k = float(i) / float(points);
        const float tremor = (draw::rnd(seed, size_t(i) + 1) - 0.5f) * wobble * 0.35f;
        p.push_back(a + d * k + n * (bow * std::sin(k * std::numbers::pi_v<float>) + tremor));
    }
    return p;
}

std::vector<Polyline> cross(glm::vec2 pos, float cell, size_t seed) {
    const float in = cell * 0.24f, w = cell * 0.03f;
    const auto j = [&](size_t i) { return (draw::rnd(seed, i) - 0.5f) * cell * 0.06f; };
    return {
        handLine(pos + glm::vec2(in + j(1), in + j(2)), pos + glm::vec2(cell - in + j(3), cell - in + j(4)), w, seed + 11, 6),
        handLine(pos + glm::vec2(cell - in + j(5), in + j(6)), pos + glm::vec2(in + j(7), cell - in + j(8)), w, seed + 23, 6),
    };
}

std::vector<Polyline> nought(glm::vec2 pos, float cell, size_t seed) {
    const glm::vec2 c = pos + cell * 0.5f;
    const glm::vec2 r = glm::vec2(cell * 0.27f) * glm::vec2(1.f + (draw::rnd(seed, 1) - 0.5f) * 0.12f, 1.f + (draw::rnd(seed, 2) - 0.5f) * 0.12f);
    const float from = draw::rnd(seed, 3) * 2.f * std::numbers::pi_v<float>;
    const float sweep = 2.f * std::numbers::pi_v<float> + 0.35f;   // the pen goes a little past where it began
    constexpr int N = 30;
    Polyline p;
    for (int i = 0; i <= N; ++i) {
        const float a = from - sweep * float(i) / float(N);
        const float k = 1.f + (draw::rnd(seed, size_t(i) + 4) - 0.5f) * 0.05f + 0.06f * float(i) / float(N);
        p.push_back(c + glm::vec2(std::cos(a), std::sin(a)) * r * k);
    }
    return { p };
}

std::vector<Polyline> grid(glm::vec2 board, float side, size_t seed) {
    const float in = side * 0.03f, w = side * 0.006f;
    std::vector<Polyline> lines;
    for (int i = 1; i <= 2; ++i) {
        const float x = board.x + side * float(i) / 3.f, y = board.y + side * float(i) / 3.f;
        lines.push_back(handLine({ x, board.y + in }, { x, board.y + side - in }, w, seed + size_t(i), 10));
        lines.push_back(handLine({ board.x + in, y }, { board.x + side - in, y }, w, seed + 10 + size_t(i), 10));
    }
    return lines;
}

void drawPencil(IRenderer& render, const std::vector<Polyline>& strokes, float width, AColor color, float t) {
    const auto shape = pencil(strokes, width, t);
    if (shape.parts.empty()) return;
    draw::drawShape(render, draw::rasterize(render, { { .shape = &shape, .color = color } }));
}

}   // namespace

TicTacToeView::TicTacToeView(TicTacToeArgs args, AStringView fontFile, std::function<void(ttt::Outcome)> onDone)
    : mArgs(std::move(args)), mOnDone(std::move(onDone)) {
    mFont.font = layout::loadFont(fontFile);
    mFont.fontRendering = FontRendering::ANTIALIASING;
    mFont.align = ATextAlign::LEFT;
    mImages.onLoaded = [this] { redraw(); };
    std::set<AString> keys;
    for (const auto& image : { mArgs.table, mArgs.playerAvatar }) {
        if (image) keys.insert(ImageCache::key(AString(image->id), Tone::NONE));
    }
    mImages.request(keys);
    startGame();
}

AString TicTacToeView::phaseName() const {
    switch (mPhase) {
        case Phase::FADE_IN: return "fade_in";
        case Phase::PLAY: return mTurn == ttt::Mark::X ? "player" : "opponent";
        case Phase::GAME_OVER: return "game_over";
        case Phase::RESULT: return "result";
        case Phase::FADE_OUT: return "fade_out";
        case Phase::DONE: return "done";
    }
    return {};
}

uint32_t TicTacToeView::dice(uint32_t n) { return std::uniform_int_distribution<uint32_t>(0, n - 1)(mRng); }

void TicTacToeView::setPhase(Phase p) {
    mPhase = p;
    mPhaseStart = Clock::now();
    redraw();
}

float TicTacToeView::phaseTime() const { return secs(Clock::now() - mPhaseStart); }

void TicTacToeView::setPaused(bool paused) {
    if (paused) {
        if (!mPausedAt) mPausedAt = Clock::now();
        return;
    }
    if (!mPausedAt) return;
    // every clock of the table moves on by the time the menu was open: the game goes on where it stopped
    const auto away = Clock::now() - *std::exchange(mPausedAt, {});
    for (auto* at : { &mPhaseStart, &mGridAt }) *at += away;
    for (auto* at : { &mBotAt, &mStruckAt }) {
        if (*at) **at += away;
    }
    for (auto& m : mMarks) m.at += away;
    redraw();
}

void TicTacToeView::startGame() {
    mBoard = {};
    mMarks.clear();
    mMarkTextures.clear();
    mStruckAt.reset();
    mGridAt = Clock::now();
    // the first move alternates: she begins the first game (✕), he the second, she the third
    mTurn = mGame % 2 == 0 ? ttt::Mark::X : ttt::Mark::O;
    mBotAt.reset();
    if (mTurn == ttt::Mark::O) opponentMoves();
}

void TicTacToeView::opponentMoves() {
    // he looks at the board a moment, more on a fuller one
    const auto think = THINK_MIN + std::chrono::milliseconds(dice(uint32_t(THINK_SPREAD.count())));
    mBotAt = Clock::now() + think + (mMarks.empty() ? GRID_TIME : 0ms);
}

void TicTacToeView::place(uint8_t cell) {
    mBoard[cell] = mTurn;
    mMarks.push_back({ .cell = cell, .mark = mTurn, .at = Clock::now() });
    mTurn = ttt::other(mTurn);
    afterMove();
}

void TicTacToeView::afterMove() {
    if (!ttt::over(mBoard)) {
        if (mTurn == ttt::Mark::O) opponentMoves();
        redraw();
        return;
    }
    switch (ttt::winner(mBoard)) {
        case ttt::Mark::X: ++mWon; break;
        case ttt::Mark::O: ++mLost; break;
        case ttt::Mark::NONE: break;
    }
    if (ttt::winner(mBoard) != ttt::Mark::NONE) mStruckAt = Clock::now() + MARK_TIME;
    ++mGame;
    setPhase(mGame >= mArgs.games ? Phase::RESULT : Phase::GAME_OVER);
}

void TicTacToeView::next() {
    if (mPhase == Phase::GAME_OVER) {
        startGame();
        setPhase(Phase::PLAY);
        return;
    }
    if (mPhase == Phase::RESULT) setPhase(Phase::FADE_OUT);
}

void TicTacToeView::press(int cell) {
    if (cell < 0) {
        next();
        return;
    }
    if (mPhase != Phase::PLAY || mTurn != ttt::Mark::X || cell >= int(mBoard.size()) || mBoard[size_t(cell)] != ttt::Mark::NONE) return;
    place(uint8_t(cell));
}

void TicTacToeView::finish(unsigned won, unsigned lost) {
    mWon = std::min(won, mArgs.games);
    mLost = std::min(lost, mArgs.games - mWon);
    mGame = mArgs.games;
    setPhase(Phase::FADE_OUT);
}

void TicTacToeView::onPointerPressed(const APointerPressedEvent& event) {
    AView::onPointerPressed(event);
    const glm::vec2 p = event.position;
    if (mPhase == Phase::GAME_OVER || mPhase == Phase::RESULT) {
        const bool onButton = glm::all(glm::greaterThanEqual(p, mButtonPos)) && glm::all(glm::lessThan(p, mButtonPos + mButtonSize));
        if (onButton) next();
        return;
    }
    const auto& g = mGeometry;
    const glm::vec2 inBoard = (p - g.board) / g.cell();
    if (g.side <= 0 || glm::any(glm::lessThan(inBoard, glm::vec2(0))) || glm::any(glm::greaterThanEqual(inBoard, glm::vec2(3)))) return;
    press(int(inBoard.y) * 3 + int(inBoard.x));
}

TicTacToeView::Geometry TicTacToeView::geometry(IRenderer& render) {
    Geometry g;
    const glm::vec2 view = getSize();
    const float m = std::min(view.x, view.y) * 0.04f;
    g.paperPos = view * 0.5f - glm::vec2(std::min(view.x, view.y) * 0.42f);
    g.paperSize = glm::vec2(std::min(view.x, view.y) * 0.84f);
    if (mArgs.table) {
        if (const auto* e = mImages.get(ImageCache::key(AString(mArgs.table->id), Tone::NONE), render); e && e->layout.screen) {
            const auto fit = layout::coverFit({ 0, 0 }, view, glm::vec2(e->size), { 0.5f, 0.5f }, 1.f);
            const glm::vec4 s = *e->layout.screen;
            const glm::vec2 lo = glm::max(fit.map({ s.x, s.y }), glm::vec2(m));
            const glm::vec2 hi = glm::min(fit.map({ s.x + s.z, s.y + s.w }), view - m);
            g.paperPos = lo;
            g.paperSize = glm::max(hi - lo, glm::vec2(1));
        }
    }
    // a row for each player over and under the board, the board as big as the paper lets it be
    const glm::vec2 in = g.paperSize * 0.06f;
    const glm::vec2 avail = g.paperSize - in * 2.f;
    g.side = std::min(avail.x, avail.y / 1.36f);
    g.barH = g.side * 0.13f;
    const float gap = g.side * 0.025f;
    const float total = g.side + (g.barH + gap) * 2.f;
    const glm::vec2 origin = g.paperPos + in + glm::vec2((avail.x - g.side) * 0.5f, (avail.y - total) * 0.5f);
    g.topBar = origin;
    g.board = origin + glm::vec2(0, g.barH + gap);
    g.bottomBar = g.board + glm::vec2(0, g.side + gap);
    return g;
}

void TicTacToeView::text(IRenderer& render, glm::vec2 pos, AStringView s, float size, AColor color, bool centred) {
    mFont.size = unsigned(std::max(9.f, size));
    const float w = draw::textWidth(mFont, s);
    RenderHints::PushColor c(render);
    render.setColor(color);
    render.string({ centred ? pos.x - w * 0.5f : pos.x, pos.y + float(mFont.getAscenderHeight()) }, AString(s), mFont);
}

void TicTacToeView::drawBar(IRenderer& render, glm::vec2 pos, float width, float h, AStringView name, unsigned score,
                            bool active, bool thinking, AColor avatar, const Ref<Image>& picture) {
    // chess.com: the avatar square, the nick beside it, the «clock» on the right (here the games won), white when it is
    // that player's move
    render.rectangle(ASolidBrush { avatar }, pos, glm::vec2(h));
    const auto* e = picture ? mImages.get(ImageCache::key(AString(picture->id), Tone::NONE), render) : nullptr;
    if (e && e->texture) {
        // a head-and-shoulders portrait: the face, the top middle of it, fills the square
        render.rectangle(ATexturedBrush { .texture = e->texture, .uv1 = glm::vec2(0.2f, 0.04f), .uv2 = glm::vec2(0.8f, 0.64f),
                                          .imageRendering = ImageRendering::SMOOTH },
                         pos, glm::vec2(h));
        draw::strokeRect(render, ASolidBrush { INK }, pos, glm::vec2(h), std::max(1.f, h * 0.03f));
    } else {
        const AString initial = AString(name).empty() ? AString("?") : AString(name).substr(0, 1).uppercase();
        text(render, pos + glm::vec2(h * 0.5f, h * 0.14f), initial, h * 0.62f, AColor::WHITE, true);
    }
    text(render, pos + glm::vec2(h * 1.25f, h * 0.06f), name, h * 0.5f, INK);
    if (thinking) text(render, pos + glm::vec2(h * 1.25f, h * 0.58f), tr("думает…"), h * 0.3f, DIM);
    const glm::vec2 clock { h * 1.6f, h * 0.86f };
    const glm::vec2 at = pos + glm::vec2(width - clock.x, (h - clock.y) * 0.5f);
    render.rectangle(ASolidBrush { active ? AColor::WHITE : AColor(0.17f, 0.16f, 0.15f) }, at, clock);
    draw::strokeRect(render, ASolidBrush { INK }, at, clock, std::max(1.f, h * 0.03f));
    text(render, at + glm::vec2(clock.x * 0.5f, clock.y * 0.12f), AString::number(int(score)), clock.y * 0.64f,
         active ? INK : AColor(0.75f, 0.75f, 0.75f), true);
}

void TicTacToeView::drawScene(IRenderer& render, const Geometry& g) {
    const glm::vec2 view = getSize();
    render.rectangle(ASolidBrush { WOOD }, { 0, 0 }, view);
    bool art = false;
    if (mArgs.table) {
        if (const auto* e = mImages.get(ImageCache::key(AString(mArgs.table->id), Tone::NONE), render); e && e->texture) {
            const auto fit = layout::coverFit({ 0, 0 }, view, glm::vec2(e->size), { 0.5f, 0.5f }, 1.f);
            render.rectangle(ATexturedBrush { .texture = e->texture, .imageRendering = ImageRendering::SMOOTH }, fit.pos, fit.size);
            art = true;
        }
    }
    if (!art) render.rectangle(ASolidBrush { PAPER }, g.paperPos, g.paperSize);

    const bool playing = mPhase == Phase::PLAY;
    const AString opponent = mArgs.opponent, player = mArgs.player;
    drawBar(render, g.topBar, g.side, g.barH, opponent, mLost, playing && mTurn == ttt::Mark::O, playing && mBotAt.hasValue(),
            AColor(0.45f, 0.36f, 0.25f));
    drawBar(render, g.bottomBar, g.side, g.barH, player, mWon, playing && mTurn == ttt::Mark::X, false, KUNI_INK, mArgs.playerAvatar);

    // the grid and the finished marks are rasterized once per size, the ones being drawn every frame
    if (std::exchange(mCachedSide, g.side) != g.side) {
        mGrid = {};
        mMarkTextures.clear();
    }
    const float t = progress(mGridAt, GRID_TIME);
    const float pen = g.side * 0.014f;
    if (t < 1.f) {
        drawPencil(render, grid(g.board, g.side, mGame * 31 + 5), pen, GRAPHITE, t);
    } else {
        if (!mGrid.texture) {
            const auto shape = pencil(grid(g.board, g.side, mGame * 31 + 5), pen, 1.f);
            mGrid = draw::rasterize(render, { { .shape = &shape, .color = GRAPHITE } });
        }
        draw::drawShape(render, mGrid);
    }
    for (size_t i = 0; i < mMarks.size(); ++i) {
        const auto& m = mMarks[i];
        const size_t seed = mGame * 97 + i * 13 + m.cell;
        const auto strokes = m.mark == ttt::Mark::X ? cross(g.cellPos(m.cell), g.cell(), seed) : nought(g.cellPos(m.cell), g.cell(), seed);
        const AColor color = m.mark == ttt::Mark::X ? KUNI_INK : HIS_INK;
        const float drawn = progress(m.at, MARK_TIME);
        if (drawn < 1.f) {
            drawPencil(render, strokes, pen * 1.3f, color, drawn);
            continue;
        }
        auto& tex = mMarkTextures[i];
        if (!tex.texture) {
            const auto shape = pencil(strokes, pen * 1.3f, 1.f);
            tex = draw::rasterize(render, { { .shape = &shape, .color = color } });
        }
        draw::drawShape(render, tex);
    }
    if (const auto line = ttt::winningLine(mBoard); line && mStruckAt && Clock::now() >= *mStruckAt) {
        const glm::vec2 a = g.cellPos((*line)[0]) + g.cell() * 0.5f, b = g.cellPos((*line)[2]) + g.cell() * 0.5f;
        const glm::vec2 over = glm::normalize(b - a) * g.cell() * 0.38f;
        drawPencil(render, { handLine(a - over, b + over, g.side * 0.01f, mGame * 7 + 3, 10) }, pen * 1.1f,
                   ttt::winner(mBoard) == ttt::Mark::X ? KUNI_INK : HIS_INK, progress(*mStruckAt, STRIKE_TIME));
    }
}

void TicTacToeView::drawResult(IRenderer& render, const Geometry& g) {
    if (mPhase != Phase::GAME_OVER && mPhase != Phase::RESULT) return;
    // a beat to see the last mark and the strike before the card covers the middle of the board
    if (phaseTime() < secs(MARK_TIME + STRIKE_TIME) + 0.25f) {
        mButtonSize = {};
        return;
    }
    const AString opponent = mArgs.opponent, player = mArgs.player;
    AString title;
    if (mPhase == Phase::RESULT) {
        title = "{} {} : {} {}"_format(player, mWon, mLost, opponent);
    } else {
        switch (ttt::winner(mBoard)) {
            case ttt::Mark::X: title = tr("Победа:") + " " + player; break;
            case ttt::Mark::O: title = tr("Победа:") + " " + opponent; break;
            case ttt::Mark::NONE: title = tr("Ничья"); break;
        }
    }
    const AString button = mPhase == Phase::RESULT ? tr("Дальше") : tr("Следующая партия");
    const glm::vec2 card { g.side * 0.86f, g.side * 0.4f };
    const glm::vec2 at = g.board + (glm::vec2(g.side) - card) * 0.5f;
    render.rectangle(ASolidBrush { AColor(PAPER.r, PAPER.g, PAPER.b, 0.96f) }, at, card);
    draw::strokeRect(render, ASolidBrush { INK }, at, card, std::max(1.5f, g.side * 0.006f));
    text(render, at + glm::vec2(card.x * 0.5f, card.y * 0.12f), title, g.side * 0.065f, INK, true);
    mButtonSize = { card.x * 0.72f, card.y * 0.32f };
    mButtonPos = at + glm::vec2((card.x - mButtonSize.x) * 0.5f, card.y * 0.55f);
    render.rectangle(ASolidBrush { INK }, mButtonPos, mButtonSize);
    text(render, mButtonPos + glm::vec2(mButtonSize.x * 0.5f, mButtonSize.y * 0.2f), button, mButtonSize.y * 0.48f, PAPER, true);
}

void TicTacToeView::render(ARenderContext ctx) {
    AView::render(ctx);
    auto& render = ctx.render;
    const glm::vec2 view = getSize();
    const float fade = secs(FADE);

    if (mPausedAt) {
        // under the game menu: the table as it was, nothing moves (the clocks are moved on by setPaused(false))
        if (mPhase == Phase::FADE_IN || mPhase == Phase::FADE_OUT || mPhase == Phase::DONE) {
            render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, view);
            return;
        }
        mGeometry = geometry(render);
        drawScene(render, mGeometry);
        drawResult(render, mGeometry);
        return;
    }

    if (mPhase == Phase::FADE_IN && phaseTime() < fade) {
        // the manga page is under this view: it goes dark
        render.rectangle(ASolidBrush { AColor(0, 0, 0, phaseTime() / fade) }, { 0, 0 }, view);
        redraw();
        return;
    }
    if (mPhase == Phase::FADE_IN && phaseTime() >= fade * 2.f) {
        mGridAt = Clock::now();
        if (mBotAt) opponentMoves();
        setPhase(Phase::PLAY);
    }
    if (mPhase == Phase::FADE_IN) mGridAt = Clock::now();   // the grid is drawn once the table is up

    mGeometry = geometry(render);
    drawScene(render, mGeometry);
    drawResult(render, mGeometry);

    if (mPhase == Phase::PLAY && mBotAt && Clock::now() >= *mBotAt) {
        mBotAt.reset();
        place(ttt::botMove(mBoard, ttt::Mark::O, [this](uint32_t n) { return dice(n); }));
    }

    float black = 0;
    if (mPhase == Phase::FADE_IN) black = 1.f - (phaseTime() - fade) / fade;
    if (mPhase == Phase::FADE_OUT || mPhase == Phase::DONE) black = phaseTime() / fade;
    if (black > 0) render.rectangle(ASolidBrush { AColor(0, 0, 0, glm::clamp(black, 0.f, 1.f)) }, { 0, 0 }, view);

    if (mPhase == Phase::FADE_OUT && phaseTime() >= fade) {
        mPhase = Phase::DONE;
        if (!std::exchange(mDoneCalled, true)) {
            // not from inside our own render: the callback replaces this overlay
            getThread()->enqueue([done = mOnDone, outcome = ttt::outcome(mWon, mLost)] { done(outcome); });
        }
    }
    if (mPhase != Phase::DONE) redraw();
}

namespace {

class FadeFromBlack : public AView {
public:
    explicit FadeFromBlack(std::function<void()> done) : mDone(std::move(done)) {}

    void render(ARenderContext ctx) override {
        AView::render(ctx);
        const float t = secs(TicTacToeView::Clock::now() - mStart) / secs(FADE);
        ctx.render.rectangle(ASolidBrush { AColor(0, 0, 0, glm::clamp(1.f - t, 0.f, 1.f)) }, { 0, 0 }, getSize());
        if (t < 1.f) {
            redraw();
            return;
        }
        if (mDone) getThread()->enqueue(std::exchange(mDone, {}));
    }

private:
    std::function<void()> mDone;
    TicTacToeView::Clock::time_point mStart = TicTacToeView::Clock::now();
};

}   // namespace

_<AView> fadeFromBlack(std::function<void()> done) {
    auto v = _new<FadeFromBlack>(std::move(done));
    v->setExpanding();
    return v;
}

}   // namespace kn::ui
