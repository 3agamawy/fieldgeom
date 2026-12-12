---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::set` · in [[document.cpp]] · [src/api/document.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:103)

```cpp
bool Document::set(std::span<const NewSize> sizes, std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  const std::shared_ptr<const Scene>& now = scenes_[history_.at()];
  if (now == nullptr || now->faces == nullptr) {
    why = "only a design has parameters";
    return false;
  }
  if (sizes.empty()) {
    why = "no parameter was named";
    return false;
  }
  std::shared_ptr<const Scene> next = changed(*now, sizes, why);
  if (next == nullptr) return false;
  // The same change as commands, so that the history holds it as one step.
  std::vector<graph::Command> commands;
  for (const NewSize& size : sizes) {
    for (const graph::Param& p : history_.head().graph.params()) {
      if (p.name == size.name) commands.push_back(graph::SetParam{p.id, size.value});
    }
  }
  Diagnostics found;
  std::string label = "set";
  for (const NewSize& size : sizes) label += " " + size.name;
  if (!history_.apply(commands, label, found)) {
    why = found.items().empty() ? "the change was refused" : found.items()[0].message;
    return false;
  }
  push(std::move(next), books_[history_.at() - 1]);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-at()_6]] - `calls` [INFERRED]
- [[dot-head()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-push()]] - `calls` [EXTRACTED]
- [[Document]] - `method` [EXTRACTED]
- [[History]] - `references` [INFERRED]
- [[NewSize]] - `references` [EXTRACTED]
- [[changed()]] - `calls` [INFERRED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[span_39]] - `references` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378