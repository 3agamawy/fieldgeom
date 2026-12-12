---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# claim_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock.cpp]] · [src/process/stock.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:26)

```cpp
Claim claim_of(const eval::Sample& s) {
  switch (s.status) {
    case eval::Status::Certified:
      return Claim::Exact;
    case eval::Status::BoundOnly:
      return Claim::AtLeast;
    case eval::Status::Unknown:
      break;
  }
  return Claim::CannotSay;
}
```
<!-- context:end -->

## Connections
- [[31. Stock state, and what an answer may claim]] - `references` [INFERRED]
- [[Claim]] - `references` [EXTRACTED]
- [[Sample_8]] - `references` [EXTRACTED]
- [[Stockprobe()]] - `calls` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123