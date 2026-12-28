# Testing a strategy

[Back to the README](../README.md) | [Writing a strategy](scripts.md)

The order that makes sense: **test** a rule, **search** its settings with a part held back or with a **walk-forward**, then **try to
break** it. **Compare** any two tests on the way.

**The tabs.** In a strategy session the chart is a tab of its own, beside *Strategy tester*. Every other tab takes the whole height, and the chart goes on behind
it. A click on a trade in the list shows it on the chart, a double click or Enter replays it. A click on the name of the session goes to the chart and back.

## Strategy tester

Make a *strategy* or *order-flow* session and put a strategy on the chart. The tester runs it over the bars the chart has loaded and
shows net profit, closed trades, win rate, profit factor, average trade, drawdown, open position and waiting orders.
*Load more history* loads older bars. The trades also fill the list of trades, the journal and the Performance page of the session.

*Fills* shows the costs in use. If a test trades for free, the tester says so and offers *Use realistic fills*.

## Test a date range

Runs the strategy over any part of the stored history on any timeframe, whatever the chart shows. *Load into the session* pins the
test: the tester, the trades, the performance and the journal then show it. *Back to the chart's test* undoes that.

**Where an order-flow session ends.** With the last day of the minute order flow. A script that reads only the table of daily values
(`flow.daily`) and none of the series by the minute can go on to the last day of that table that has bars: the chart, the tests, the optimiser,
walk-forward and the random starts then do. The strategy tester says which data ended a test.

## Optimiser

*Optimise...* tries values for the inputs you tick: a range with a step for a number, both ways for a switch.

- **Rank by** net profit, profit factor, or net profit divided by drawdown.
- **Check period**: a share of the period, at its end, is held back. It is not used for the ranking. The table shows both parts, and
  the verdict says whether a setting *holds up* there.
- **Tests at most**: on the processor, when there are more combinations than this, a smart search picks which ones to run.
- Click a row to use its settings and load its test. The best 300 are listed.

**Graphics card.** When a script can be translated for the card, it tests every combination. The results are the same to the last digit as
on the processor, and the best rows are run again there. When it cannot (for example a script with `struct` types of its own, or more
than 20 inputs at once), the processor does the search and the results say why. It needs a graphics driver with OpenCL.

> The more settings you try, the better the best one looks by luck alone. A held-back period is worth something only the first time you
> look at it. If you go back, change the rule and look again, it has become part of the fit.

## Walk-forward

*Walk-forward...* in the strategy tester cuts the period into steps. In each step the optimiser fits the ticked inputs on one window and
the best setting is then tested on the window after it, which it has not seen.

- **Windows:** *rolling* moves fitting windows of the same length along; *anchored* starts every fitting window at the beginning of the
  period, so it grows. *Steps* (2 to 40) and *Fitting share* (10 to 95%) set the lengths, and one sentence says what that comes to.
- **The result** is the test windows joined: every trade in it was made with a setting chosen before its window began. The dashed line
  shows the pace the same settings had where they were fitted. *Walk-forward efficiency* is the money a year out of sample divided by
  the money a year in sample.
- **The table** has a row per step with both windows, both results and the setting chosen. Below it stands how often the settings changed:
  a rule whose best setting jumps around has not found anything stable.
- **Rules of a test window:** it equals the date-range test of that window. The script starts on its first bar, so its averages build up
  inside it and no trade comes from before. A position still open at the end is not counted; the page says how many there were and what
  they stood at. Changing the market, hours, costs or balance during a run stops it.
- *Load into the session* shows the joined test in the tester, and the strategy takes the setting of the last step.

It is only as honest as the first look: running it again and again until it looks good fits the walk-forward itself.

## Comparing tests

*Compare...* is on every result: the tester, date-range tests, every optimiser row, walk-forward, the Robustness page, Prop payouts and Prop evals.
Pick the other test from this session, from another session, or from the pinned and named ones. On the Robustness page a click on a
sensitivity or execution result compares that variant with the test.

- Both curves are drawn over each other in two colours, with the drawdown below them.
- The figures stand side by side with their difference, then the years and the months.
- What differs is listed: settings, inputs, and the lines of the script.
- When the periods differ the totals are not like for like, and the page says so. Tick **Only the dates both cover**.

A session keeps its last 50 tests, and up to 50 more that you pinned or named, in `userdata/tests_<session>.json`. The file is deleted
with the session.

## Robustness

The *Robustness* page asks how far a result can be trusted. It needs at least 20 closed trades.

| Test | Question |
|---|---|
| **Monte Carlo** | How much was luck in the order of the trades? Draws trades or trading days at random, or shuffles them; gives the chance of a loss, of losing the account, and the drawdown to plan for |
| **Block Monte Carlo** | The same with weeks, a month or three months kept whole, so that losing stretches are not spread thin |
| **Missed trades** | What is left when some of the trades are missed at random? |
| **Sensitivity** | Runs the strategy again with every number 10% and 20% lower and higher, every switch the other way, and higher costs. A result that falls apart on a small move was fitted to one lucky value |
| **Execution stress** | Entries and timed exits a minute late, limit orders that need 2 or 4 more ticks through, worse or no fills in fast minutes, and all of it together |
| **One-second fill check** | see below |

These tests assume that the future is like the tested years. They cannot tell you whether a rule will go on working.

### One-second fill check

A test on minute bars has to guess what came first when an entry and its stop, or a stop and a target, lie in the same minute. This check
runs those minutes second by second and lists the trades that came out differently. A small difference means the minute test can be
trusted. It is for bars of one minute to one hour.

## Prop payouts

Runs the trades of a strategy session through the rules of a prop firm, one account after the other. The plan starts with the numbers of
a $50K plan, and every one can be changed:

- **The firm:** profit target, maximum loss at the end of the day and where it stops rising, best day as a share of the profit, contracts,
  price of an evaluation, days between payouts, smallest payout and buffer.
- **Your plan:** what to keep in after a payout, when to take more, sizes as in the test or from the room the account has left, whole NQ
  only from a certain room, and locking in the first payouts (no trades until the payout day once there is enough).
  A *cushion* takes only the smallest payout until that much stays in, and an account whose room falls under a limit can be *given up*.
- **Switches:** every account starts funded, flat around the Fed releases, and a trade of one contract when there was none for days.
- **Other firms:** *Winning days* with *A payout at most, % of the balance* is Topstep's way of paying (tick the box when calendar days are
  needed as well). A loss limit that never rises (static) is *It stops rising at* with the loss as a minus, for example -1000.

The page shows payouts, money paid to you, lost accounts, the longest wait between payouts and broken rules. Three panels show how much
of it was luck:

- **Years put together from the test** in a random order.
- **Trades replayed:** one funded account begun on 1,000 random days, living on the trades the test took. This is kinder than the truth,
  because a strategy begun on that day would have been in another state and taken other trades.
- **The strategy itself begun on random days:** press *Run the strategy*. Every start runs the script fresh from a random trading day; its
  own state, its sizes and its trades begin there, and they go through your plan as one account. It shows how many starts were paid
  within 14, 31, 60 and 120 days, how many accounts were lost, the money to you from the worst 5% to the best 5%, and the longest wait.

Choose 10 to 1,000 starts, and one year, two years or to the end of the test for each. 200 starts of a year take about 10 to 15 seconds
on the computer this was written on, and you can go on working meanwhile. The same settings always draw the same days. When you change
the plan, the starts are counted again without running the script.

*Warm-up days* are bars the script reads before a start without trading. Leave them at 365 if the script uses a long average: 200 daily
closes are about 290 days. Starts near the beginning of the data have fewer, and the page says how many.

If the script keeps the books of a prop account itself, the plan numbers it has as inputs come from the script: change them there.

*Compare...* puts the payout figures, the plan settings that differ and the money paid out over time next to another test. For a test of
another session, open its Prop payouts page once first.

> The Fed decisions and the days of their minutes come from the news calendar (`assets/news/calendar.json`), which has to be extended
> every year. The days of the minutes follow a rule (three weeks after the decision, with known exceptions), not a list from the Fed.

## Random starts

One long test begins on one day, and its result depends on that day. *Random starts* begins the strategy on up to 1,000 random trading days of
its test. Every start runs the script fresh: its own trades, sizes and accounts. Choose how many starts, from which year to which, and how long
each one runs, then press *Run the strategy*. The same settings always draw the same days. The page needs at least 20 closed trades.

- **The chart** has a dot for every start, by the day it began. Full, in your accent colour: the start reached the goal named above the chart. Grey ring: it did
  not. The buttons choose what it shows: money paid to you, first payout (goal: 30 days), the longest wait for the next one (30 days), accounts
  lost, profit factor, profit and drawdown. Point at a dot for its figures.
- **All the statistics**: the least, the average, the middle and the most of everything. *Next payouts* counts every wait from one payout to the
  next, also when the account was lost in between. *Longest time without a payout* also counts the wait before the first one and the time left
  at the end.
- Below it: the share paid within 7, 14, 30 and 60 days, how many accounts the starts lost, the same by year, and every start, the worst first.

**Starts near the end of the data** cannot have their whole time. Those with at least 90 days left still count and run to the end; the chart has a
dashed line where they begin. Their waits, their money a month and the worst of their losses are in the figures. The averages of what adds up
over a year, such as money and lost accounts, come from the starts that had it whole. The buttons above the figures show one year alone.

Waits, payouts and lost accounts need a script that [keeps the books of its accounts itself](scripts.md#prop-accounts-keep-the-books-yourself).
Of any other script only the trades are counted. Accounts begin as the script's inputs say, funded or with an evaluation.
The starts overlap, so the same good and bad weeks are met by many of them. The last run is kept in `userdata/starts_<session>.json` until the
test changes.

## Prop evals

Buys evaluations one after the other with the trades of a strategy session, one account at a time. An evaluation is passed or fails; a
passed one becomes a funded account that asks for payouts; when that is lost or moves to live, the next evaluation is bought on the next
trading day. The page needs at least 20 closed trades and has a plan of its own, apart from the one of *Prop payouts*.

**The plan.** Pick a ready one at the top: MyFundedFutures Signature 5K, 10K or 20K, or Pro 50K. Every number can be changed at the end of
the page. The rules and promo prices were read on 22 December 2026: check the firm's page before you buy. *Best day at most* 100% means that
there is no rule on the best day. *Nothing more is traded once it is passed* ends an evaluation at the moment the target is reached.
Payouts of the Signature plans take everything above the starting balance; choose *The smallest* if you would rather leave money in.

**What the figures mean.** All days are calendar days, and the same day counts as 0.

| Figure | Meaning |
|---|---|
| **Money a month on one account** | payouts after the split, less the price of every evaluation, divided by all months of the calendar from the first day to the last, the empty ones too |
| **Longest from passed to first payout** | the longest wait among the passed accounts that got a payout |
| **Longest wait with those never paid** | the same with the passed accounts that never got one: they count until they were lost, or until the test ends |
| **Evaluations passed** | of those that ended; one that is still running at the end is left out |
| **Days to pass** | from the day it was bought, which is the first day it could trade |
| **Passed within 14 days** | of all evaluations, not only of the passed ones. An account that is still open and has not had 14 days yet is left out |
| **Paid within 14 days of passing** | of all passed accounts, in the same way |
| **Months in plus** | months whose payouts were more than the evaluations bought in them |

Below follow the weeks, the three waits side by side, every month, and every account with its dates, the newest first.

**Week by week.** The goal of a week: an evaluation is passed and that same account is paid in it. A week is Monday to Friday by trading day
(which begins at 18:00 New York the evening before) and counts when it has at least one regular session with bars in the test, from the first bar
of the test to the last. A week without a session is left out of every figure and does not break a run of weeks. The first and the last week count
like the others, also when the test holds only a part of their days.

| Figure | Meaning |
|---|---|
| **Weeks with a pass and its payout** | weeks that reached the goal. Passed on Friday and paid on Monday counts for neither week |
| **Longest run of weeks without a payout** | weeks one after the other without any payout, also at the beginning and at the end of the test |
| **Weeks with any payout** | also of an account that was passed in an earlier week |
| **Weeks in plus** | weeks whose payouts were more than the evaluations bought in them, with the worst and the best |
| **Evaluations a week** | bought in the middle case, and the most |

The calendar has one mark a week and a row a year: full when the goal was reached, a frame when an account was only passed, a half on grey when there
was only a payout, a half in a frame when one account was passed and another one paid, grey for neither, a dot for no session. Point at a mark for its week. Under it stand the weeks that missed the goal and what was missing.

**The script's own accounts.** A script can [keep the books of its accounts itself](scripts.md#prop-accounts-keep-the-books-yourself). Every figure
then comes from the accounts it reported, over the whole test, and the page says so. The plan is only used for the price of an evaluation where the
script gave none, your share of a payout, and the check: the books are held against the trades, minute by minute. The page tells, with number and
first day, when

- an account counted as passed was below the target, or had fewer trading days or a better best day than the plan allows;
- a payout was more than the account had, also with the loss of a trade that was open then, under the smallest one, sooner than allowed, or past
  the most that is paid out;
- an account moved to live with more or fewer payouts than the plan asks for;
- the loss limit was touched, open losses included, and the account went on;
- there were more contracts than allowed, or long and short at once;
- a trade was not inside of one account: opened without one, or still open when its account was over.

Nothing that is wrong changes a figure: correct the script. The books are saved with the trades of the session.

What the check cannot see: the bar in which a trade closes, because nothing says whether its low or high came before the exit or after it. A trade that
opens and closes within one bar is only checked by its result. In the minute a trade opens its loss counts no further than its stop. The night is looked
at also when the chart shows regular hours only: the firm looks at every hour. Calls of `accounts.*` that were left out because they made no sense are
told on the page as well, since a payout or a lost account may be missing from the books then.

**The strategy itself begun on random days.** *Run the strategy* runs the script fresh from random trading days of the test, each start with
a new evaluation, for three months to two years. *And go on with the next one* buys the next evaluation whenever an account has ended;
without it only the first account of each start counts, and its money is spread over its own life (at least a month). With it the weeks are
counted too: the share that reached the goal and the longest run without a payout, from the worst 5% of the starts to the best. Only whole weeks count
there: the one a start begins in and the one it ends in are left out when it had only a part of their days. This is the figure to
trust more: the table above is one path only, and another first day would have given another.

**A script that keeps the books of an account itself but does not report them** has the numbers of the plan as inputs, and those win: such
fields are grey here. Turn its input *Every account starts funded* off before you test it, or its trades are not sized for an evaluation; the runs from random days
turn it off by themselves. If the script has no input for the trading days and the best day, the page says so, because its own books may
then ask for more than the plan. Inputs whose titles begin with *Evaluation: trading days*, *Evaluation: best day*, *Evaluation: most
contracts* and *Evaluation: price* are read.

*Compare...* puts these figures next to another test. Press it on both sessions once, so that both are kept.

## Shipped strategies

| File | What |
|---|---|
| [flow_delta_absorption.cpp](../scripts/flow_delta_absorption.cpp) | a short example of reading order flow; not meant to make money |
| [strategy_example.cpp](../scripts/strategy_example.cpp) | pullbacks in a trend, with every step explained: the place to start |
| [strategy_orb.cpp](../scripts/strategy_orb.cpp) | opening range breakout |
| [strategy_ema_cross.cpp](../scripts/strategy_ema_cross.cpp) | crossing averages with a fixed stop and target |
