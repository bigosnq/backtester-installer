# Using the app

[Back to the README](../README.md)

## Sign-in and sessions

The app starts with a sign-in and then shows your sessions. The username is `admin` and the password is `admin`, on every computer: they
are built into the app. The sign-in lasts 30 days. *Continue with Google* does not work yet.

A **session** is a paper account of its own, with its trades, journal, screenshots and chart settings. There are three kinds:

| Kind | Who trades | Data |
|---|---|---|
| Trading | you, by hand | NQ and ES futures |
| Strategy | a C++ strategy on the chart | the same |
| Order-flow strategy | a C++ strategy that can also read `flow.*` | NQ, only the dates of the order-flow data |

Trading by hand is off in the two strategy kinds. A trading session can carry **prop-firm rules**: profit target, maximum loss
(at the end of the day, during the day, or fixed), daily loss and most contracts. The sessions page shows how close the account is to
each limit. Reaching the daily limit closes the position and locks trading until the next trading day.

## Chart

- Timeframes: 1, 5, 10, 15, 30 seconds; 1, 2, 3, 5, 10, 15, 30, 45 minutes; 1, 2, 3, 4 hours; day, week, month.
- Types: candles, hollow candles, bars, line, line with markers, step line, area, columns, high-low, Heikin Ashi.
- **Regular (RTH) or all (ETH) hours**, tabs, and split layouts whose charts can share symbol, interval, time range and crosshair.
- **News markers** for US releases (FOMC, CPI, jobs report, PPI, retail sales, GDP, PCE) and bank holidays. They show the times, never the numbers.
- **Go to any date**, however far back.
- Snapshots, a watchlist, and price alerts.

### Drawing tools (left bar)

| Group | Tools |
|---|---|
| Lines | trend line, ray, info line, extended line, trend angle, horizontal and vertical lines, cross line; channels; pitchforks |
| Fibonacci and Gann | retracement, extension, channel, time zones, fans, circles, spiral, arcs, wedge; Gann boxes, squares and fan |
| Patterns | XABCD, Cypher, head and shoulders, ABCD, triangle, three drives; Elliott waves; cycles |
| Forecast and measure | long and short position, forecast, bars pattern, ghost feed, projection; anchored VWAP, volume profiles; price and date ranges |
| Shapes | brush, highlighter, arrows, rectangle, path, circle, ellipse, polyline, triangle, arcs and curves |
| Text | text, notes, pin, callout, comment, price label, signpost, flag |

Right-click a *long* or *short* position drawing to turn it into an order with stop and target.

## Replay

Pick a starting bar, a date or a random bar. Then step, or play at a chosen speed. Nothing after the replay point is shown, not by the
chart, not by an indicator and not by the connector. Orders from the order panel can pause the replay when they fill, and so can alerts.
Moving the replay point closes an open position.

### Replay a closed trade

Any closed trade can be watched again bar by bar. In the list of trades press *Replay* on its row, or pick a row with the arrow keys and
press Enter. In the journal, open the trade and press *Replay this trade*.

The chart goes to a little before the entry and shows the entry, stop, target and exit. Step or play as in any replay; it pauses once at
the exit. A strategy's marks appear as the bars come. The strip above the replay bar has *Previous*, *Next*, *Again*, *To the exit* and
*Leave*.

*Leave* or Esc puts the chart back where it was, also in the middle of a replay of your own. Your account, open position, saved trades and
the session's test are not touched. Orders are refused while a trade is replayed.

## Paper trading

Market, limit and stop orders, each with an optional take profit and stop loss.

Costs are in *Settings > Trading*. *Realistic* means commission, slippage that grows when the market runs, and strict limit fills.
Commission presets are $2.10 (E-mini) and $0.60 (micro) for each contract and side; enter your broker's own number if you know it.
Strategy tests and the optimiser use the same costs, unless the script sets its own.

## Journal and statistics

- **List of trades**: every closed trade. *Export CSV* writes the list to a file.
- **Journal**: each working order, open position and closed trade has room for a setup name, a description, notes and chart
  screenshots. The session has notes of its own. *Show more* opens older entries.
- **Performance**: net profit, win rate, profit factor, expectancy, results in R, drawdown, streaks, and tables that split the trades up.

## Appearance

*Menu > Appearance*: dark and light themes, an accent colour with an optional moving accent line, square to round corners,
colours for profit and loss, and a chart that takes its colours from the theme or keeps its own.

## Keyboard

| Keys | Do |
|---|---|
| Shift + Right | replay: step forward |
| Shift + Down | replay: play or pause |
| Alt + Shift + B | replay: jump to a random bar |
| Alt + T / H / J / V / C / F | trend line / horizontal line / horizontal ray / vertical line / cross line / Fib |
| Alt + Shift + R | rectangle |
| Alt + A | price alert at the pointer |
| Shift + click | measure |
| Ctrl + Z / Ctrl + Y | undo / redo |
| Ctrl + C / Ctrl + V | copy / paste a drawing |
| Ctrl + drag | clone a drawing |
| Del | remove the selected drawing |
| Alt + R | reset the chart view |
| Arrow keys | scroll and zoom |
| Mouse wheel / Ctrl + wheel | zoom at the right edge / at the pointer |
| Double-click the price scale | automatic scale |
| Esc | cancel the tool or selection |
| Ctrl + Enter (in the editor) | put the script on the chart |
