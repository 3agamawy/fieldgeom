---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L320"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::stretch` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:320](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:320)

```text
  // Puts memory behind them, for `need` bytes: an eighth more than there was when there is room
  // for it, else just enough.
  void stretch(Range& r, std::size_t need) {
    if (!ok()) {
      return;
    }
    const auto more = [&](std::size_t bytes) {
      return (bytes - r.bytes + driver_.step - 1) / driver_.step * driver_.step;
    };
    const std::size_t least = more(need);
    if (add(r, std::max(least, more(r.bytes + r.bytes / 8)))) {
      return;
    }
    empty();
    if (least > room()) {
      fail(kUsedUp);
    } else if (!add(r, least)) {
      check(cudaErrorMemoryAllocation);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_16]] - `calls` [EXTRACTED]
- [[dot-check()]] - `calls` [EXTRACTED]
- [[dot-empty()_1]] - `calls` [EXTRACTED]
- [[dot-fail()_6]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-room()_4]] - `calls` [EXTRACTED]
- [[dot-stretch()_1]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[Range_1]] - `references` [EXTRACTED]
- [[size_t_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89