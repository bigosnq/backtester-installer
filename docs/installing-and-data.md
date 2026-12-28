# Installing, data and files

[Back to the README](../README.md)

## Installing

Run `BacktesterSetup.exe`. It needs 64-bit Windows 10 or 11 and no administrator.

- **Folder:** `%LOCALAPPDATA%\Programs\Backtester Native`, unless you choose another one. It takes about 1.6 GB, nearly all of it market data, and more for the `cache` folder the app makes from it.
- **Microsoft C++ Build Tools:** needed for indicators and strategies that are scripts, the shipped ones too. When they are missing, setup offers to install them: it downloads Microsoft's own
  installer (about 3 GB in all, 10 to 30 minutes, about 7 GB on drive C:), Windows asks for permission, and installing them means accepting Microsoft's licence terms.
- **Installing again** over an older copy replaces the app and keeps your sessions and scripts.
- **Removing:** Windows Settings, Apps, Backtester 1.3.0, or `Uninstall.exe` in the app folder. Your sessions and journals stay unless you tick the box that deletes them too.
- Without a window: `BacktesterSetup.exe /S [/D=folder] [/NOBUILDTOOLS]`. Setup writes what it did to `%TEMP%\Backtester-setup.log`.

The optimiser on the graphics card needs a driver with OpenCL; without one the processor does the work.

## The market data

| | From | To |
|---|---|---|
| NQ (also shown as MNQ), 1-second bars | 2011-03-09 | 2026-12-06 |
| ES (also shown as MES), 1-second bars | 2024-09-18 | 2026-09-18 |
| NQ order flow by the minute | 2011-03-10 | 2026-09-18 |
| NQ order book (L2), only on checked days | 2020-12-01 | 2025-12-31 |

Strategy tests begin on 1 December 2020 unless you choose earlier dates; *All history* is in the list of periods. The data is licensed (Databento, CME): it is for you alone.

## Import your own bars

You need a CSV file with **1-second or 1-minute** bars for NQ (or MNQ) or ES (or MES). The app makes all longer bars itself.

> **Read this first.** An import takes the place of the market data that came with the installer: the whole of that market is moved to `data\replaced`, and for NQ the order flow no longer belongs
> to the bars. To get it back, install again into a new folder, or move the old folder back while the app is closed.

**In the app:** *Import data...* on the sessions page. Choose the file, the market and, if the times do not say it, their time zone. When it is done the app starts again.

**In a console,** in the folder of the app:

```
.\import_data.exe C:\data\nq.csv --market nq
.\import_data.exe C:\data\nq.csv --market nq --zone America/Chicago
.\import_data.exe C:\data\more.csv --market nq --add
.\import_data.exe --status
```

`--add` joins new bars to bars you imported before.

### What the file may look like

| | |
|---|---|
| **Columns** | a first line with names, in any order: `time`, `timestamp`, `datetime`, `date` and `time`, or Databento's `ts_event`; `open`, `high`, `low`, `close` (or `last`); `volume`. Without names: time, open, high, low, close, volume |
| **Separator** | comma, semicolon, tab or bar |
| **Times** | `2025-01-31T14:30:00Z`, `2025-01-31 09:30:00-05:00`, `2025-01-31 09:30:00`, `01/31/2025 9:30 AM`, `20250131 093000`, or seconds, milliseconds, microseconds or nanoseconds since 1970 |
| **Time zone** | times without a zone need `--zone`, such as `America/New_York`, `America/Chicago` or `UTC` |
| **Start or end** | the time is the start of the bar. If your program writes the end, use `--time-is-end` |
| **Prices** | decimal numbers, or Databento's whole billionths |
| **Several contracts** | with a `symbol` column: `--symbol NQH6` takes one, `--symbol front` takes the one with the most volume on each day (UTC). The app always uses *front*. Prices jump where the contract changes; nothing is adjusted |

A line that cannot be used stops the import and is named, and nothing is changed. `--skip-bad` leaves such lines out.

### One-minute bars, and what they mean for fills

The replay works with seconds, so each minute is stored as up to four pieces that touch each other: the open, then to the nearer end of the
bar, to the other end, and to the close. They hold no price that is not the open, high, low or close of the bar.

- **Which end came first is a guess.** When a stop and a target lie in the same minute, the guess decides which one fills. It is the same
  guess the strategy tester makes on minute bars.
- The *one-second fill check* can find nothing on such data: it has no real seconds to look at.
- Timeframes below one minute show these pieces, not a market.
- Tests on 1 minute and longer use the bars exactly as they are in the file.

## Your files

Everything of yours is in `userdata\` in the app folder:

| | |
|---|---|
| `sessions.json`, `account_<id>.json` | the sessions and their accounts, trades and journals |
| `tests_<id>.json` | the tests a session keeps for comparing |
| `indicators*.json`, `scripts.json`, `drawings.json`, `shots\` | what is on the charts, your scripts, drawings and screenshots |
| `settings.json`, `local.json`, `window.json` | settings, look and window position |
| `auth.json`, `bridge\`, `native\` | sign-in, connector key, compiled scripts: do not pass them on |

To take them to another computer, copy the folder except for the last row. `data\` holds the market data. `cache\` is made from it and can be
deleted.

## Environment variables

| | |
|---|---|
| `BACKTESTER_DATA` | another folder for `userdata\`, `cache\` and `data\` |
| `BACKTESTER_CATALOG` | another folder for the market data; `orderflow\` is expected beside it |
| `BACKTESTER_PORT` | first port of the connector (default 8790) |
| `BACKTESTER_THREADS` | how many threads the app may use for tests |
