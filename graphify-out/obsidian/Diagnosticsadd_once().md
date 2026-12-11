---
source_file: "src/core/diagnostic.cpp"
type: "code"
community: "Community 169"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# Diagnostics::add_once()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::add_once` · in [[diagnostic.cpp]] · [src/core/diagnostic.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/diagnostic.cpp:44)

```cpp
void Diagnostics::add_once(Severity severity, std::string_view code, SourceRef where,
                           std::uint32_t line, std::string message, std::string effect) {
  const auto it = counts_.find(code);
  if (it == counts_.end()) {
    add(severity, code, where, line, std::move(message), std::move(effect));
    return;
  }
  ++totals_[static_cast<int>(severity)];
  ++it->second.total;
}
```
<!-- context:end -->

## Connections
- [[dot-add()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `method` [EXTRACTED]
- [[Severity]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[diagnostic.cpp]] - `contains` [EXTRACTED]
- [[string_33]] - `references` [EXTRACTED]
- [[string_view_10]] - `references` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169