#include <bt/script.h>

INDICATOR("Moving Average Convergence Divergence", .shorttitle = "MACD", .overlay = false)
{
  int    fastLength   = input(12, "Fast Length", {.min = 1});
  int    slowLength   = input(26, "Slow Length", {.min = 1});
  int    signalLength = input(9, "Signal Smoothing", {.min = 1});
  Source src          = input(close, "Source");

  Series<double> hist;

  void bar() {
    auto [macdLine, signalLine, histogram] = ta.macd(src, fastLength, slowLength, signalLength);
    hist = histogram;

    Color histColor = hist >= 0 ? (hist > hist[1] ? 0x26a69a : 0xb2dfdb) : (hist < hist[1] ? 0xff5252 : 0xffcdd2);
    plot(hist, "Histogram", {.color = histColor, .style = plot.style_columns});
    plot(macdLine, "MACD", {.color = 0x2962ff});
    plot(signalLine, "Signal", {.color = 0xff6d00});
    hline(0, "Zero line", {.color = color.fade(0x787b86, 50)});
  }
};
