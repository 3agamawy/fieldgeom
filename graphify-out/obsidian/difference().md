---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# difference()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:25)

```cpp
// a - b. Where the difference of the two numbers is itself a float64 number, it is that number
// and nothing wider: a move at one height then has a height of exactly 0, and is known to be
// level. The second line is the part of a - b that the first one rounded away.
Interval difference(double a, double b) {
  const double s = a - b;
  const double v = s - a;
  const double lost = (a - (s - v)) - (b + v);
  return (lost == 0.0 && std::isfinite(s)) ? Interval(s) : Interval(a) - Interval(b);
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[Sweptmake()]] - `calls` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40