#include <bt/script.h>

INDICATOR("Average True Range", .shorttitle = "ATR", .overlay = false)
{
  int length = input(14, "Length", {.min = 1});

  void bar() {
    plot(ta.atr(length), "ATR", {.color = 0xb71c1c});
  }
};
