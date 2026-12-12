---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# Stock::parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::parts` · in [[stock.cpp]] · [src/process/stock.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:97)

```cpp
std::vector<Stock::Cut> Stock::parts(std::uint64_t state, bool sweeps) const {
  std::vector<Cut> out;
  for (const Cut& c : cuts_) {
    if (c.first > state) break;
    const std::uint64_t done =
        std::min<std::uint64_t>(c.swept->moves().size(), state - c.first + 1);
    Cut part = c;
    if (done != c.swept->moves().size()) part.swept = c.swept->first(done);
    if (every_move_) part.swept = part.swept->asking_every_move();
    const bool known = std::any_of(out.begin(), out.end(),
                                   [&](const Cut& k) { return k.swept->id() == part.swept->id(); });
    if (!sweeps || !known) out.push_back(std::move(part));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-id()_2]] - `calls` [INFERRED]
- [[Cut_2]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[Swept]] - `references` [INFERRED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123