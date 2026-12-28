#include <bt/script.h>

INDICATOR("Supertrend", .overlay = true)
{
  int    atrPeriod = input(10, "ATR Length", {.min = 1});
  double factor    = input(3.0, "Factor", {.min = 0.01, .step = 0.01});

  void bar() {
    auto [supertrend, direction] = ta.supertrend(factor, atrPeriod);
    if (barstate.isfirst) supertrend = na;

    auto middle = plot(barstate.isfirst ? na : (open + close) / 2, "Body middle", {.display = display.none});
    auto up     = plot(direction < 0 ? supertrend : na, "Up trend", {.color = color.green, .style = plot.style_linebr});
    auto down   = plot(direction < 0 ? na : supertrend, "Down trend", {.color = color.red, .style = plot.style_linebr});
    fill(middle, up, {.color = color.fade(color.green, 90)});
    fill(middle, down, {.color = color.fade(color.red, 90)});
  }
};
