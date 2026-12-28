#include <bt/script.h>

INDICATOR("Volume Weighted Average Price", .shorttitle = "VWAP", .overlay = true)
{
  Color lineColor = input.color(0x2962ff, "Color");
  int   lineWidth = input(1, "Line width", {.min = 1, .max = 4});

  void bar() {
    // starts again at the beginning of every trading day
    plot(ta.vwap(hlc3), "VWAP", {.color = lineColor, .linewidth = lineWidth});
  }
};
