# Connecting Claude (MCP)

[Back to the README](../README.md) | [All tools](connector-tools.md)

The app has a connector for the Model Context Protocol. With it, Claude or another MCP client can read the chart, draw, replay, place
paper orders, write and test scripts, run the optimiser, and use every other part of the app.

## Set it up

1. The connector is `backtester_mcp.exe`. It lies next to `Backtester.exe`, normally in
   `%LOCALAPPDATA%\Programs\Backtester Native`.
2. Start the app and sign in. *Claude bridge* in the app's menu must be ticked; it is by default.
3. Register the connector, with the full path on your computer.

**Claude Code**

```powershell
claude mcp add --scope user backtester -- "$env:LOCALAPPDATA\Programs\Backtester Native\backtester_mcp.exe"
```

or a file `.mcp.json` in the folder you work in:

```json
{
  "mcpServers": {
    "backtester": { "command": "C:/Users/YOUR-NAME/AppData/Local/Programs/Backtester Native/backtester_mcp.exe" }
  }
}
```

**Claude Desktop**: the same `mcpServers` block in `claude_desktop_config.json`. Restart it afterwards.

The name is free to choose.

To try it without an assistant:

```powershell
.\backtester_mcp.exe call status "{}"
```

## How it works

The client starts `backtester_mcp.exe` and speaks JSON-RPC with it over standard input and output. That program passes each call to the
running app, on `127.0.0.1` only, port 8790 or the next free one. The app writes the port and a random key to `userdata/bridge/`, and the
connector finds them there. Nothing listens on the network.

What a client reads through the connector goes to the service behind it, as with any tool you give an assistant.

## What it can do

| Area | Tools |
|---|---|
| Look | `status`, `screenshot`, `window_screenshot`, `get_bars`, `data_info`, `news`, `order_flow` |
| Chart | `set_chart`, `layout`, `watchlist`, `alerts`, `settings`, `appearance` |
| Drawings | `list_drawing_tools`, `draw`, `list_drawings`, `update_drawing`, `remove_drawings` |
| Replay and paper orders | `replay`, `replay_options`, `place_order`, `modify_order`, `cancel_orders`, `set_position_brackets`, `close_position`, `account` |
| Sessions and results | `sessions`, `prop_rules`, `trades`, `performance`, `journal` |
| Scripts | `pine_reference`, `scripts`, `indicators` |
| Strategy tools | `strategy_tester`, `backtest`, `optimize` (also walk-forward), `robustness`, `compare`, `prop_payouts`, `prop_evals`, `random_starts` |
| Everything else | `ui` reads and presses what is on the page |

`pine_reference` kept its old name; it describes the C++ script language.

## Good to know

- Call `status` first. On the sessions page open a session first (`sessions`, action `open`), then wait a few seconds.
- During a replay nothing after the replay point is given out, so a client cannot look ahead.
- What cannot be undone (delete, reset, remove everything) needs `"confirm": true`.
- Times are in the chart's time zone unless they carry one.
- Name an input by its variable name or its title. Old keys such as `in3` (its place in the script) still work.
- `backtest` answers when it is done, and gives `keptAs`: the id to use with `compare`. `optimize` and the long robustness tests run on in the app: start them, then ask for `status` or `results`.
- All orders are simulated.

## Examples

What to ask, and the calls behind it.

**"Write an indicator that marks strong delta and put it on the chart."**

```json
{"tool": "pine_reference", "arguments": {"query": "flow.delta"}}
{"tool": "scripts", "arguments": {"action": "check", "source": "#include <bt/script.h> ..."}}
{"tool": "indicators", "arguments": {"action": "add", "type": "cpp", "source": "#include <bt/script.h> ..."}}
```

**"Test the strategy on 2024 and 2025, by month."**

```json
{"tool": "backtest", "arguments": {"from": "2024-01-01 00:00", "to": "2026-01-01 00:00", "timeframe": "1m", "byMonth": true}}
```

**"Find better settings, but hold back the last 30 percent."**

```json
{"tool": "optimize", "arguments": {"action": "inputs"}}
{"tool": "optimize", "arguments": {"action": "start", "ranges": {"in0": {"from": 5, "to": 20, "step": 1}}, "check": 30, "rank": "rdd"}}
{"tool": "optimize", "arguments": {"action": "status", "top": 5}}
{"tool": "optimize", "arguments": {"action": "use", "row": 1}}
```

**"Walk it forward in 6 steps and compare that with my last test."**

```json
{"tool": "optimize", "arguments": {"action": "walk_forward", "ranges": {"in0": {"from": 5, "to": 20, "step": 1}}, "steps": 6, "train": 70}}
{"tool": "optimize", "arguments": {"action": "results"}}
{"tool": "compare", "arguments": {"action": "history"}}
{"tool": "compare", "arguments": {"action": "compare", "a": "latest", "b": "previous", "commonDates": true}}
{"tool": "compare", "arguments": {"action": "show", "a": "latest", "b": "previous"}}
```

**"Would it survive worse fills?"**

```json
{"tool": "robustness", "arguments": {"action": "run", "test": "execution_stress"}}
{"tool": "robustness", "arguments": {"action": "results", "test": "execution_stress", "wait": 60}}
```

**"How would an account have done from 200 random start dates?"** and **"Show me my worst trade."**

```json
{"tool": "prop_payouts", "arguments": {"action": "run_starts", "starts": 200, "years": 1, "wait": 60}}
{"tool": "trades", "arguments": {"action": "replay", "id": 1033}}
{"tool": "trades", "arguments": {"action": "leave"}}
```

**"How fast does it pass an evaluation, and how long until the first payout?"**

```json
{"tool": "prop_evals", "arguments": {"action": "set_plan", "plan": "signature_5k", "fields": {"sizing": "room"}}}
{"tool": "prop_evals", "arguments": {"accounts": true}}
{"tool": "prop_evals", "arguments": {"action": "run_starts", "starts": 200, "days": 182, "wait": 120}}
```

`daysFromPassedToFirstPayout.longest` is the longest wait, `money.perMonth` the money a month after the prices.

**"In how many weeks was an evaluation passed and paid?"**

```json
{"tool": "prop_evals", "arguments": {"weeks": true}}
{"tool": "random_starts", "arguments": {"action": "run", "starts": 1000, "days": 365, "wait": 200}}
```

`weeks.passedAndPaid` of `weeks.inTest`, `weeks.longestWithoutPayout`, and with `"weeks": true` every week. When the script reports its accounts
itself (`accounts.bought` and so on), `accountsFrom` says so and `bookCheck` tells what in its books does not fit to the trades. With `"accounts": true` every
account has its payouts in `paidOut`, each with its day and the dollars before the split.

**"Why did my script not trade at 09:35?"**

```json
{"tool": "scripts", "arguments": {"action": "debug", "time": "2025-03-12 09:35"}}
```

**"Replay the morning of 12 March 2025 and mark the opening range."**

```json
{"tool": "replay", "arguments": {"action": "start", "time": "2025-03-12 09:45"}}
{"tool": "get_bars", "arguments": {"count": 15, "timeframe": "1m"}}
{"tool": "draw", "arguments": {"type": "rect", "points": [{"time": "2025-03-12 09:30", "price": 19650}, {"time": "2025-03-12 09:45", "price": 19580}]}}
```

The prices in the last call are made up: take the high and low from the bars. The times assume a chart in New York time.

## When something does not work

| Message | Do |
|---|---|
| *Backtester is not running* | start the app that lies in the same folder as the connector. With `BACKTESTER_DATA` set for one, set it for the other too |
| *its window is not connected yet* | wait until the window is there; look whether *Claude bridge* is ticked in the menu |
| a tool says to open a session first | `sessions` with action `open` |
