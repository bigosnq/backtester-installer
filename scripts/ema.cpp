#include <bt/script.h>

INDICATOR("Moving Average Exponential", .shorttitle = "EMA", .overlay = true)
{
  int    length    = input(20, "Length", {.min = 1});
  Source src       = input(close, "Source");
  Color  lineColor = input.color(0x2962ff, "Color");
  int    lineWidth = input(1, "Line width", {.min = 1, .max = 4});

  void bar() {
    plot(ta.ema(src, length), "EMA", {.color = lineColor, .linewidth = lineWidth});
  }
};
