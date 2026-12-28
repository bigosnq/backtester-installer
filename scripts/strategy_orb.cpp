#include <bt/script.h>

// Marks the high and low of the first minutes after the New York open (09:30) and trades the first break of that range.
// One trade a day, on request none close to big US news; everything is closed before the end of the regular session. Use a timeframe of 15 minutes or less.
STRATEGY("Opening range breakout", .overlay = true)
{
  int    rangeMin = input(15, "Opening range (minutes)", {.options = {5, 15, 30, 60}});
  double rr       = input(2.0, "Take profit (multiple of the range)", {.min = 0.5, .step = 0.5});
  int    qty      = input(1, "Contracts", {.min = 1});
  bool   skipNews = input(false, "No new trades around big US news (Fed decision, CPI, jobs report)");
  int    newsMin  = input(30, "Minutes before and after the news", {.min = 0, .max = 1440, .step = 5});

  double hi = na, lo = na;                          // the range of today
  bool   traded = false;

  void bar() {
    double t        = hour(time, "America/New_York") * 60 + minute(time, "America/New_York");
    bool   newDay   = ne(ta.change(time("D")), 0);
    bool   inRange  = t >= 570 && t < 570 + rangeMin;
    bool   canTrade = t >= 570 + rangeMin && t < 945;

    if (newDay) {
      hi = lo = na;
      traded = false;
    }
    if (inRange) {
      hi = na(hi) ? high : math.max(hi, high);
      lo = na(lo) ? low : math.min(lo, low);
    }

    plot(canTrade ? hi : na, "Range high", {.color = 0x089981, .style = plot.style_linebr});
    plot(canTrade ? lo : na, "Range low", {.color = 0xf23645, .style = plot.style_linebr});

    bool   quiet = !skipNews || !news.in_window(newsMin, newsMin, "high");
    double size  = hi - lo;
    if (canTrade && quiet && !traded && strategy.position_size == 0 && size > 0) {
      if (close > hi) {
        strategy.entry("Long", Long, {.qty = qty});
        strategy.exit("Long exit", "Long", {.limit = close + size * rr, .stop = lo});
        traded = true;
      } else if (close < lo) {
        strategy.entry("Short", Short, {.qty = qty});
        strategy.exit("Short exit", "Short", {.limit = close - size * rr, .stop = hi});
        traded = true;
      }
    }

    if (t >= 945 && strategy.position_size != 0) strategy.close_all({.comment = "End of day"});
  }
};
