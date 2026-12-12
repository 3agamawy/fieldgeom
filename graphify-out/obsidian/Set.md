---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Set

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:17)

```cpp
// Stretches of the ray's parameter, in increasing order, that do not touch each other.
struct Set {
  int n = 0;
  double a[kMost];
  double b[kMost];
  bool sure = true;

  void add(double from, double to) {
    if (!(from < to)) return;
    if (n > 0 && from <= b[n - 1]) {
      b[n - 1] = std::max(b[n - 1], to);
      return;
    }
    if (n == kMost) {
      sure = false;
      return;
    }
    a[n] = from;
    b[n] = to;
    ++n;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_8]] - `method` [EXTRACTED]
- [[a_4]] - `defines` [EXTRACTED]
- [[all()_1]] - `references` [EXTRACTED]
- [[b_4]] - `defines` [EXTRACTED]
- [[complement()]] - `references` [EXTRACTED]
- [[intersect()]] - `references` [EXTRACTED]
- [[n_4]] - `defines` [EXTRACTED]
- [[piece_spans()]] - `references` [EXTRACTED]
- [[quadratic()]] - `references` [EXTRACTED]
- [[slab()]] - `references` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]
- [[sure]] - `defines` [EXTRACTED]
- [[unite()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249