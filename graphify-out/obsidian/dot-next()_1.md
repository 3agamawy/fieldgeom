---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 30"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# .next()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Numbers::next` · in [[cut_support.h]] · [tests/cut_support.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:21)

```cpp
  std::uint64_t next() {
    std::uint64_t z = (state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
  }
```
<!-- context:end -->

## Connections
- [[Numbers]] - `method` [EXTRACTED]
- [[uint64_t_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30