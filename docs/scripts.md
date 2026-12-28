# Writing indicators and strategies

[Back to the README](../README.md) | [Function reference](script-reference.md) | [Testing a strategy](strategy-tools.md)

A script is C++ text. The app compiles it with the installed Microsoft compiler and runs it once for every bar, from the oldest to the
newest. The names follow Pine (`ta.sma`, `strategy.entry`, `plot`), so scripts read much like Pine, but the language is C++20: Pine
source does not run here.

## Where to write them

Open the **C++ Editor**. *New indicator* and *New strategy* start from a small working script. `Ctrl + Enter` compiles it and puts it
on the chart. An error is shown with its line, and you can jump there. Scripts you save are under *Indicators > My scripts*. The ones
that ship with the app are the files in [`scripts/`](../scripts).

The first compile of a script takes a second or two. The result is kept, so the same text is not compiled twice.

## An indicator

```cpp
#include <bt/script.h>

INDICATOR("My average", .shorttitle = "MA", .overlay = true)
{
  int    length = input(20, "Length", {.min = 1});
  Source src    = input(close, "Source");
  Color  tint   = input.color(0x2962ff, "Color");

  void bar() {
    double ma = ta.sma(src, length);
    plot(ma, "MA", {.color = tint, .linewidth = 2});
    bgcolor(close > ma ? color.fade(color.green, 90) : color.fade(color.red, 90));
  }
};
```

Three parts, always in this order:

1. `INDICATOR("name", options)` or `STRATEGY("name", options)`. `.overlay = true` draws on the price, `false` in a pane below.
2. **Members** between the braces: inputs, and everything that has to be remembered from bar to bar.
3. `void bar()`, which runs once for every bar. End the script with `};`.

## What differs from what you may expect

| | |
|---|---|
| **History** | `close` is this bar, `close[1]` the one before. For a history of your own values declare a member `Series<double> trend;`, assign to it on every bar, and read `trend[1]`. |
| **Remembering** | Members keep their value. Variables inside `bar()` are new on every bar. |
| **No value** | `na` means there is none. Test with `na(x)`, replace with `nz(x)` or `nz(x, 5.0)`. Every comparison with it is false, except `!=`: use `ne(a, b)` instead of `a != b`. |
| **Division** | Whole numbers divide as in C++: `5 / 2` is 2. Write `5 / 2.0`. |
| **Choosing** | `on ? high : 0` does not compile. Write `on ? high : 0.0`. |
| **Big numbers** | An `int` ends at about 2.1 billion. Times are in milliseconds and larger than that, so use `double`: `days * 86400000.0`. |
| **Options** | Options in `{.name = value}` must be in the order in which the [reference](script-reference.md) lists them. |
| **Input names** | Saved input values go by the name of the variable. Inputs can be moved, added and removed freely. |

## Inputs

The default decides the kind:

```cpp
#include <bt/script.h>

INDICATOR("Kinds of input", .overlay = true)
{
  int    length  = input(14, "Whole number", {.min = 1, .max = 200});
  double mult    = input(2.0, "Number", {.step = 0.1});
  bool   show    = input(true, "Switch");
  string mode    = input("Fast", "Choice", {.options = {"Fast", "Slow"}});
  Source src     = input(close, "Price");
  Color  tint    = input.color(color.orange, "Color");
  string higher  = input.timeframe("60", "Longer timeframe");
  string hours   = input.session("0930-1600", "Hours", {.tooltip = "New York time", .group = "Time"});

  void bar() {
    double quick = ta.ema(src, length), slow = ta.sma(src, length);
    double above = security(higher, [&] { return ta.sma(close, 20); });
    bool   inside = !na(time(timeframe.period, hours, "America/New_York"));
    plot(show && inside ? (mode == "Fast" ? quick : slow) + mult : na, "Line", {.color = tint});
    plot(above, "Longer timeframe");
  }
};
```

`.group` makes a heading in the settings, `.row` puts inputs on one line, `.tooltip` adds an explanation.

A value set in the settings is saved under the name of the variable (`length`), not its place. After renaming a variable its input
starts from the default again, and the settings show the value it had under the old name. The same happens after changing the kind,
title or default of an input.

Call `ta.*` functions on every bar, as above, not inside a condition: they remember earlier bars and miss the ones they are not called on.

## A strategy

```cpp
#include <bt/script.h>

STRATEGY("Average cross", .overlay = true)
{
  int fastLen = input(9, "Fast", {.min = 1});
  int slowLen = input(21, "Slow", {.min = 2});
  int stopT   = input(60, "Stop loss (ticks)", {.min = 1});
  int targetT = input(120, "Take profit (ticks)", {.min = 1});

  void bar() {
    double fast = ta.ema(close, fastLen), slow = ta.ema(close, slowLen);
    bool   up = ta.crossover(fast, slow), down = ta.crossunder(fast, slow);
    double t = hour(time, "America/New_York") * 60 + minute(time, "America/New_York");
    bool   inHours = t >= 570 && t < 930;             // 09:30 to 15:30 in New York

    if (inHours && up)   strategy.entry("Long", Long, {.qty = 1});
    if (inHours && down) strategy.entry("Short", Short, {.qty = 1});
    strategy.exit("Long exit", "Long", {.profit = targetT, .loss = stopT});
    strategy.exit("Short exit", "Short", {.profit = targetT, .loss = stopT});
    if (t >= 955) strategy.close_all({.comment = "End of day"});

    plot(fast, "Fast", {.color = color.blue});
    plot(slow, "Slow", {.color = color.orange});
  }
};
```

### Orders

| Call | Does |
|---|---|
| `strategy.entry("id", Long, {.qty, .limit, .stop, .comment})` | opens a position; turns an opposite one around. Without `.limit` and `.stop` it is a market order |
| `strategy.order(...)` | the same without turning around: it adds or takes away |
| `strategy.exit("id", "from entry", {...})` | target, stop and trailing stop for an entry. `.profit`, `.loss` and `.trail_points` are in ticks; `.limit`, `.stop` and `.trail_price` are prices |
| `strategy.close("id")`, `strategy.close_all()` | closes at the market |
| `strategy.cancel("id")`, `strategy.cancel_all()` | takes waiting orders back |

- An order placed on a bar works from the next bar on. `.process_orders_on_close = true` fills market orders at the close of the same bar.
- `strategy.position_size` is above 0 when long and below 0 when short. `strategy.equity`, `strategy.netprofit`, `strategy.opentrades` and
  `strategy.closedtrades` tell how the account stands.
- **`.hedging = true`** in the first line keeps orders with different names as separate positions, so one part of a strategy can be long
  while another is short. Then give `strategy.exit` the name of its position.
- What the first line leaves out (capital, commission, slippage, limit rule) comes from the session.
- Inside a bar the price is assumed to go from the open to the nearer end, then to the other end, then to the close. The
  [one-second fill check](strategy-tools.md#one-second-fill-check) shows how much that guess matters.

### Useful options of the first line

`.pyramiding` (entries in one direction), `.default_qty_type` with `strategy.fixed`, `strategy.cash` or `strategy.percent_of_equity`,
`.default_qty_value`, `.initial_capital`, `.commission_type`, `.commission_value`, `.slippage` (ticks),
`.backtest_fill_limits_assumption` (ticks a limit order must trade through).

## Order flow in a script

On NQ and MNQ, from the 1-minute timeframe up, a script can read what is behind the bars. The values work like `close`: one number per
bar, with history, and `na` where there is no data.

```cpp
#include <bt/script.h>

INDICATOR("Delta", .overlay = false)
{
  int length = input(20, "Average", {.min = 1});

  void bar() {
    plot(flow.delta, "Delta", {.color = flow.delta > 0 ? color.teal : color.red, .style = plot.style_columns});
    plot(ta.sma(math.abs(flow.delta), length), "Usual size", {.color = color.gray});
    double wall = flow.daily("call_wall");
    plotshape(!na(wall) && close > wall, "Above the call wall", {.style = shape.circle, .location = location.top, .size = size.tiny});
  }
};
```

- `flow.<name>` are the series; `flow.daily("<name>")` is a value of the trading day. Both lists are in the
  [reference](script-reference.md#order-flow).
- Which dates the data covers stands on the sessions page and under *Order-flow data for scripts* in the strategy tester. The order-book series,
  marked L2, can end earlier than the others and exist only on checked days: ask
  `flow.l2` first.
- Where the size of each trade is not known, buying and selling volume are estimates and the series that need it are `na`. Bars you import have no order flow: `flow.*` is `na` on them.
- A daily value that becomes known during the day is `na` before that time.

## News calendar

Scripts can ask for the schedule of the big US releases, for example to stay out of the market around them:

```cpp
#include <bt/script.h>

INDICATOR("Near news", .overlay = true)
{
  int minutes = input(30, "Minutes before and after", {.min = 0});

  void bar() {
    bgcolor(news.in_window(minutes, minutes, "high") ? color.fade(color.red, 85) : Color());
  }
};
```

In a strategy, put it before the entry: `if (signal && !news.in_window(15, 30, "high")) strategy.entry(...)`. To be flat before a release,
close when `news.minutes_to_next("high") <= 5`. The shipped *Opening range breakout* has such an option.

| Call | Answer |
|---|---|
| `news.today("CPI")` | is there a release on this bar's day |
| `news.minutes_to_next("high")` | minutes from the start of the bar to the next release, `na` when none is known |
| `news.minutes_since_last("high")` | minutes since the last one |
| `news.in_window(15, 30, "FOMC", "NFP")` | does the bar touch the time from 15 minutes before to 30 minutes after a release |
| `news.next_time()`, `news.last_time()` | the time in milliseconds, like `time` |
| `news.is_holiday` | is the US stock market closed that day |

Kinds: `FOMC`, `CPI`, `NFP` (jobs report), `PPI`, `RETAIL`, `GDP`, `PCE`, `HOL` (holidays), `high` (FOMC, CPI and NFP), `all`. Without a
kind, all seven releases count. A day is a New York date; on daily bars it is the trading day.

Only the schedule is known, never a result. Coming releases are known in advance, also during a replay, as on a real calendar; one that
was moved is known by its final time only. The calendar runs from 2011-03-04 (retail sales from December 2020) to 2026-12-23 and has to be extended by hand
(`assets/news/calendar.json`). Outside those days the answer is `false` or `na`, and the log and the strategy's report say so.

## Prop accounts: keep the books yourself

The [Prop evals](strategy-tools.md#prop-evals) page makes accounts out of the trades with a plan. A strategy whose rules look at its account,
or at what the week has brought so far, knows its accounts better than a plan can. It keeps the books itself and says what happens; the page
then shows these accounts, counts them by week and checks them against the trades.

| Call | Says |
|---|---|
| `accounts.bought(90)` | an evaluation was bought, for $90. Without a price the one of the plan on the page counts |
| `accounts.passed()` | it was passed. What follows is the funded account, which begins with nothing on it |
| `accounts.paid(150)` | a payout, in dollars before the split |
| `accounts.lost()` | the account is over: the evaluation failed, or the funded account was lost or given up |
| `accounts.live()` | the account is over: the firm moved it to live |

```cpp
#include <bt/script.h>

STRATEGY("Own books", .overlay = true, .commission_type = strategy.commission.cash_per_contract, .commission_value = 0.75)
{
  double target = input(500.0, "Evaluation: profit target, $");
  double limit  = input(250.0, "Maximum loss, $");
  double least  = input(100.0, "Payout: amount, $");
  int    qty    = input(3, "Contracts", {.min = 1});

  int    stage = 0, payouts = 0;      // stage: 0 no account, 1 an evaluation, 2 a funded account
  double base  = 0;                   // closed profit when the stage began, and what was paid out since

  void bar() {
    bool   hours = !na(time(timeframe.period, "0930-1500:23456", "America/New_York"));
    bool   late  = na(time(timeframe.period, "0930-1550:23456", "America/New_York"));
    double held = strategy.position_size, mean = ta.sma(close, 50), balance = strategy.netprofit - base;
    // open losses count for the firm: what the trade stood at in the worst moment of this bar, with its costs
    double worst = held == 0 ? 0.0 : ((held > 0 ? low : high) - strategy.position_avg_price) * held * syminfo.pointvalue - 2.5 * math.abs(held);

    if (stage && balance + worst <= -limit) {
      accounts.lost(); stage = 0;
      strategy.close_all({.comment = "Account lost", .immediately = true});      // at the close of this bar: the trade still belongs to this account
    } else if (held == 0) {
      if (stage == 1 && balance >= target) { accounts.passed(); stage = 2; payouts = 0; base = strategy.netprofit; }
      else if (stage == 2 && balance >= least) { accounts.paid(balance); base += balance; if (++payouts == 5) { accounts.live(); stage = 0; } }
      else if (!stage && hours) { accounts.bought(90); stage = 1; base = strategy.netprofit; }
      if (stage && hours) strategy.entry("Trade", close > mean ? Long : Short, {.qty = qty});
    } else if (late) strategy.close_all({.comment = "End of day"});
    strategy.exit("Out", "Trade", {.profit = 160, .loss = 80});
  }
};
```

- **The order:** bought, passed, any number of payouts, then lost or live. One account at a time. A call that makes no sense, such as a payout
  before the account was passed, is left out: the log has a warning at its bar, and the strategy tester and the Prop evals page tell of it. Nothing stops. Bought while
  an account is open: that one counts as lost.
- **When it counts:** at the end of the bar it is called on, with every trade that is closed by then, on the trading day of that bar (18:00 to
  18:00 New York). A bar ends with its session at the latest: that of 15:30 in regular hours at 16:15, also when it is a bar of three hours. An order placed on the same bar opens its trade after that. Several accounts can come and go on one day.
- **Open trades:** say `lost` or `passed` when the last trade of the account is closed, or close it on the same bar with `.immediately = true`
  as above. A trade that is still open belongs to no account, and the page says so.
- The calls change no trade. They work in every kind of test, also on the graphics card, which leaves them out.
- **Random starts** run the script fresh from another day, after some days it only reads. An account it buys while it only reads is bought when
  the start begins. An input whose title begins with *The first evaluation starts on* (`input.time`) is set to that day.
  A script that works the balance of its account out from the prices, without trades, needs that input and must not buy before that day: else its
  first account is well under way when the start begins. A start in which an account was passed before it began is left out, with the reason.
- **At most 100,000 calls.** With more a condition is missing somewhere: the books are not kept, and a warning says so.

## Drawing

`plot`, `plotshape`, `plotchar`, `plotarrow`, `plotcandle`, `plotbar`, `hline`, `fill`, `bgcolor` and `barcolor` draw one thing per bar.
`line`, `label`, `box`, `polyline`, `linefill` and `table` are objects you create and change later:

```cpp
#include <bt/script.h>

INDICATOR("Yesterday's high", .overlay = true)
{
  Line   level;
  double top = na, before = na;

  void bar() {
    if (timeframe.change("D")) {
      before = top;
      top = high;
      if (!na(before)) level = line(bar_index, before, bar_index + 1, before, {.color = color.yellow, .width = 2});
    }
    top = na(top) ? high : math.max(top, high);
    if (!level.isNa()) level.set_x2(bar_index);
  }
};
```

## Functions of your own

Write them as members. One that uses `ta.*`, `plot` or `security` and is called from several places needs its own memory for each caller:

```cpp
#include <bt/script.h>

INDICATOR("Two smooth lines", .overlay = true)
{
  double smooth(double x, int length, Site site = {}) {
    CallScope scope(site);
    return ta.ema(ta.ema(x, length), length);
  }

  void bar() {
    plot(smooth(close, 10), "Fast");
    plot(smooth(close, 50), "Slow");
  }
};
```

`Array<T>`, `Map<K, V>` and `Matrix<T>` hold lists of values. `log.info("{0}", x)` writes a message.

## Finding mistakes: the debugger

Press **Debugger** at the bottom of the C++ Editor. The panel shows the bar under the mouse, or the newest one.

- **Values:** every plot, and whatever you pass to `watch("name", value)`: a number, true or false, or text. For a strategy also its
  position and equity after that bar.
- **Log:** what the script wrote with `log.info("Stop at {0}", stop)`, `log.warning` and `log.error`. A click on a line shows its bar on
  the chart. The newest 1,000 lines are kept and the last 500 are shown.
- **Errors:** a script that stops shows the line and the time of the bar. Click the line to go there in the code, or the time to see the
  bar. The values up to that bar stay readable.
- The arrows go bar by bar. At the end of a replay the right one goes on with the replay.

`watch()` costs nothing in the optimiser. `log.*` and `watch()` inside `security()` are not shown.

## Limits

- A script that runs away is stopped with an error on its line: a loop that turns more than 3 million times on one bar, a function that
  calls itself too deep or without end, a bar that needs more than 15 seconds of computing (3 seconds for a script that ran away before),
  or a whole run on the chart over 20 seconds. Only the script's own work counts, not a busy computer.
- A slow script does not hold up the window: the old drawing stays until the new one is ready.
- A script only sees the app's own data.
- A script is a program: it is compiled and runs inside the app with your rights. Read a script from someone else before you use it.
