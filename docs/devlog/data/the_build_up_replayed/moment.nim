## A minute of the history as a day and an hour, for the page and for its script.

const days = ["23", "24", "25", "26", "27", "28", "29", "30", "31"]    ## of December 2026; the history starts on the 23rd

func clock*(minute, startOfDay: int): string =
  ## The day and the hour of a minute, in UTC. `startOfDay` is the minute of its day at which the history starts.
  let m = minute + startOfDay
  func two(x: int): string = (if x < 10: "0" else: "") & $x
  days[min(m div 1440, days.high)] & " December, " & two(m mod 1440 div 60) & ":" & two(m mod 60)
