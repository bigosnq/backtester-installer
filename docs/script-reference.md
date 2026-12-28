# Script reference

[Writing scripts](scripts.md) | made from the source by `python tests/docs.py --write`

`[x]` may be left out. `{.a, .b}` are options, written `{.a = value}` in the order shown. A script begins with `#include <bt/script.h>`.

## Functions

### General and drawing

| Function | |
|---|---|
| `INDICATOR("title", [.shorttitle, .overlay, .format, .precision, .max_lines_count, .max_labels_count, .max_boxes_count, .max_polylines_count])` | the first line of an indicator |
| `STRATEGY("title", [.shorttitle, .overlay, .format, .precision, .max_lines_count, .max_labels_count, .max_boxes_count, .max_polylines_count, .hedging, .pyramiding, .default_qty_type, .default_qty_value, .initial_capital, .commission_type, .commission_value, .slippage, .backtest_fill_limits_assumption, .process_orders_on_close])` | the first line of a strategy; what is left out comes from the session |
| `input(default, ["title", {.min, .max, .step, .options, .tooltip, .row, .group}])` | the default decides the kind: 20, 20.0, true, "text", close, a colour |
| `na(x)` | is there no value |
| `nz(x, [replacement])` |  |
| `ne(a, b)` | a != b, false when one of them is na |
| `security("D", [&] { return expression; }, [{.gaps, .lookahead}])` | the expression on the bars of a longer timeframe |
| `values(a, b, ...)` | several results from one security call: auto [a, b] = security("D", [&] { return values(open, close); }); |
| `timestamp("2024-01-31 09:30 -0500")` | milliseconds since 1970 |
| `timestamp(year, month, day, [hour, minute, second])` |  |
| `timestamp("America/New_York", year, month, day, [hour, minute, second])` |  |
| `plot(value, ["title", {.color, .linewidth, .style, .trackprice, .histbase, .offset, .show_last, .display, .linestyle}])` |  |
| `plotshape(condition, ["title", {.style, .location, .color, .offset, .text, .textcolor, .size, .show_last, .display}])` |  |
| `plotchar(condition, ["title", {.style = "the character", .location, .color, .offset, .text, .textcolor, .size, .show_last, .display}])` |  |
| `plotarrow(value, ["title", {.colorup, .colordown, .offset, .minheight, .maxheight, .show_last, .display}])` |  |
| `plotcandle(open, high, low, close, ["title", {.color, .wickcolor, .show_last, .bordercolor, .display}])` |  |
| `plotbar(open, high, low, close, ["title", {.color, .show_last, .display}])` |  |
| `hline(price, ["title", {.color, .linestyle, .linewidth, .display}])` |  |
| `fill(plotA, plotB, [{.color, .title, .show_last, .fillgaps, .display}])` |  |
| `fill(plotA, plotB, top, bottom, topColor, bottomColor, [{...}])` |  |
| `bgcolor(color, [{.offset, .show_last, .title, .display}])` |  |
| `barcolor(color, [{.offset, .show_last, .title, .display}])` |  |
| `line(x1, y1, x2, y2, [{.xloc, .extend, .color, .style, .width}])` |  |
| `line.copy(line)` |  |
| `line.all()` |  |
| `label(x, y, ["text", {.xloc, .yloc, .color, .style, .textcolor, .size, .textalign, .tooltip, .font}])` |  |
| `label.copy(label)` |  |
| `label.all()` |  |
| `box(left, top, right, bottom, [{.border_color, .border_width, .border_style, .extend, .xloc, .bgcolor, .text, .text_size, .text_color, .text_halign, .text_valign, .text_wrap, .font}])` |  |
| `box.copy(box)` |  |
| `box.all()` |  |
| `table(position, columns, rows, [{.bgcolor, .frame_color, .frame_width, .border_color, .border_width}])` |  |
| `linefill(lineA, lineB, color)` |  |
| `polyline({{.index, .price}, ...}, [{.curved, .closed, .xloc, .line_color, .fill_color, .line_style, .line_width}])` |  |
| `watch("name", value)` | shows a value of this bar in the editor's debugger, next to the plots; a number, true or false, or text |
| `time("D", ["0930-1600", timezone])` | when the bar of that timeframe starts, na outside of the session |
| `time_close(["D", session, timezone])` |  |
| `year(ms, [timezone])` |  |
| `month(ms, [timezone])` |  |
| `dayofmonth(ms, [timezone])` |  |
| `dayofweek(ms, [timezone])` |  |
| `hour(ms, [timezone])` |  |
| `minute(ms, [timezone])` |  |
| `second(ms, [timezone])` |  |
| `weekofyear(ms, [timezone])` |  |

### Inputs

| Function | |
|---|---|
| `input.color(default, ["title", {...}])` |  |
| `input.time(ms, ["title", {...}])` |  |
| `input.timeframe("60", ["title", {...}])` |  |
| `input.session("0930-1600", ["title", {...}])` |  |
| `input.symbol("NQ1!", ["title", {...}])` |  |
| `input.text_area("text", ["title", {...}])` |  |
| `input.pick(Enum::A, "title", {{Enum::A, "A"}, {Enum::B, "B"}}, [{...}])` |  |

### Colours

| Function | |
|---|---|
| `color.fade(color, transparency)` | 0 is solid, 100 invisible |
| `color.rgb(r, g, b, [transparency])` |  |
| `color.from_gradient(value, low, high, colorAtLow, colorAtHigh)` |  |
| `color.r(color)` |  |
| `color.g(color)` |  |
| `color.b(color)` |  |
| `color.t(color)` |  |

### Mathematics

| Function | |
|---|---|
| `math.abs(x)` |  |
| `math.floor(x)` |  |
| `math.ceil(x)` |  |
| `math.trunc(x)` |  |
| `math.sqrt(x)` |  |
| `math.sign(x)` |  |
| `math.exp(x)` |  |
| `math.log(x)` |  |
| `math.log10(x)` |  |
| `math.pow(x, y)` |  |
| `math.sin(x)` |  |
| `math.cos(x)` |  |
| `math.tan(x)` |  |
| `math.asin(x)` |  |
| `math.acos(x)` |  |
| `math.atan(x)` |  |
| `math.todegrees(x)` |  |
| `math.toradians(x)` |  |
| `math.mod(a, b)` |  |
| `math.max(a, b, ...)` |  |
| `math.min(a, b, ...)` |  |
| `math.avg(a, b, ...)` |  |
| `math.round(x, [precision])` |  |
| `math.round_to_mintick(x)` |  |
| `math.random([low, high])` |  |

### Text

| Function | |
|---|---|
| `str.tostring(x, [format])` | "#.##", "0.00", "#,##0", format.mintick |
| `str.tonumber(text)` |  |
| `str.format("{0} of {1,number,#.#}", a, b, ...)` |  |
| `str.format_time(ms, ["yyyy-MM-dd HH:mm", timezone])` |  |
| `str.length(text)` |  |
| `str.contains(text, part)` |  |
| `str.pos(text, part)` |  |
| `str.substring(text, from, [to])` |  |
| `str.replace(text, target, with, [occurrence])` |  |
| `str.replace_all(text, target, with)` |  |
| `str.split(text, separator)` |  |
| `str.lower(text)` |  |
| `str.upper(text)` |  |
| `str.match(text, regex)` | the first part that fits the pattern |
| `str.startswith(text, part)` |  |
| `str.endswith(text, part)` |  |
| `str.trim(text)` |  |
| `str.repeat(text, n, [separator])` |  |

### Log

| Function | |
|---|---|
| `log.info("{0}", value, ...)` |  |
| `log.warning("{0}", value, ...)` |  |
| `log.error("{0}", value, ...)` |  |

### Technical analysis

| Function | |
|---|---|
| `ta.sma(x, length)` |  |
| `ta.ema(x, length)` |  |
| `ta.rma(x, length)` |  |
| `ta.wma(x, length)` |  |
| `ta.vwma(x, length)` |  |
| `ta.swma(x)` |  |
| `ta.hma(x, length)` |  |
| `ta.alma(x, length, [offset, sigma, floor])` |  |
| `ta.linreg(x, length, [offset])` |  |
| `ta.highest([x], length)` |  |
| `ta.lowest([x], length)` |  |
| `ta.highestbars([x], length)` |  |
| `ta.lowestbars([x], length)` |  |
| `ta.max(x)` |  |
| `ta.min(x)` |  |
| `ta.pivothigh([x], left, right)` |  |
| `ta.pivotlow([x], left, right)` |  |
| `ta.change(x, [length])` |  |
| `ta.changed(condition)` |  |
| `ta.mom(x, length)` |  |
| `ta.roc(x, length)` |  |
| `ta.rising(x, length)` |  |
| `ta.falling(x, length)` |  |
| `ta.crossover(a, b)` |  |
| `ta.crossunder(a, b)` |  |
| `ta.cross(a, b)` |  |
| `ta.barssince(condition)` |  |
| `ta.valuewhen(condition, x, [occurrence])` |  |
| `ta.fixnan(x)` |  |
| `ta.cum(x)` |  |
| `ta.sum(x, length)` |  |
| `ta.tr([handle_na])` |  |
| `ta.atr(length)` |  |
| `ta.stdev(x, length, [biased])` |  |
| `ta.variance(x, length, [biased])` |  |
| `ta.dev(x, length)` |  |
| `ta.median(x, length)` |  |
| `ta.mode(x, length)` |  |
| `ta.range(x, length)` |  |
| `ta.percentrank(x, length)` |  |
| `ta.percentile_linear_interpolation(x, length, percent)` |  |
| `ta.percentile_nearest_rank(x, length, percent)` |  |
| `ta.correlation(a, b, length)` |  |
| `ta.rsi(x, length)` |  |
| `ta.macd(x, fast, slow, signal)` | auto [macd, signal, histogram] |
| `ta.bb(x, length, [mult])` | auto [middle, upper, lower] |
| `ta.bbw(x, length, [mult])` |  |
| `ta.kc(x, length, [mult, useTrueRange])` | auto [middle, upper, lower] |
| `ta.kcw(x, length, [mult, useTrueRange])` |  |
| `ta.stoch(x, high, low, length)` |  |
| `ta.wpr(length)` |  |
| `ta.cci(x, length)` |  |
| `ta.mfi(x, length)` |  |
| `ta.cmo(x, length)` |  |
| `ta.tsi(x, shortLength, longLength)` |  |
| `ta.cog(x, length)` |  |
| `ta.dmi(length, smoothing)` | auto [plus, minus, adx] |
| `ta.supertrend(factor, atrLength)` | auto [value, direction]; -1 up trend, 1 down trend |
| `ta.sar(start, inc, maximum)` |  |
| `ta.vwap(x, [anchor])` |  |
| `ta.vwap(x, anchor, stdevMult)` | auto [middle, upper, lower] |
| `ta.obv()` |  |
| `ta.accdist()` |  |
| `ta.pvt()` |  |

### Strategy

| Function | |
|---|---|
| `strategy.entry("id", Long, [{.qty, .limit, .stop, .comment}])` | Long or Short; turns an opposite position around |
| `strategy.order("id", Long, [{.qty, .limit, .stop, .comment}])` |  |
| `strategy.exit("id", "from entry", {.qty, .qty_percent, .profit, .limit, .loss, .stop, .trail_price, .trail_points, .trail_offset, .comment, .comment_profit, .comment_loss, .comment_trailing})` | profit, loss and trail_points in ticks |
| `strategy.close("id", [{.comment, .qty, .qty_percent, .immediately}])` |  |
| `strategy.close_all([{.comment, .immediately}])` |  |
| `strategy.cancel("id")` |  |
| `strategy.cancel_all()` |  |
| `strategy.allow_entry_in("long")` | "long", "short" or "all" |
| `strategy.default_entry_qty(price)` |  |
| `strategy.opentrades.profit(k)` |  |
| `strategy.opentrades.entry_price(k)` |  |
| `strategy.opentrades.entry_bar_index(k)` |  |
| `strategy.opentrades.entry_time(k)` |  |
| `strategy.opentrades.size(k)` |  |
| `strategy.opentrades.entry_id(k)` |  |
| `strategy.opentrades.entry_comment(k)` |  |
| `strategy.closedtrades.profit(k)` |  |
| `strategy.closedtrades.entry_price(k)` |  |
| `strategy.closedtrades.entry_bar_index(k)` |  |
| `strategy.closedtrades.entry_time(k)` |  |
| `strategy.closedtrades.size(k)` |  |
| `strategy.closedtrades.entry_id(k)` |  |
| `strategy.closedtrades.entry_comment(k)` |  |
| `strategy.closedtrades.exit_price(k)` |  |
| `strategy.closedtrades.exit_bar_index(k)` |  |
| `strategy.closedtrades.exit_time(k)` |  |
| `strategy.closedtrades.commission(k)` |  |
| `strategy.closedtrades.exit_id(k)` |  |

### Prop accounts a script keeps itself

| Function | |
|---|---|
| `accounts.bought([price])` | for a strategy that keeps the books of its prop accounts itself: an evaluation was bought. The Prop evals page then shows these accounts and counts them by week. Without a price that of the plan counts |
| `accounts.passed()` | the evaluation was passed: the funded account begins, with nothing on it |
| `accounts.paid(amount)` | a payout, in dollars before the split |
| `accounts.lost()` | the evaluation failed, or the funded account was lost or given up |
| `accounts.live()` | the firm moved the funded account to live. Every call counts for the end of its bar; one that makes no sense is left out with a warning; none of them changes a trade |

### Timeframes

| Function | |
|---|---|
| `timeframe.in_seconds(["60"])` |  |
| `timeframe.from_seconds(300)` |  |
| `timeframe.change("D")` | does a new bar of that timeframe start here |

### Daily order-flow values

| Function | |
|---|---|
| `flow.daily("name")` | a value of the trading day from the order-flow table |

### News calendar

| Function | |
|---|---|
| `news.today(["CPI", ...])` | is there a release on this bar's day (New York date; on daily bars the trading day). Kinds: FOMC, CPI, NFP, PPI, RETAIL, GDP, PCE, HOL (a holiday), high (FOMC, CPI, NFP), all; without one: all seven releases |
| `news.minutes_to_next(["high", ...])` | minutes from the start of this bar to the next release, na when none is known |
| `news.minutes_since_last(["high", ...])` | minutes since the last release at or before the start of this bar, na when none is known |
| `news.in_window(before, after, ["FOMC", ...])` | does this bar touch the time from so many minutes before a release to so many after it |
| `news.next_time(["FOMC", ...])` | time of the next release, in milliseconds |
| `news.last_time(["FOMC", ...])` | time of the last release, in milliseconds |

### Errors

| Function | |
|---|---|
| `runtime.error("message")` | stops the script |

## Types and their methods

| Type | Methods |
|---|---|
| `Series<double>` | `value` |
| `Array<T>` | `size` `get` `set` `push` `unshift` `pop` `shift` `remove` `insert` `first` `last` `clear` `fill` `includes` `indexof` `lastindexof` `reverse` `concat` `slice` `sort` `sort_indices` `sum` `avg` `min` `max` `median` `mode` `variance` `stdev` `range` `percentile_linear_interpolation` `percentile_nearest_rank` `percentrank` `covariance` `standardize` `abs` `every` `some` `binary_search` `binary_search_leftmost` `binary_search_rightmost` `join` |
| `Map<K, V>` | `get` `put` `put_all` `contains` `remove` `keys` `values` `size` `clear` |
| `Matrix<T>` | `rows` `columns` `elements_count` `get` `set` `row` `col` `add_row` `add_col` `remove_row` `remove_col` `fill` `all` `sum` `avg` `max` `min` |
| `Line` | `set_x1` `set_y1` `set_x2` `set_y2` `set_xy1` `set_xy2` `set_xloc` `set_extend` `set_color` `set_style` `set_width` `get_x1` `get_y1` `get_x2` `get_y2` `get_price` `isNa` `remove` |
| `Label` | `set_x` `set_y` `set_xy` `set_xloc` `set_yloc` `set_text` `set_tooltip` `set_color` `set_textcolor` `set_style` `set_textalign` `set_size` `get_x` `get_y` `get_text` `isNa` `remove` |
| `Box` | `set_left` `set_top` `set_right` `set_bottom` `set_lefttop` `set_rightbottom` `set_xloc` `set_border_color` `set_border_width` `set_border_style` `set_extend` `set_bgcolor` `set_text` `set_text_size` `set_text_color` `set_text_halign` `set_text_valign` `set_text_wrap` `get_left` `get_top` `get_right` `get_bottom` `isNa` `remove` |
| `Table` | `cell` `cell_set_text` `cell_set_bgcolor` `cell_set_text_color` `cell_set_text_size` `cell_set_tooltip` `clear` `merge_cells` `set_position` `set_bgcolor` `set_frame_color` `set_frame_width` `set_border_color` `set_border_width` `isNa` `remove` |
| `Linefill` | `set_color` `get_line1` `get_line2` `isNa` `remove` |
| `Polyline` | `isNa` `remove` |

## Variables

`open` `high` `low` `close` `volume` `hl2` `hlc3` `ohlc4` `hlcc4` `time` `time_close` `time_tradingday` `timenow` `bar_index` `last_bar_index` `na` `news.is_holiday` `year` `month` `dayofmonth` `dayofweek` `hour` `minute` `second` `weekofyear` `barstate.isfirst` `barstate.islast` `barstate.isnew` `barstate.ishistory` `barstate.isrealtime` `barstate.isconfirmed` `barstate.islastconfirmedhistory` `timeframe.period` `timeframe.multiplier` `timeframe.isintraday` `timeframe.isdaily` `timeframe.isweekly` `timeframe.ismonthly` `timeframe.isdwm` `timeframe.isseconds` `timeframe.isminutes` `syminfo.tickerid` `syminfo.ticker` `syminfo.prefix` `syminfo.root` `syminfo.description` `syminfo.currency` `syminfo.timezone` `syminfo.type` `syminfo.mintick` `syminfo.pointvalue` `strategy.position_size` `strategy.position_avg_price` `strategy.netprofit` `strategy.grossprofit` `strategy.grossloss` `strategy.max_drawdown` `strategy.max_runup` `strategy.initial_capital` `strategy.wintrades` `strategy.losstrades` `strategy.eventrades` `strategy.opentrades` `strategy.closedtrades` `strategy.openprofit` `strategy.equity`

## Constants

`Long` `Short` `math.pi` `math.e` `math.phi` `math.rphi` `order.ascending` `order.descending` `strategy.fixed` `strategy.cash` `strategy.percent_of_equity` `color.aqua` `color.black` `color.blue` `color.fuchsia` `color.gray` `color.green` `color.lime` `color.maroon` `color.navy` `color.olive` `color.orange` `color.purple` `color.red` `color.silver` `color.teal` `color.white` `color.yellow` `plot.style_line` `plot.style_linebr` `plot.style_stepline` `plot.style_stepline_diamond` `plot.style_steplinebr` `plot.style_histogram` `plot.style_cross` `plot.style_area` `plot.style_areabr` `plot.style_columns` `plot.style_circles` `plot.linestyle_solid` `plot.linestyle_dotted` `plot.linestyle_dashed` `hline.style_solid` `hline.style_dotted` `hline.style_dashed` `line.style_solid` `line.style_dotted` `line.style_dashed` `line.style_arrow_left` `line.style_arrow_right` `line.style_arrow_both` `label.style_none` `label.style_xcross` `label.style_cross` `label.style_triangleup` `label.style_triangledown` `label.style_flag` `label.style_circle` `label.style_arrowup` `label.style_arrowdown` `label.style_label_up` `label.style_label_down` `label.style_label_left` `label.style_label_right` `label.style_label_lower_left` `label.style_label_lower_right` `label.style_label_upper_left` `label.style_label_upper_right` `label.style_label_center` `label.style_square` `label.style_diamond` `label.style_text_outline` `shape.xcross` `shape.cross` `shape.triangleup` `shape.triangledown` `shape.flag` `shape.circle` `shape.arrowup` `shape.arrowdown` `shape.labelup` `shape.labeldown` `shape.square` `shape.diamond` `location.abovebar` `location.belowbar` `location.top` `location.bottom` `location.absolute` `xloc.bar_index` `xloc.bar_time` `yloc.price` `yloc.abovebar` `yloc.belowbar` `extend.none` `extend.left` `extend.right` `extend.both` `size.auto_` `size.tiny` `size.small` `size.normal` `size.large` `size.huge` `position.top_left` `position.top_center` `position.top_right` `position.middle_left` `position.middle_center` `position.middle_right` `position.bottom_left` `position.bottom_center` `position.bottom_right` `text.align_left` `text.align_center` `text.align_right` `text.align_top` `text.align_bottom` `text.wrap_auto` `text.wrap_none` `format.inherit` `format.price` `format.volume` `format.percent` `format.mintick` `display.none` `display.pane` `display.data_window` `display.price_scale` `display.status_line` `display.all` `dayofweek.sunday` `dayofweek.monday` `dayofweek.tuesday` `dayofweek.wednesday` `dayofweek.thursday` `dayofweek.friday` `dayofweek.saturday`

## Order flow

NQ and MNQ, from the 1-minute timeframe up. *Longer bars* says how minutes are put together.

| Series | Longer bars | What |
|---|---|---|
| `flow.delta` | sum | aggressive buying minus aggressive selling, contracts |
| `flow.buy` | sum | contracts bought at the ask (aggressive buying) |
| `flow.sell` | sum | contracts sold at the bid (aggressive selling) |
| `flow.delta_high` | extreme so far | highest the delta got inside the bar |
| `flow.delta_low` | extreme so far | lowest the delta got inside the bar |
| `flow.trades` | sum | number of trades |
| `flow.orders` | sum | number of aggressive orders (fills of one order counted once) |
| `flow.max_order` | largest | largest aggressive order, contracts |
| `flow.big10_buy` | sum | contracts bought by orders of 10 or more |
| `flow.big10_sell` | sum | contracts sold by orders of 10 or more |
| `flow.big25_buy` | sum | contracts bought by orders of 25 or more |
| `flow.big25_sell` | sum | contracts sold by orders of 25 or more |
| `flow.vwap` | weighted average | average traded price of the bar |
| `flow.spread` | last | ask minus bid at the end of the bar (L2) |
| `flow.bid_size` | last | resting size at the best bid, end of the bar (L2) |
| `flow.ask_size` | last | resting size at the best ask, end of the bar (L2) |
| `flow.bid_depth5` | last | resting size on the first 5 bid levels (L2) |
| `flow.ask_depth5` | last | resting size on the first 5 ask levels (L2) |
| `flow.bid_depth10` | last | resting size on the first 10 bid levels (L2) |
| `flow.ask_depth10` | last | resting size on the first 10 ask levels (L2) |
| `flow.avg_bid_size` | average | average over the bar of bid_size (L2) |
| `flow.avg_ask_size` | average | average over the bar of ask_size (L2) |
| `flow.avg_bid_depth5` | average | average over the bar of bid_depth5 (L2) |
| `flow.avg_ask_depth5` | average | average over the bar of ask_depth5 (L2) |
| `flow.avg_bid_depth10` | average | average over the bar of bid_depth10 (L2) |
| `flow.avg_ask_depth10` | average | average over the bar of ask_depth10 (L2) |
| `flow.bid_added` | sum | size added at the best bid (L2) |
| `flow.bid_removed` | sum | size taken or pulled from the best bid (L2) |
| `flow.ask_added` | sum | size added at the best ask (L2) |
| `flow.ask_removed` | sum | size taken or pulled from the best ask (L2) |
| `flow.bid_added_behind` | sum | size added 1 to 9 ticks behind the best bid (L2) |
| `flow.bid_removed_behind` | sum | size removed 1 to 9 ticks behind the best bid (L2) |
| `flow.ask_added_behind` | sum | size added 1 to 9 ticks behind the best ask (L2) |
| `flow.ask_removed_behind` | sum | size removed 1 to 9 ticks behind the best ask (L2) |
| `flow.book_events` | sum | changes of the order book (L2) |
| `flow.l2` | largest | true on bars with checked L2 order-book data (on longer bars: for at least 95% of their minutes) |

### Daily values

`flow.daily("name")`. *Known at* is New York time; before it the value is `na`.

| Name | Known at | What |
|---|---|---|
| `full_day` |  | 1 on a normal day, 0 on a half day or holiday session (under 380 minutes of regular hours) |
| `roll` |  | 1 on the first day the chart shows a new contract month: prices of the day before are not comparable |
| `evening_shift` |  | points to add to the prices of the evening before when the chart goes to the new contract month at midnight, 0 on all other days |
| `atr10` |  | average true range of the regular hours of the ten trading days before, points |
| `range10` |  | average range (high to low) of the ten full trading days before, points |
| `prev_close` |  | last price of the regular hours of the full trading day before; na when the contract month changed |
| `no_trade` |  | 1 on days with a rate decision, CPI, payrolls or core PCE, from December 20 to 31, on the first five trading days of January and on bank holidays |
| `news_0830` |  | 1 when payrolls, CPI or core PCE come out at 08:30 |
| `fomc` |  | 1 when the rate decision comes out at 14:00 |
| `month_turn` |  | 1 on the last and the first three trading days of a month |
| `net_gex` | 07:30 | net dealer gamma of QQQ options: the close of the day before with the open interest of the morning |
| `flip_dist` | 07:30 | how far QQQ closed above (+) or below (-) the gamma flip level the evening before, percent |
| `gamma_flip` | 07:30 | gamma flip level in NQ points |
| `call_wall` | 07:30 | call wall (strike with the most call gamma) in NQ points |
| `put_wall` | 07:30 | put wall (strike with the most put gamma) in NQ points |
| `put_wall_rose` | 07:30 | 1 when the put wall is higher than the day before, 0 when it is not |
| `dip_day` | 07:30 | 1 when QQQ lost 0.5% or more the day before while the middle of the two walls did not fall |
| `vol_shock` |  | chance of a volatility shock on the day before, 0 to 1 |
| `trend_ok` | 10:30 | verdict of the order-book filter on the 10:30 trend trade: 1 take it, 0 leave it, na not judged. From a model trained on earlier days |
| `iv_move` | 07:30 | move of the day the options price in (one standard deviation), NQ points: from QQQ options at the close of the day before; na when the contract month changed |
