---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# slab()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:122)

```cpp
// Where abs(o + t d) <= h.
Set slab(double o, double d, double h) {
  Set s;
  if (d == 0.0) {
    s = std::abs(o) <= h ? all() : Set{};
    s.sure = std::abs(std::abs(o) - h) > kClose * (1.0 + h);
    return s;
  }
  const double t0 = (-h - o) / d;
  const double t1 = (h - o) / d;
  s.add(std::min(t0, t1), std::max(t0, t1));
  return s;
}
```
<!-- context:end -->

## Connections
- [[Set]] - `references` [EXTRACTED]
- [[piece_spans()]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249