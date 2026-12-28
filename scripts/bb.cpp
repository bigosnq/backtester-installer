#include <bt/script.h>

INDICATOR("Bollinger Bands", .shorttitle = "BB", .overlay = true)
{
  int    length = input(20, "Length", {.min = 1});
  Source src    = input(close, "Source");
  double mult   = input(2.0, "StdDev", {.min = 0.001, .step = 0.1});

  void bar() {
    double basis = ta.sma(src, length);
    double dev   = mult * ta.stdev(src, length);

    plot(basis, "Basis", {.color = 0x2962ff});
    auto upper = plot(basis + dev, "Upper", {.color = 0xf23645});
    auto lower = plot(basis - dev, "Lower", {.color = 0x089981});
    fill(upper, lower, {.color = color.fade(0x2196f3, 95), .title = "Background"});
  }
};
