#include <bt/script.h>

INDICATOR("Moving Average Simple", .shorttitle = "SMA", .overlay = true)
{
  int    length    = input(50, "Length", {.min = 1});
  Source src       = input(close, "Source");
  Color  lineColor = input.color(0xff9800, "Color");
  int    lineWidth = input(1, "Line width", {.min = 1, .max = 4});

  void bar() {
    plot(ta.sma(src, length), "SMA", {.color = lineColor, .linewidth = lineWidth});
  }
};
