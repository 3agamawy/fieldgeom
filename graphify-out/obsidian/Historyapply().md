---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 250"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_250
---

# History::apply()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::apply` · in [[history.cpp]] · [src/graph/history.cpp:170](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:170)

```cpp
bool History::apply(std::span<const Command> commands, std::string_view label, Diagnostics& found) {
  Shape next = head();
  if (!graph::apply(next, commands, found)) {
    return false;
  }
  revisions_.resize(at_ + 1);
  labels_.resize(at_ + 1);
  revisions_.push_back(std::move(next));
  labels_.emplace_back(label);
  ++at_;
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-head()]] - `calls` [EXTRACTED]
- [[Command]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[History]] - `method` [EXTRACTED]
- [[apply()]] - `calls` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]
- [[string_view_15]] - `references` [EXTRACTED]
- [[type_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_250