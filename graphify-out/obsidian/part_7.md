---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Fixture Part Writers"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_impl.h]] · [src/step/reader_impl.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:88)

```cpp
    std::vector<std::uint32_t> reps;  // indices into reps_, in file order
    std::vector<Inst> products;       // the product definitions whose shape this is
    std::int32_t part = -1;
```
<!-- context:end -->

## Connections
- [[Group]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers