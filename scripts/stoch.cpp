#include <bt/script.h>

INDICATOR("Stochastic", .shorttitle = "Stoch", .overlay = false)
{
  int periodK = input(14, "%K Length", {.min = 1});
  int smoothK = input(1, "%K Smoothing", {.min = 1});
  int periodD = input(3, "%D Smoothing", {.min = 1});

  void bar() {
    double k = ta.sma(ta.stoch(close, high, low, periodK), smoothK);
    double d = ta.sma(k, periodD);

    plot(k, "%K", {.color = 0x2962ff});
    plot(d, "%D", {.color = 0xff6d00});
    auto upper = hline(80, "Upper band", {.color = 0x787b86});
    hline(50, "Middle band", {.color = color.fade(0x787b86, 50)});
    auto lower = hline(20, "Lower band", {.color = 0x787b86});
    fill(upper, lower, {.color = color.fade(0x2196f3, 90), .title = "Background"});
  }
};
