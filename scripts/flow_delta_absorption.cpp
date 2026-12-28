#include <bt/script.h>

// An example of a strategy that reads order flow. It looks for a bar with far more aggressive buying than selling (or the
// other way round) that did not get the price anywhere: somebody absorbed it. It then trades against that volume.
// It is here to show how the series are used, not as a strategy that makes money.
STRATEGY("Delta absorption", .overlay = true)
{
  int    lookback = input(50, "Bars for the usual delta", {.min = 10});
  double mult     = input(2.5, "Delta, multiple of the usual", {.min = 1, .step = 0.5});
  double maxMove  = input(0.25, "Close moved at most (part of the bar's range)", {.min = 0, .max = 1, .step = 0.05});
  bool   useBook  = input(false, "Order book must lean the same way (L2)");
  double stopAtr  = input(1.5, "Stop (multiple of the average range)", {.min = 0.1, .step = 0.1});
  double rr       = input(2.0, "Take profit (multiple of the stop)", {.min = 0.1, .step = 0.5});
  int    qty      = input(1, "Contracts", {.min = 1});

  Series<double> usual;

  void bar() {
    double t     = hour(time, "America/New_York") * 60 + minute(time, "America/New_York");
    bool   inRth = t >= 575 && t < 930;

    usual = ta.sma(math.abs(flow.delta), lookback);
    bool   heavy = math.abs(flow.delta) > usual[1] * mult;
    bool   stuck = (close - open) * math.sign(flow.delta) <= (high - low) * maxMove;
    double tilt  = flow.avg_bid_depth10 - flow.avg_ask_depth10;
    double range = ta.atr(lookback);

    bool bookLong  = !useBook || (flow.l2 && tilt > 0);
    bool bookShort = !useBook || (flow.l2 && tilt < 0);

    if (inRth && heavy && stuck && strategy.position_size == 0) {
      if (flow.delta < 0 && bookLong) {
        strategy.entry("Long", Long, {.qty = qty});
        strategy.exit("Long exit", "Long", {.limit = close + stopAtr * rr * range, .stop = close - stopAtr * range});
      }
      if (flow.delta > 0 && bookShort) {
        strategy.entry("Short", Short, {.qty = qty});
        strategy.exit("Short exit", "Short", {.limit = close - stopAtr * rr * range, .stop = close + stopAtr * range});
      }
    }

    if (t >= 955 && strategy.position_size != 0) strategy.close_all({.comment = "End of day"});

    plotshape(inRth && heavy && stuck && flow.delta < 0, "Selling absorbed", {.style = shape.triangleup, .location = location.belowbar, .color = color.teal, .size = size.tiny});
    plotshape(inRth && heavy && stuck && flow.delta > 0, "Buying absorbed", {.style = shape.triangledown, .location = location.abovebar, .color = color.red, .size = size.tiny});
  }
};
