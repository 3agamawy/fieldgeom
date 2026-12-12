---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# is_below()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock.cpp]] · [src/process/stock.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:53)

```cpp
Answer is_below(const eval::Sample& s, double limit) {
  if (s.status == eval::Status::Certified) {
    if (s.value + s.error_bound < limit) return Answer::Yes;
    if (s.value - s.error_bound >= limit) return Answer::No;
    return Answer::CannotSay;
  }
  if (s.status == eval::Status::BoundOnly) {
    if (s.value < 0.0 && s.value + s.error_bound < limit) return Answer::Yes;
    if (s.value > 0.0 && s.value - s.error_bound >= limit) return Answer::No;
  }
  return Answer::CannotSay;
}
```
<!-- context:end -->

## Connections
- [[31. Stock state, and what an answer may claim]] - `references` [INFERRED]
- [[Answer_5]] - `references` [EXTRACTED]
- [[Sample_8]] - `references` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123