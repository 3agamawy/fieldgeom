---
source_file: "src/core/diagnostic.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Diagnostics::add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::add` · in [[diagnostic.cpp]] · [src/core/diagnostic.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/diagnostic.cpp:21)

```cpp
void Diagnostics::add(Diagnostic d) {
  ++totals_[static_cast<int>(d.severity)];
  auto it = counts_.find(d.code);
  if (it == counts_.end()) it = counts_.emplace(d.code, Counts{}).first;
  ++it->second.total;
  if (it->second.kept >= max_per_code_) return;
  ++it->second.kept;
  items_.push_back(std::move(d));
}
```
<!-- context:end -->

## Connections
- [[dot-add()]] - `calls` [EXTRACTED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Diagnostics]] - `method` [EXTRACTED]
- [[Severity]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[diagnostic.cpp]] - `contains` [EXTRACTED]
- [[string_28]] - `references` [EXTRACTED]
- [[string_view_16]] - `references` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity