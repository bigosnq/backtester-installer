#include <bt/script.h>

INDICATOR("Relative Strength Index", .shorttitle = "RSI", .overlay = false)
{
  int    length   = input(14, "RSI Length", {.min = 1});
  Source src      = input(close, "Source");
  int    maLength = input(14, "Average Length", {.min = 1});
  bool   showMa   = input(true, "Show average");

  void bar() {
    double rsi = ta.rsi(src, length);
    double avg = ta.sma(rsi, maLength);

    plot(rsi, "RSI", {.color = 0x7e57c2});
    plot(showMa ? avg : na, "Average", {.color = 0xf2c94c});
    auto upper = hline(70, "Upper band", {.color = 0x787b86});
    hline(50, "Middle band", {.color = color.fade(0x787b86, 50)});
    auto lower = hline(30, "Lower band", {.color = 0x787b86});
    fill(upper, lower, {.color = color.fade(0x7e57c2, 90), .title = "Background"});
  }
};
