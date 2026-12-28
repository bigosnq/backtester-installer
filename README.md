# Backtester

A Windows desktop app for practising trading on real historical futures data and for writing and testing strategies. It has a chart with bar replay, paper trading, a journal
and statistics, indicators and strategies you write yourself in C++, and a connector that lets Claude use the whole app. Everything runs on your own computer. No broker is
connected and no real money is involved.

**[Download the installer](../../releases/latest)** (`BacktesterSetup.exe`, 1.5 GB, with the market data in it)

![Bar replay and paper trading](docs/images/replay.png)

| On this page | More in |
|---|---|
| [1. Install](#1-install) | [Installing, data and files](docs/installing-and-data.md) |
| [2. First steps](#2-first-steps) | [Using the app](docs/app.md) |
| [3. Backtest by hand](#3-backtest-by-hand) | [Using the app](docs/app.md#replay) |
| [4. Write an indicator](#4-write-an-indicator) | [Writing scripts](docs/scripts.md), [every function](docs/script-reference.md) |
| [5. Write and test a strategy](#5-write-and-test-a-strategy) | [Testing a strategy](docs/strategy-tools.md) |
| [6. Connect Claude (MCP)](#6-connect-claude-mcp) | [The connector](docs/connector.md), [all 43 tools](docs/connector-tools.md) |
| [7. Your data and files](#7-your-data-and-files) | [Installing, data and files](docs/installing-and-data.md) |
| [8. When something does not work](#8-when-something-does-not-work) | |

---

## 1. Install

You need 64-bit Windows 10 or 11 and about 2 GB of free space, and more while the first start prepares the data.

1. Download `BacktesterSetup.exe` from the [latest release](../../releases/latest). You have to be signed in to GitHub, because this repository is private.
2. Run it. Windows warns about an unknown publisher, because the file is not signed: click **More info**, then **Run anyway**. It needs no administrator.
3. Leave **Install Microsoft C++ Build Tools** ticked if you want to write scripts or run strategies. It is free, about 3 GB to download, and takes 10 to 30 minutes. The chart, the
   replay and paper trading work without it. You can add it later: run the installer again.
4. Start **Backtester** from the Start menu and sign in with user `admin`, password `admin`.

The first start takes longer than later ones, because the app prepares the data.

## 2. First steps

After the sign-in you see your **sessions**. A session is a paper account of its own, with its own trades, journal and statistics. Two are ready:

| Session | What it is for |
|---|---|
| **Backtesting example** | trading by hand: a $50,000 account with a replay that starts at 09:30 New York |
| **Strategy example** | a strategy that is tested when you open it, with a script that explains every step. It is there to learn from and loses money |

Make your own with **New session** (you trade) or **New strategy session** (a script trades). A trading session can have prop-firm rules: profit target, maximum loss, daily loss and most contracts.

![The sessions page](docs/images/sessions.png)

**Finding your way around a session**

| Where | What |
|---|---|
| top left | the market (`NQ1!`, `MNQ1!`, `ES1!`, `MES1!`) and the timeframes, from 1 second to 1 month |
| top middle | chart type, **Indicators**, **Replay**, undo and redo |
| top right | layout, settings, full screen, snapshot, **Trade** |
| `...` in the title bar | appearance, the Claude bridge, back to the sessions |
| left bar | drawing tools |
| right bar | watchlist, alerts, objects and more |
| bottom | positions, orders, history, performance, journal and rules; in a strategy session these are tabs across the top |

## 3. Backtest by hand

1. Open **Backtesting example**, or press **Replay** in any trading session and choose *Select bar*, *Select date* or *Random bar*.
2. Press play, or step bar by bar with **Shift + Right**. Nothing after the replay point is shown anywhere.
3. Buy or sell with the buttons, or right-click a price on the chart for a limit or stop order. Add a stop loss and a take profit to it.
4. Move the stop or target by dragging its line. Close with **Close position**.
5. Read the result under **Performance** and write down why you took the trade in the **Journal**. *Replay* on a row of the trade list plays that trade again.

The costs are realistic from the start: commission, slippage that grows in fast markets, and limit orders that fill only when price trades through them. Change them in *Settings > Trading*.

| Keys | Do |
|---|---|
| Shift + Right / Shift + Down | step forward / play or pause |
| Alt + Shift + B | replay from a random bar |
| Alt + H / Alt + T / Alt + F | horizontal line / trend line / Fib |
| Alt + A | price alert at the pointer |
| Shift + click | measure |
| Ctrl + Z / Ctrl + Y | undo / redo |

All keys and drawing tools: [Using the app](docs/app.md).

## 4. Write an indicator

Scripts are C++, with names that follow Pine (`ta.ema`, `plot`, `strategy.entry`). Pine code itself does not run.

1. Open the small arrow beside **Indicators** and choose **C++ editor**.
2. Click the name of the script at the top of the editor, choose **New indicator**, and replace the text with this:

```cpp
#include <bt/script.h>

INDICATOR("Trend colour", .overlay = true)
{
  // Inputs: they appear in the settings of the indicator
  int   fastLen = input(20, "Fast average", {.min = 1});
  int   slowLen = input(50, "Slow average", {.min = 1});
  bool  paint   = input(true, "Colour the background");

  // Runs once for every bar, from the oldest to the newest
  void bar() {
    double fast = ta.ema(close, fastLen);
    double slow = ta.ema(close, slowLen);
    bool   up   = fast > slow;

    plot(fast, "Fast", {.color = color.teal, .linewidth = 2});
    plot(slow, "Slow", {.color = color.orange});
    if (paint) bgcolor(color.fade(up ? color.green : color.red, 92));
    plotshape(ta.crossover(fast, slow), "Turned up", {.style = shape.triangleup, .location = location.belowbar, .color = color.green});
  }
};
```

3. Press **Ctrl + Enter**, or the button **Add to chart**. The app compiles it and puts it on the chart. A mistake is shown with its line.
4. Saved scripts are under **Indicators > My scripts**. Change the inputs with the gear beside its name on the chart.

**Every script has the same three parts:** the first line with its name, the inputs and everything it has to remember, and `void bar()`.

| You want | Write |
|---|---|
| the bar before | `close[1]`, `high[2]` |
| a moving average, RSI, ATR | `ta.sma(close, 20)`, `ta.ema(close, 20)`, `ta.rsi(close, 14)`, `ta.atr(14)` |
| a line on the chart / in a pane below | `.overlay = true` / `.overlay = false` |
| a value from a longer timeframe | `security("60", [&] { return ta.sma(close, 20); })` |
| the time in New York | `hour(time, "America/New_York")` |
| order flow (NQ, from 1 minute) | `flow.delta`, `flow.daily("call_wall")` |
| stay away from news | `news.in_window(15, 30, "high")` |
| see what a value was | `watch("name", value)`, then **Debugger** at the bottom of the editor |

**Easy to get wrong:** `5 / 2` is 2 in C++, so write `5 / 2.0`. Test for a missing value with `na(x)`. Call `ta.*` on every bar, not inside an `if`. Options such as `{.min = 1, .max = 5}` have to be in the order of the [reference](docs/script-reference.md).

## 5. Write and test a strategy

1. Make a **New strategy session**, or open **Strategy example** and press **Edit script**.
2. Click the name of the script at the top of the editor, choose **New strategy**, and replace the text with this:

```cpp
#include <bt/script.h>

STRATEGY("My first strategy", .overlay = true)
{
  int fastLen = input(9, "Fast average", {.min = 1});
  int slowLen = input(21, "Slow average", {.min = 2});
  int stopT   = input(80, "Stop loss, ticks", {.min = 1});
  int targetT = input(160, "Take profit, ticks", {.min = 1});

  void bar() {
    double fast = ta.ema(close, fastLen), slow = ta.ema(close, slowLen);
    bool   up = ta.crossover(fast, slow), down = ta.crossunder(fast, slow);
    double t = hour(time, "America/New_York") * 60 + minute(time, "America/New_York");      // minutes since midnight in New York
    bool   open = t >= 9 * 60 + 30 && t < 15 * 60;

    if (open && up)   strategy.entry("Long", Long, {.qty = 1});
    if (open && down) strategy.entry("Short", Short, {.qty = 1});
    strategy.exit("Long exit", "Long", {.profit = targetT, .loss = stopT});
    strategy.exit("Short exit", "Short", {.profit = targetT, .loss = stopT});
    if (t >= 15 * 60 + 45) strategy.close_all({.comment = "End of day"});

    plot(fast, "Fast", {.color = color.blue});
    plot(slow, "Slow", {.color = color.orange});
  }
};
```

3. Press **Ctrl + Enter**. The **Strategy tester** shows the result on the bars that are loaded.

![The strategy tester with the C++ editor](docs/images/editor.png)

**Then test it properly, in this order:**

| Step | Button or tab | Why |
|---|---|---|
| 1 | **Test a date range...** | runs it over years, not only over the loaded bars. *Load into the session* keeps the result |
| 2 | **Performance** | profit factor, drawdown, months, hours and weekdays |
| 3 | **Optimise...** | tries many settings, on the graphics card where it can. Keep a part of the time held back |
| 4 | **Walk-forward...** | fits the settings on one stretch and tests them on the next one, again and again: the most honest test |
| 5 | **Robustness** | worse fills, missed trades, slightly different settings, Monte Carlo |
| 6 | **Random starts** | the same strategy begun on up to 1,000 different days: worst, average and best |
| 7 | **Prop payouts**, **Prop evals** | what the trades would have brought in prop-firm accounts |

**Do not fool yourself.** The more settings you try, the better the best one looks by luck alone. Fit on some years and look at the others only once. A good test is no promise.

More: [every order call](docs/scripts.md#orders), [testing](docs/strategy-tools.md), and the examples in [scripts/](scripts).

## 6. Connect Claude (MCP)

The app comes with a connector, `backtester_mcp.exe`. With it Claude can read the chart, replay, draw, place paper orders, write scripts and run tests, in the app you have open.

**Claude Code.** Run this once in PowerShell (change the path if you installed into another folder):

```powershell
claude mcp add --scope user backtester -- "$env:LOCALAPPDATA\Programs\Backtester Native\backtester_mcp.exe"
```

**Claude Desktop.** *Settings > Developer > Edit Config*, put this into `claude_desktop_config.json` with your own user name, and start Claude Desktop again:

```json
{
  "mcpServers": {
    "backtester": { "command": "C:/Users/YOUR-NAME/AppData/Local/Programs/Backtester Native/backtester_mcp.exe" }
  }
}
```

**Then:**

1. Start Backtester and sign in. *Claude bridge* in the `...` menu has to be ticked; it is from the start.
2. Ask Claude something, for example:

| Ask | What happens |
|---|---|
| *What is on my chart?* | it reads the market, the bars and the indicators |
| *Write an indicator that marks the high and low of the first 15 minutes and put it on the chart.* | it writes the C++, compiles it, corrects mistakes and adds it |
| *Make a strategy that buys pullbacks in an uptrend with a stop of 2 ATR, and test it from 2022 to 2024.* | a new script and a date-range test |
| *Optimise the stop and target, but hold back the last 30 percent.* | the optimiser, with a check on dates it did not use |
| *Run it from 1,000 random start days and show me the worst one.* | the Random starts page |
| *Replay 12 March 2025 from 09:30 and stop at 10:00.* | the replay; Claude cannot look ahead either |
| *Why did my script not trade on 12 March 2025 at 09:35?* | the debugger, with the values at that bar |

To try the connector without Claude:

```powershell
& "$env:LOCALAPPDATA\Programs\Backtester Native\backtester_mcp.exe" call status "{}"
```

It works only on your own computer, and every order is simulated. What Claude reads through it goes to Anthropic, as with any tool you give it. More examples: [The connector](docs/connector.md).

## 7. Your data and files

| Data | From | To |
|---|---|---|
| NQ and MNQ, 1-second bars | 9 March 2011 | 6 December 2026 |
| ES and MES, 1-second bars | 18 September 2024 | 18 September 2026 |
| NQ order flow, by the minute | 10 March 2011 | 18 September 2026; the order book from December 2020 to the end of 2025, on checked days |

- **Add your own bars:** *Import data...* on the sessions page takes a CSV file. **Careful:** it replaces the real data of that market, unless you add to bars you imported before. The old data is moved to
  `data\replaced`. The steps are in [Installing, data and files](docs/installing-and-data.md#import-your-own-bars).
- **Your work** is in `userdata\` in the app's folder, `%LOCALAPPDATA%\Programs\Backtester Native`. Copy that folder now and then: this installer does not contain it.
- **Installing again** keeps your sessions and scripts.

## 8. When something does not work

| What you see | Do |
|---|---|
| Windows blocks the setup file | **More info**, then **Run anyway** |
| *scripts cannot be compiled*, or strategies do not run | the C++ Build Tools are missing: run the installer again with their box ticked |
| the first start or a new script is slow | normal: the data is prepared once, and every script is compiled once |
| Claude says *Backtester is not running* | start the app and sign in. The connector has to be the one in the app's own folder |
| Claude says a session has to be opened first | open a session, or ask it to open one |
| a script draws nothing | look at the **Debugger** in the editor, and check `.overlay` |
| no order flow in a script | it exists for NQ and MNQ only, from the 1-minute timeframe up |

---

**Keep this repository private.** The market data is licensed (Databento, CME) and may not be passed on. Nothing here is financial advice, and a tested result is not a forecast.
