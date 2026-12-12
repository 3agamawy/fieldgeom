---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:23)

```cpp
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
```
<!-- context:end -->

## Connections
- [[Set]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249