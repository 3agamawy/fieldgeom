---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 269"
location: "L548"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_269
---

# Sink

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Sink` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:548](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:548)

```cpp
struct Sink {
  float* to;  // null: only count
  std::uint32_t size;

  FG_HD void put(double v) {
    if (to != nullptr) {
      to[size] = static_cast<float>(v);
    }
    ++size;
  }
  FG_HD void put(const P<double>& v) {
    put(v.x);
    put(v.y);
    put(v.z);
  }
  FG_HD void set(std::uint32_t at, std::uint32_t w) {
    if (to != nullptr) {
      std::memcpy(to + at, &w, 4);
    }
  }
  FG_HD void put_word(std::uint32_t w) { set(size++, w); }
};
```
<!-- context:end -->

## Connections
- [[dot-put()_3]] - `method` [EXTRACTED]
- [[dot-put_word()]] - `method` [EXTRACTED]
- [[dot-set()_1]] - `method` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[size_6]] - `defines` [EXTRACTED]
- [[to_3]] - `defines` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_269