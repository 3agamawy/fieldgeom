---
source_file: "include/fieldgeom/gpu/interval_probe.h"
type: "code"
community: "Community 202"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# IntervalOp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::IntervalOp` · in [[interval_probe.h]] · [include/fieldgeom/gpu/interval_probe.h:15](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/interval_probe.h:15)

```cpp
enum class IntervalOp : std::uint32_t { Add = 0, Sub = 1, Mul = 2, Div = 3, Sqrt = 4 };
```
<!-- context:end -->

## Connections
- [[Add]] - `case_of` [EXTRACTED]
- [[Div]] - `case_of` [EXTRACTED]
- [[Mul]] - `case_of` [EXTRACTED]
- [[Sqrt]] - `case_of` [EXTRACTED]
- [[Sub]] - `case_of` [EXTRACTED]
- [[exact()]] - `references` [EXTRACTED]
- [[exact_high()]] - `references` [EXTRACTED]
- [[exact_low()]] - `references` [EXTRACTED]
- [[interval_probe()]] - `references` [EXTRACTED]
- [[interval_probe()_1]] - `references` [EXTRACTED]
- [[interval_probe.h]] - `contains` [EXTRACTED]
- [[name_of()]] - `references` [EXTRACTED]
- [[on_host()]] - `references` [EXTRACTED]
- [[operands()]] - `references` [EXTRACTED]
- [[probe()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202