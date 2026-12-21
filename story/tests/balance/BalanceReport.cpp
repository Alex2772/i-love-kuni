#include "BalanceReport.h"

#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/AFileOutputStream.h>
#include <AUI/IO/APath.h>
#include <AUI/Platform/AProcess.h>
#include <AUI/Traits/strings.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <iostream>
#include <limits>
#include <map>
#include <mutex>
#include <ranges>
#include <set>
#include <tuple>

namespace balance::report {

namespace {

/// The palette (dataviz reference instance): text inks, the surface, two categorical slots, a neutral for «not passed».
constexpr AStringView STYLE = R"(
:root { color-scheme: light; --surface: #ffffff; --page: #f6f6f4; --text: #191919; --muted: #666666; --grid: #e4e4e0;
        --s1: #257de0; --s2: #f47230; --neutral: #c9c9c4; --bad: #ec4647; }
@media (prefers-color-scheme: dark) {
  :root { color-scheme: dark; --surface: #191919; --page: #111111; --text: #efefef; --muted: #9c9c9c; --grid: #333333;
          --s1: #338ced; --s2: #e76624; --neutral: #4a4a47; --bad: #eb6263; }
}
body { margin: 0; background: var(--page); color: var(--text); font: 15px/1.45 system-ui, sans-serif; }
main { max-width: 1120px; margin: 0 auto; padding: 24px; }
h1 { font-size: 26px; margin: 8px 0 4px; }
h2 { font-size: 19px; margin: 0 0 2px; }
h3 { font-size: 15px; margin: 18px 0 6px; }
section { background: var(--surface); border-radius: 10px; padding: 18px 22px; margin: 18px 0; box-shadow: 0 1px 2px #0002; }
.test { color: var(--muted); font: 12px ui-monospace, monospace; }
.about { color: var(--muted); margin: 6px 0 12px; white-space: pre-line; }
.shares { display: flex; flex-wrap: wrap; gap: 12px; margin: 8px 0; }
.tile { border: 1px solid var(--grid); border-radius: 8px; padding: 10px 14px; min-width: 220px; flex: 1; }
.tile .label { color: var(--muted); font-size: 13px; }
.tile .big { font-size: 28px; font-weight: 600; font-variant-numeric: tabular-nums; }
.tile .ci { color: var(--muted); font-size: 13px; font-variant-numeric: tabular-nums; }
svg { overflow: visible; }
svg text { fill: var(--text); font: 12px system-ui, sans-serif; }
svg .muted { fill: var(--muted); }
svg .grid { stroke: var(--grid); }
table { border-collapse: collapse; font-size: 13px; margin: 6px 0; }
td, th { border-bottom: 1px solid var(--grid); padding: 3px 10px 3px 0; text-align: left; vertical-align: top; }
th { color: var(--muted); font-weight: 500; }
td.num { text-align: right; font-variant-numeric: tabular-nums; }
details { margin: 6px 0; }
summary { cursor: pointer; color: var(--s1); }
ol.choices { columns: 2; column-gap: 28px; font-size: 13px; margin: 6px 0; }
ol.choices li.fight { font-weight: 600; }
          ol.choices .delta { color: #92928c; font-weight: 400; }
.verdict-bad { color: var(--bad); font-weight: 600; }
.legend { display: flex; gap: 16px; font-size: 13px; color: var(--muted); margin: 4px 0; }
.funnel td.bar { width: 340px; }
.funnel td.bar div { height: 12px; border-radius: 3px; background: var(--s1); }
.funnel tr.cut td { font-weight: 600; }
.funnel tr.cut td.bar div { background: var(--s2); }
.tile .why { color: var(--muted); font-size: 12px; margin-top: 4px; }
.tile .verdict-bad { font-size: 12px; margin-top: 4px; }
.axis { color: var(--muted); font-size: 12px; margin: 0 0 6px; }
h4 { font-size: 14px; margin: 14px 0 4px; color: var(--muted); font-weight: 500; }
.legend i { display: inline-block; width: 10px; height: 10px; border-radius: 2px; margin-right: 5px; vertical-align: -1px; }
)";

AString number(double v, int digits = 2) { return "{:.{}f}"_format(v, digits); }

/// «12.3 %», «0.042 %» for the rare ones.
AString percent(double p) {
    if (p == 0) return "0 %";
    if (p < 0.1) return number(p, 3) + " %";
    if (p < 10) return number(p, 2) + " %";
    return number(p, 1) + " %";
}

AString paceLabel(double cps) { return "{} кликов/с{}"_format(int(cps), cps > HUMAN_CPS ? " (автокликер)" : ""); }

/// Escaped for HTML text.
AString escape(AStringView text) {
    AString out;
    for (const auto c : AString(text)) {
        switch (c) {
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '&': out += "&amp;"; break;
            case '"': out += "&quot;"; break;
            case '\'': out += "&#39;"; break;
            default: out += c;
        }
    }
    return out;
}

// ---------------------------------------------------------------------------------------------------------------------
// Charts

/// A horizontal bar chart: one row per label, one bar per series in it.
struct Row {
    AString label;
    AVector<double> values;   // per series, percent
};
Html legendSwatch(size_t series, AStringView label) { return "<span><i style='background:var(--s{})'></i>{}</span>"_format(series + 1, escape(label)); }

Html hbars(const AVector<Row>& rows, const AVector<AString>& series) {
    constexpr int LABEL = 260, WIDTH = 1'020, BAR = 14, GAP = 2, ROW_GAP = 10;
    const int perRow = int(series.size()) * (BAR + GAP) - GAP + ROW_GAP;
    const int height = int(rows.size()) * perRow + 24;
    double top = 1;
    for (const auto& r : rows) top = std::max(top, std::ranges::max(r.values));
    const double scale = (WIDTH - LABEL - 90) / top;
    Html svg = "<svg viewBox='0 0 {} {}' width='100%' role=img>"_format(WIDTH, height);
    for (int tick = 0; tick <= 4; ++tick) {
        const double x = LABEL + scale * top * tick / 4;
        svg += "<line class=grid x1='{0}' x2='{0}' y1='0' y2='{1}'/><text class=muted x='{0}' y='{2}' text-anchor=middle>{3}</text>"_format(
            x, height - 16, height - 3, percent(top * tick / 4));
    }
    for (size_t r = 0; r < rows.size(); ++r) {
        const int y = int(r) * perRow;
        svg += "<text x='{}' y='{}' text-anchor=end>{}</text>"_format(LABEL - 8, y + (perRow - ROW_GAP) / 2 + 4, escape(rows[r].label));
        for (size_t s = 0; s < rows[r].values.size(); ++s) {
            const double v = rows[r].values[s];
            const int by = y + int(s) * (BAR + GAP);
            const double w = std::max(v > 0 ? 2.0 : 0.0, v * scale);
            svg += "<rect x='{}' y='{}' width='{}' height='{}' rx='3' fill='var(--s{})'><title>{}: {}</title></rect>"_format(
                LABEL, by, w, BAR, s + 1, escape(series[s]), percent(v));
            svg += "<text x='{}' y='{}'>{}</text>"_format(LABEL + w + 6, by + BAR - 3, percent(v));
        }
    }
    svg += "</svg>";
    if (series.size() < 2) return svg;
    Html legend = "<div class=legend>";
    for (size_t s = 0; s < series.size(); ++s) legend += legendSwatch(s, series[s]);
    return legend + "</div>" + svg;
}

/// A bar of a vertical histogram: how many playthroughs have the value, how many of them with the tile's outcome.
struct Bar {
    size_t count = 0;
    size_t yes = 0;
};
/// The bars by value, and the column of the population with no value.
struct Bars {
    std::map<int, Bar> byValue;
    Bar missing;

    void add(AOptional<int> value, bool yes) {
        auto& bar = value ? byValue[*value] : missing;
        ++bar.count;
        bar.yes += yes;
    }
    [[nodiscard]] Bar total() const {
        Bar t = missing;
        for (const auto& [v, bar] : byValue) {
            t.count += bar.count;
            t.yes += bar.yes;
        }
        return t;
    }
    /// Only the playthroughs with the outcome: the zoomed view.
    [[nodiscard]] Bars onlyYes() const {
        Bars out { .missing = { missing.yes, missing.yes } };
        for (const auto& [v, bar] : byValue) {
            if (bar.yes > 0) out.byValue[v] = { bar.yes, bar.yes };
        }
        return out;
    }
};

/// A vertical histogram of stacked bars, blue (the outcome) under grey (the rest), the «—» column first if there is one,
/// `marker` a dashed line before its value.
struct VBars {
    const Bars& bars;
    Legend legend;
    AString missing;
    AOptional<int> marker;
    AString markerLabel;
};
Html vbars(const VBars& args) {
    const auto& values = args.bars.byValue;
    const auto& marker = args.marker;
    const auto total = args.bars.total();
    if (total.count == 0) return note("(ни одно прохождение выборки сюда не дошло)");
    const bool hasMissing = args.bars.missing.count > 0;
    const int from = values.empty() ? 0 : marker ? std::min(values.begin()->first, *marker - 1) : values.begin()->first;
    const int to = values.empty() ? -1 : marker ? std::max(values.rbegin()->first, *marker) : values.rbegin()->first;
    size_t top = std::max<size_t>(1, args.bars.missing.count);
    for (const auto& [v, bar] : values) top = std::max(top, bar.count);
    constexpr int HEIGHT = 170, BOTTOM = 38, LEFT = 8, GAP = 2;
    const int columns = std::max(0, to - from + 1) + (hasMissing ? 2 : 0);   // «—» and a blank column after it
    const int step = std::clamp(900 / std::max(columns, 1), 18, 64);
    const int width = LEFT * 2 + columns * step;
    const auto heightOf = [&](size_t n) { return double(HEIGHT - 36) * double(n) / double(top); };   // the marker's label above the tallest
    const auto pct = [&](size_t n) { return percent(100.0 * double(n) / double(total.count)); };
    Html svg = "<svg viewBox='0 0 {} {}' width='{}' role=img>"_format(width, HEIGHT + BOTTOM, std::min(width, 1'060));
    svg += "<line class=grid x1='0' x2='{}' y1='{}' y2='{}'/>"_format(width, HEIGHT, HEIGHT);
    const auto column = [&](int x, AStringView label, Bar bar) {
        if (bar.count > 0) {
            const double hYes = heightOf(bar.yes), hNo = heightOf(bar.count - bar.yes);
            const auto tip = "{}: {} прохожд. ({} всех); {}: {}, {}: {}"_format(label, bar.count, pct(bar.count), args.legend.yes, bar.yes, args.legend.no,
                                                                             bar.count - bar.yes);
            // blue anchored to the baseline, grey on top of it with a surface gap
            if (bar.yes > 0) {
                svg += "<rect x='{}' y='{}' width='{}' height='{}' rx='3' fill='var(--s1)'><title>{}</title></rect>"_format(
                    x + 2, HEIGHT - hYes, step - 4, std::max(hYes, 1.5), escape(tip));
            }
            if (bar.count > bar.yes) {
                const double bottom = HEIGHT - hYes - (bar.yes > 0 ? GAP : 0);
                svg += "<rect x='{}' y='{}' width='{}' height='{}' rx='3' fill='var(--neutral)'><title>{}</title></rect>"_format(
                    x + 2, bottom - hNo, step - 4, std::max(hNo, 1.5), escape(tip));
            }
            svg += "<text class=muted x='{}' y='{}' text-anchor=middle>{}</text>"_format(x + step / 2, HEIGHT - hYes - hNo - 6, bar.count);
        }
        svg += "<text x='{}' y='{}' text-anchor=middle>{}</text>"_format(x + step / 2, HEIGHT + 15, escape(label));
    };
    if (hasMissing) column(LEFT, "—", args.bars.missing);
    const int origin = LEFT + (hasMissing ? 2 * step : 0);
    for (int v = from; v <= to; ++v) {
        const auto it = values.find(v);
        column(origin + (v - from) * step, "{}"_format(v), it == values.end() ? Bar {} : it->second);
    }
    if (marker && !values.empty()) {
        const int x = origin + (*marker - from) * step;
        svg += "<line x1='{0}' x2='{0}' y1='4' y2='{1}' stroke='var(--text)' stroke-dasharray='4 3'/><text x='{2}' y='12'>{3}</text>"_format(
            x, HEIGHT + 4, x + 4, escape(args.markerLabel));
    }
    svg += "<text class=muted x='{}' y='{}' text-anchor=middle>всего {} прохождений</text></svg>"_format(width / 2, HEIGHT + 33, total.count);
    Html legend = "<div class=legend><span><i style='background:var(--s1)'></i>{} — {} ({})</span>"_format(escape(args.legend.yes), total.yes, pct(total.yes));
    if (total.count > total.yes) {
        legend += "<span><i style='background:var(--neutral)'></i>{} — {} ({})</span>"_format(escape(args.legend.no), total.count - total.yes,
                                                                                          pct(total.count - total.yes));
    }
    legend += "</div>";
    const auto missing = hasMissing ? "<p class=axis>«—»: {}</p>"_format(escape(args.missing)) : AString();
    return legend + svg + missing;
}

/// The tile's chart (THE RULE in BalanceReport.h): the bars over the tile's population, blue its outcome; a zoom to the
/// blue alone when it is too thin to see; red if the blue is not the tile.
struct TileChart {
    AString title;
    AString subtitle;
    const Tile& tile;
    const Bars& bars;
    Legend legend;
    AString missing;
    AOptional<int> marker;
    AString markerLabel;
};
Html tileChart(const TileChart& args) {
    const auto& share = args.tile.share;
    const auto total = args.bars.total();
    Html html = "<h3>{}</h3><p class=about>{}</p>"_format(escape(args.title), escape(args.subtitle));
    html += vbars({ .bars = args.bars, .legend = args.legend, .missing = args.missing, .marker = args.marker, .markerLabel = args.markerLabel });
    if (total.count != share.of || total.yes != share.count) {
        return html + "<p class=verdict-bad>График не равен плитке «{}»: на нём {} из {}, в плитке {} из {}.</p>"_format(
                          escape(args.tile.label), total.yes, total.count, share.count, share.of);
    }
    html += note("Синее — это плитка рядом, {}: {} из {} ({}), {}."_format(args.tile.label, share.count, share.of, percent(share.percent()),
                                                                     paceLabel(share.clickerCps)));
    // the blue too thin to read next to the grey: the zoom to the blue alone
    size_t tallest = 0, tallestYes = 0;
    for (const auto& [v, bar] : args.bars.byValue) {
        tallest = std::max(tallest, bar.count);
        tallestYes = std::max(tallestYes, bar.yes);
    }
    tallest = std::max(tallest, args.bars.missing.count);
    tallestYes = std::max(tallestYes, args.bars.missing.yes);
    if (total.yes == 0 || tallestYes * 20 >= tallest) return html;   // thinner than 1/20 of the tallest bar: a few pixels
    const auto only = args.bars.onlyYes();
    html += "<h4>Крупнее: только те, у кого «{}» — {} прохождений из {}, свой масштаб</h4>"_format(escape(args.legend.yes), share.count, share.of);
    return html + vbars({ .bars = only, .legend = args.legend, .missing = args.missing, .marker = args.marker, .markerLabel = args.markerLabel });
}

// ---------------------------------------------------------------------------------------------------------------------
// Choices

std::set<uint32_t> textsOf(const Playthrough& p) {
    std::set<uint32_t> out;
    for (const auto& c : p.choices) out.insert(c.text);
    return out;
}

Html choiceList(const Playthrough& p) {
    // what each button gave: the ledger from this choice to the next (the last one: to the end), kept by replays
    const bool withChanges = p.ledgerAtChoice.size() == p.choices.size() + 1;
    Html list = "<ol class=choices>";
    for (size_t i = 0; i < p.choices.size(); ++i) {
        const auto& c = p.choices[i];
        AString changes;
        if (withChanges) {
            for (const auto& change : ledgerChanges(p.ledgerAtChoice[i], p.ledgerAtChoice[i + 1])) changes += (changes.empty() ? "" : " · ") + change;
        }
        list += "<li{}>{}{}</li>"_format(c.fight ? " class=fight" : "", escape(choiceText(c.text)),
                                         changes.empty() ? AString() : " <span class=delta>· " + escape(changes) + "</span>");
    }
    return list + "</ol>";
}

/// A choice that sets the playthroughs of a share apart: how often they took it, how often the whole sample did.
struct Distinctive {
    uint32_t text;
    double here;
    double everywhere;
};

/// The options most of the share took and the sample at large mostly did not, the most telling first.
AVector<Distinctive> distinctive(const Share& s) {
    const auto& all = sample(s.clickerCps).playthroughs;
    std::map<uint32_t, size_t> inOutcome, inAll;
    for (const auto& p : s.routes) {
        for (const auto t : textsOf(p.get())) ++inOutcome[t];
    }
    for (const auto& p : all) {
        for (const auto t : textsOf(p)) ++inAll[t];
    }
    AVector<Distinctive> out;
    for (const auto& [t, n] : inOutcome) {
        const double here = double(n) / double(s.routes.size());
        const double everywhere = double(inAll[t]) / double(all.size());
        if (here >= 0.6 && here >= 1.5 * everywhere) out.push_back({ t, here, everywhere });
    }
    std::ranges::sort(out, std::greater {}, [](const Distinctive& d) { return d.here - d.everywhere; });
    return out;
}

Html distinctiveTable(const AVector<Distinctive>& choices) {
    if (choices.empty()) return note("Ни одна кнопка не выделяет их: доля решает не один выбор, а сумма многих.");
    constexpr size_t ROWS = 14;
    Html html = "<table><tr><th>выбор</th><th>у них</th><th>у всех</th></tr>";
    for (const auto& c : choices | std::views::take(ROWS)) {
        html += "<tr><td>{}</td><td class=num>{}</td><td class=num>{}</td></tr>"_format(escape(choiceText(c.text)), percent(100 * c.here), percent(100 * c.everywhere));
    }
    return html + "</table>";
}

// ---------------------------------------------------------------------------------------------------------------------
// The head of the report and the file

/// The endings of the samples side by side (each sample a series: «10 кликов/с», «70 кликов/с»).
Html endings(const AVector<std::reference_wrapper<const Sample>>& samples) {
    AVector<AString> series;
    std::map<AString, AVector<double>> shares;
    for (size_t s = 0; s < samples.size(); ++s) {
        const auto& sample = samples[s].get();
        series.push_back(paceLabel(sample.clickerCps));
        const double whole = double(sample.whole());
        for (const auto& p : sample.playthroughs) {
            if (p.broken) continue;
            auto& v = shares[p.ending];
            v.resize(samples.size());
            v[s] += 100.0 / whole;
        }
    }
    AVector<Row> rows;
    for (const auto& [ending, v] : shares) rows.push_back({ ending, v });
    std::ranges::sort(rows, std::greater {}, [](const Row& r) { return r.values.front(); });
    return hbars(rows, series);
}

/// Every fight of a sample: how often it is met, beatable, won; the clicks a second it needs.
Html fights(const Sample& sample) {
    struct Stats {
        size_t met = 0, beatable = 0, won = 0;
        float minCps = std::numeric_limits<float>::max(), maxCps = 0;
    };
    std::map<AString, Stats> table;
    for (const auto& p : sample.playthroughs) {
        for (const auto& f : p.fights) {
            auto& s = table[f.name];
            ++s.met;
            s.beatable += f.beatable;
            s.won += f.won();
            s.minCps = std::min(s.minCps, f.cpsNeeded());
            s.maxCps = std::max(s.maxCps, f.cpsNeeded());
        }
    }
    const double n = double(sample.playthroughs.size());
    Html html = "<table><tr><th>бой</th><th>встречен</th><th>одолим при {0}</th><th>выигран</th><th>нужно кликов/с</th></tr>"_format(int(sample.clickerCps));
    for (const auto& [name, s] : table) {
        html += "<tr><td>{}</td><td class=num>{} ({})</td><td class=num>{}</td><td class=num>{}</td><td class=num>{} … {}</td></tr>"_format(
            escape(name), s.met, percent(100.0 * double(s.met) / n), s.beatable, s.won, number(s.minCps, 1), number(s.maxCps, 1));
    }
    return html + "</table>";
}

/// The head of the report: the samples, how long they took, the endings and the broken playthroughs.
Html summary() {
    const auto& human = sample(HUMAN_CPS);
    const auto& cheat = sample(AUTOCLICKER_CPS);
    Html h = "<section><h2>Выборка</h2><p class=about>Монте-Карло: {} прохождений «равномерно случайного игрока» (на каждом "
             "выборе любая показанная кнопка равновероятна; сид i у прохождения i, так что выборка одна и та же при каждом запуске). "
             "Кликеры не играются, а решаются по темпу: {} — честная рука, {} — автокликер. Игроки двух темпов — те же "
             "люди: при {} заново сыграны только {} прохождений, где бой одолим на одном темпе и нет на другом. "
             "Доли — среди целых (не сломанных) прохождений, в скобках 95% интервал Уилсона. Сыграно за {} с.</p>"_format(
                 human.playthroughs.size(), paceLabel(HUMAN_CPS), paceLabel(AUTOCLICKER_CPS), paceLabel(AUTOCLICKER_CPS), cheat.played,
                 number(human.seconds + cheat.seconds, 1));
    h += "<h3>Концовки</h3>" + endings({ human, cheat });
    h += "<h3>Бои</h3>" + fights(human);
    h += broken(human);
    return h + "</section>";
}

APath repoRoot() {
    for (auto p = APath::workingDir();; p = p.parent()) {
        if ((p / "docs").isDirectoryExists() && (p / "story" / "src").isDirectoryExists()) return p;
        if (p.parent() == p || p.empty()) return APath::workingDir();
    }
}

/// The tests that have a section: the running test's neighbours, its suite in its file, in the order they are declared.
AVector<AString> testsOfThisFile(const ::testing::TestInfo& current) {
    AVector<AString> out;
    const auto& unit = *::testing::UnitTest::GetInstance();
    for (int s = 0; s < unit.total_test_suite_count(); ++s) {
        const auto& suite = *unit.GetTestSuite(s);
        if (AStringView(suite.name()) != current.test_suite_name()) continue;
        for (int t = 0; t < suite.total_test_count(); ++t) {
            const auto& test = *suite.GetTestInfo(t);
            if (AStringView(test.file()) == current.file()) out.push_back(test.name());
        }
    }
    return out;
}

/// Writes a file through a temp file and a rename.
void writeAtomically(const APath& file, AStringView text) {
    const auto temp = file.parent() / ".{}.{}.tmp"_format(file.filename(), AProcess::self()->getPid());
    AFileOutputStream(temp) << AString(text).toStdString();
    APath::move(temp, file);
}

AString readFile(const APath& file) { return AString::fromUtf8(AByteBuffer::fromStream(AFileInputStream(file))); }

AString dateOf(std::time_t t) { return "{:%Y-%m-%d %H:%M} UTC"_format(std::chrono::floor<std::chrono::minutes>(std::chrono::system_clock::from_time_t(t))); }

}   // namespace

void page::writeFragment(const APath& dir, AStringView name, AStringView html) {
    dir.makeDirs();
    writeAtomically(dir / "{}.html"_format(name), html);
}

Html page::assemble(const Page& page) {
    const auto fragment = [&](AStringView name) { return page.dir / "{}.html"_format(name); };
    for (const auto& file : page.dir.listDir(AFileListFlags::REGULAR_FILES)) {
        const auto name = file.filenameWithoutExtension();
        if (file.extension() != "html" || name == SAMPLE || page.tests.contains(name)) continue;
        file.removeFile();   // a test that is gone
    }
    Html out = "<!DOCTYPE html><html lang=ru><head><meta charset=utf-8><title>Баланс игры</title><style>" + AString(STYLE) +
               "</style></head><body><main><h1>Баланс игры: маршруты в цифрах</h1><p class=test>story/tests/balance/GameBalanceTest.cpp</p>";
    if (const auto sample = fragment(SAMPLE); sample.isRegularFileExists()) {
        out += readFile(sample);
    }
    for (const auto& test : page.tests) {
        const auto file = fragment(test);
        if (!file.isRegularFileExists()) {
            out += "<section id='{0}'><p class=test>TEST({1}, {0})</p>{2}</section>"_format(escape(test), escape(page.suite), note("ещё не запускался"));
            continue;
        }
        if (const auto time = file.fileModifyTime(); time < page.binaryTime) {
            out += "<p class=test>из прогона {}, до последней сборки:</p>"_format(dateOf(time));
        }
        out += readFile(file);
    }
    return out + "</main></body></html>\n";
}

void section(Section s) {
    const auto& test = *::testing::UnitTest::GetInstance()->current_test_info();
    const AString name = test.name();
    Html html = "<section id='{0}'><p class=test>TEST({1}, {0})</p><h2>{2}</h2><p class=about>{3}</p>"_format(
        escape(name), escape(test.test_suite_name()), escape(s.title), escape(s.about));
    for (auto& b : s.blocks) html += b;
    html += "</section>";

    static std::mutex mutex;   // the fragments and the page, if tests ever run on threads
    std::unique_lock lock(mutex);
    const auto out = repoRoot() / "out";
    const auto dir = out / "game_balance";
    page::writeFragment(dir, name, html);
    static std::once_flag sample;
    std::call_once(sample, [&] { page::writeFragment(dir, page::SAMPLE, summary()); });
    writeAtomically(out / "game_balance.html", page::assemble({
        .dir = dir,
        .suite = test.test_suite_name(),
        .tests = testsOfThisFile(test),
        .binaryTime = AProcess::self()->getPathToExecutable().fileModifyTime(),
    }));
}

Html shares(AVector<Tile> tiles) {
    Html html = "<div class=shares>";
    for (const auto& [label, s, zero, who] : tiles) {
        const auto pace = paceLabel(s.clickerCps);
        std::cout << "[ BALANCE  ] {} · {}: {} [{} … {}], {} of {}\n"_format(label, pace, percent(s.percent()), percent(s.lowPercent()),
                                                                          percent(s.highPercent()), s.count, s.of);
        const auto [big, ci, why] = [&]() -> std::tuple<AString, AString, AString> {
            if (s.of == 0) return { "—", "некого считать: ни одного прохождения с условием", "" };
            if (s.count > 0) return { percent(s.percent()), "[{} … {}] · {} из {}"_format(percent(s.lowPercent()), percent(s.highPercent()), s.count, s.of), "" };
            return kn::match(
                zero,
                [&](ZeroUnexplained) -> std::tuple<AString, AString, AString> {
                    return { "ни разу", "из {} {}"_format(s.of, who), "<div class=verdict-bad>не объяснено: возможно ли это, ни один тест не говорит</div>" };
                },
                [&](ZeroByDesign) -> std::tuple<AString, AString, AString> { return { "0", "из {} {} — так задумано"_format(s.of, who), "" }; },
                [&](const ZeroNotAssembled& z) -> std::tuple<AString, AString, AString> {
                    return { "ни разу", "из {} {}"_format(s.of, who), "<div class=why>{}</div>"_format(escape(z.proof)) };
                });
        }();
        html += "<div class=tile><div class=label>{} · {}</div><div class=big>{}</div><div class=ci>{}</div>{}</div>"_format(escape(label), pace, escape(big),
                                                                                                                         escape(ci), why);
    }
    return html + "</div>";
}

Html facts(AVector<Fact> facts) {
    Html html = "<div class=shares>";
    for (const auto& [label, yes, detail] : facts) {
        std::cout << "[ BALANCE  ] {}: {}\n"_format(label, yes ? "да" : "нет");
        html += "<div class=tile><div class=label>{}</div><div class='big{}'>{}</div><div class=ci>{}</div></div>"_format(
            escape(label), yes ? "" : " verdict-bad", yes ? "да" : "нет", escape(detail));
    }
    return html + "</div>";
}

/// The tile's population with each playthrough's value and outcome.
Bars barsOf(const Share& share, const std::function<AOptional<int>(const Playthrough&)>& value) {
    Bars bars;
    const auto& [cps, outcome, among] = share.measured;
    for (const auto& p : sample(cps).playthroughs) {
        if (p.broken || (among && !among(p))) continue;
        bars.add(value(p), outcome(p));
    }
    return bars;
}

Html checkHistogram(const CheckHistogram& args) {
    const auto& share = args.tile.share;
    AString bond;
    for (const auto& p : sample(share.clickerCps).playthroughs) {
        if (const auto c = p.check(args.threshold.name)) {
            bond = c->bond;
            break;
        }
    }
    const auto bars = barsOf(share, [&](const Playthrough& p) -> AOptional<int> {
        if (const auto c = p.check(args.threshold.name)) return c->value;
        return std::nullopt;
    });
    return tileChart({
        .title = args.title,
        .subtitle = "{} перед проверкой «{}» (первая проверка за прохождение); линия — порог, цвет — исход плитки"_format(
            bond.empty() ? AString("значение") : bond, args.threshold.name),
        .tile = args.tile,
        .bars = bars,
        .legend = args.legend,
        .missing = args.missing,
        .marker = args.threshold.value,
        .markerLabel = "≥ {}: {}"_format(args.threshold.value, args.threshold.name),
    });
}

Html histogram(const Histogram& args) {
    const auto bars = barsOf(args.tile.share, args.value);
    return tileChart({
        .title = args.title,
        .subtitle = args.subtitle,
        .tile = args.tile,
        .bars = bars,
        .legend = args.legend,
        .missing = args.missing,
        .marker = args.marker,
        .markerLabel = args.markerLabel,
    });
}

Html funnel(const Funnel& args) {
    const auto& share = args.tile.share;
    const auto passing = balance::funnel(args.gates, share.clickerCps);
    const auto whole = sample(share.clickerCps).whole();
    // the passing part of the row above, per gate; a gate nobody came to has none
    AVector<AOptional<double>> ofAbove;
    for (size_t g = 0; g < passing.size(); ++g) {
        const size_t above = g == 0 ? whole : passing[g - 1];
        ofAbove.push_back(above == 0 ? AOptional<double>() : AOptional<double>(100.0 * double(passing[g]) / double(above)));
    }
    const auto tightest = std::ranges::min_element(ofAbove, [](const AOptional<double>& a, const AOptional<double>& b) {
        return a.valueOr(101.0) < b.valueOr(101.0);
    }) - ofAbove.begin();
    const auto percentOfAll = [&](size_t n) { return whole == 0 ? 0.0 : 100.0 * double(n) / double(whole); };

    Html html = "<h3>{}</h3><table class=funnel><tr><th>условие (все строки выше тоже)</th><th>прошли</th><th>из строки выше</th>"
                "<th>от всех</th><th></th></tr>"_format(escape(args.title));
    html += "<tr><td>все целые прохождения, {}</td><td class=num>{}</td><td></td><td class=num>100 %</td><td class=bar><div style='width:100%'></div></td></tr>"_format(
        paceLabel(share.clickerCps), whole);
    for (size_t g = 0; g < args.gates.size(); ++g) {
        const bool cut = ptrdiff_t(g) == tightest;
        const auto above = ofAbove[g] ? percent(*ofAbove[g]) : AString("—");
        html += "<tr{}><td>{}{}</td><td class=num>{}</td><td class=num>{}</td><td class=num>{}</td><td class=bar><div style='width:{}%'></div></td></tr>"_format(
            cut ? " class=cut" : "", escape(args.gates[g].label), cut ? " ← режет сильнее всех" : "", passing[g], above, percent(percentOfAll(passing[g])),
            number(std::max(percentOfAll(passing[g]), passing[g] > 0 ? 0.3 : 0.0), 2));
    }
    html += "</table>";
    const size_t last = passing.empty() ? whole : passing.back();
    if (last != share.count) {
        return html + "<p class=verdict-bad>Последняя строка ({}) не равна плитке «{}» ({}): воронка не повторяет условие истории.</p>"_format(
                          last, escape(args.tile.label), share.count);
    }
    const auto conditional = share.of == whole ? AString() : " (плитка — доля среди {}, отсюда другой процент)"_format(share.of);
    return html + note("Последняя строка — это и есть плитка «{}»: {} прохождений{}."_format(args.tile.label, share.count, conditional));
}

Html routes(const Share& s, size_t limit) {
    if (s.routes.empty()) return note("Ни одного такого прохождения в выборке.");
    Html html = "<h3>Чем эти прохождения отличаются</h3>" + distinctiveTable(distinctive(s));
    for (size_t i = 0; i < std::min(limit, s.routes.size()); ++i) {
        const auto& p = s.routes[i].get();
        html += "<details><summary>Прохождение {} из {}: {} · {} выборов</summary>{}</details>"_format(i + 1, s.routes.size(), escape(p.ending), p.choices.size(),
                                                                                                    choiceList(p));
    }
    return html;
}

Html route(AStringView title, const Replay& replay) {
    static constexpr std::array<std::pair<Night, AStringView>, 3> NIGHT_NAMES { {
        { Night::KUNI, "Куни" },
        { Night::YARA, "Яра" },
        { Night::NIKA, "Ника" },
    } };
    const auto& p = replay.playthrough;
    Html html = "<h3>{}</h3>"_format(escape(title));
    if (replay.diverged) html += "<p class=verdict-bad>Маршрут не проходится: {}</p>"_format(escape(*replay.diverged));
    AString nights;
    for (const auto& [night, name] : NIGHT_NAMES) {
        if (p.saw(night)) nights += (nights.empty() ? "" : ", ") + AString(name);
    }
    html += "<p class=about>{}: концовка {}; ночи: {}; её свой образ в «Утре»: {}; {} сохранённых шагов маршрута, {} выборов всего.</p>"_format(
        paceLabel(p.clickerCps), escape(p.ending), nights.empty() ? AString("нет") : nights, p.has(story::Moment::KUNI_SHOWED_HER_OWN_LOOK) ? "да" : "нет",
        replay.route.size(), p.choices.size());
    html += "<details><summary>Все выборы маршрута</summary>" + choiceList(p) + "</details>";
    if (!p.checks.empty()) {   // the thresholds the road met, with what it had: the margins
        Html checks = "<ol class=choices>";
        for (const auto& c : p.checks) {
            checks += "<li{}>{}: {} = {} — {}</li>"_format(c.pass ? "" : " class=verdict-bad", escape(c.threshold), escape(c.bond), c.value, c.pass ? "пройден" : "не пройден");
        }
        html += "<details><summary>Пороги на маршруте</summary>" + checks + "</ol></details>";
    }
    return html;
}

Html broken(const Sample& sample) {
    std::map<AString, AVector<std::reference_wrapper<const Playthrough>>> byWhat;
    for (const auto& p : sample.playthroughs) {
        if (p.broken) byWhat[*p.broken].emplace_back(p);
    }
    if (byWhat.empty()) return "<h3>Сломанные прохождения</h3>" + note("Нет: ни одно прохождение выборки не сломало инвариант истории.");
    Html html = "<h3 class=verdict-bad>Сломанные прохождения</h3>";
    for (const auto& [what, list] : byWhat) {
        html += "<p><b>{} прохожд.</b>: {}</p>"_format(list.size(), escape(what));
        html += "<details><summary>Выборы первого из них</summary>{}</details>"_format(choiceList(list.front()));
    }
    return html;
}

Html note(AStringView text) { return "<p class=about>{}</p>"_format(escape(text)); }

Html buttons(AStringView title, AStringView about, std::span<const AString> texts) {
    Html list = "<ol class=choices>";
    for (const auto& text : texts) list += "<li>{}</li>"_format(escape(text));
    return "<h3>{}</h3><p class=about>{}</p>"_format(escape(title), escape(about)) + list + "</ol>";
}

}   // namespace balance::report
