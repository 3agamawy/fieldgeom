---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# Stock::probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::probe` · in [[stock.cpp]] · [src/process/stock.cpp:148](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:148)

```cpp
std::vector<StockSample> Stock::probe(std::span<const Placed> points, std::uint64_t state) const {
  const FramedField f = field(state);
  std::vector<eval::Sample> samples(points.size());
  if (f.program == nullptr || process::probe(frames_, f, points, samples, Mixing::Move)) {
    return {};
  }
  std::vector<StockSample> out(points.size());
  for (std::size_t i = 0; i < points.size(); ++i) {
    out[i] = {samples[i], state, claim_of(samples[i])};
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-field()]] - `calls` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[StockSample]] - `references` [EXTRACTED]
- [[claim_of()]] - `calls` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[span_5]] - `references` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123