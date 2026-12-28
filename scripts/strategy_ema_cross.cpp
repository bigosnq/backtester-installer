#include <bt/script.h>

// Buys when the fast average crosses above the slow one and sells short on the cross back.
// Every position has a stop loss and a take profit, measured in ticks from the entry.
STRATEGY("EMA cross", .overlay = true)
{
  int fastLen = input(9, "Fast EMA", {.min = 1});
  int slowLen = input(21, "Slow EMA", {.min = 2});
  int stopT   = input(60, "Stop loss (ticks)", {.min = 1});
  int targetT = input(120, "Take profit (ticks)", {.min = 1});
  int qty     = input(1, "Contracts", {.min = 1});

  void bar() {
    double fast = ta.ema(close, fastLen);
    double slow = ta.ema(close, slowLen);
    plot(fast, "Fast EMA", {.color = 0x2962ff});
    plot(slow, "Slow EMA", {.color = 0xff9800});

    if (ta.crossover(fast, slow))  strategy.entry("Long", Long, {.qty = qty});
    if (ta.crossunder(fast, slow)) strategy.entry("Short", Short, {.qty = qty});

    strategy.exit("Long exit", "Long", {.profit = targetT, .loss = stopT});
    strategy.exit("Short exit", "Short", {.profit = targetT, .loss = stopT});
  }
};
