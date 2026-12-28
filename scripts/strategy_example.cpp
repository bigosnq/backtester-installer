#include <bt/script.h>

// An example to learn from: it trades pullbacks in the direction of the trend. Change it, press Ctrl + Enter in the C++ Editor and look at the result.
// It shows inputs, indicators, values that are remembered, sizes by risk, stops, targets and trading hours. It is made for MNQ on 5 minutes and is not meant to make money.
STRATEGY("Example strategy", .overlay = true)
{
  // 1. INPUTS. They appear in the settings of the strategy, and the optimiser can try values for them.
  int    fastLen = input(20, "Fast average (bars)", {.min = 2});
  int    slowLen = input(100, "Slow average (bars)", {.min = 5});
  int    rsiLen  = input(5, "RSI length", {.min = 2});
  double dip     = input(35.0, "Buy after the RSI was below (shorts: above 100 minus this)", {.min = 5, .max = 50});
  double stopAtr = input(2.0, "Stop loss, x average range", {.min = 0.25, .step = 0.25});
  double reward  = input(1.5, "Take profit, x stop", {.min = 0.25, .step = 0.25});
  double risk    = input(500.0, "Risk per trade, $", {.min = 50, .step = 50});
  int    most    = input(10, "At most, contracts", {.min = 1});
  bool   shorts  = input(true, "Sell short too");

  // 2. WHAT IS REMEMBERED from bar to bar. Variables inside bar() start again on every bar, these do not.
  int today = 0;                       // trades of this day

  // 3. bar() runs once for every bar, from the oldest to the newest.
  void bar() {
    double fast = ta.ema(close, fastLen);
    double slow = ta.ema(close, slowLen);
    double rsi  = ta.rsi(close, rsiLen);
    double atr  = ta.atr(14);
    plot(fast, "Fast average", {.color = 0x2962ff});
    plot(slow, "Slow average", {.color = 0xff9800});

    if (ne(ta.change(time("D")), 0)) today = 0;                                                  // a new trading day
    double clock = hour(time, "America/New_York") * 60 + minute(time, "America/New_York");       // minutes since midnight in New York
    bool   open  = clock >= 9 * 60 + 45 && clock < 15 * 60;                                       // new trades from 09:45 to 15:00

    // The size: so many contracts that the stop costs about the chosen risk. syminfo.pointvalue is what one point is worth.
    double stop = atr * stopAtr;
    double qty  = math.max(1, math.min(most, math.floor(risk / (stop * syminfo.pointvalue))));      // at least one

    bool up   = fast > slow && ta.crossover(rsi, dip);                                            // trend up, and the dip is over
    bool down = fast < slow && ta.crossunder(rsi, 100 - dip);                                     // the mirror image
    if (open && today < 3 && strategy.position_size == 0) {
      if (up) {
        strategy.entry("Long", Long, {.qty = qty});
        strategy.exit("Long exit", "Long", {.limit = close + stop * reward, .stop = close - stop});
        today++;
      } else if (down && shorts) {
        strategy.entry("Short", Short, {.qty = qty});
        strategy.exit("Short exit", "Short", {.limit = close - stop * reward, .stop = close + stop});
        today++;
      }
    }
    if (clock >= 15 * 60 + 45 && strategy.position_size != 0) strategy.close_all({.comment = "End of day"});      // nothing is held overnight
  }
};
