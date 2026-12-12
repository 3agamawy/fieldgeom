---
source_file: "src/eval/budget.cpp"
type: "code"
community: "Community 201"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# in_words()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.cpp]] · [src/eval/budget.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/budget.cpp:17)

```cpp
std::string in_words(const Sample& s) {
  return std::to_string(s.value) + " give or take " + std::to_string(s.error_bound) + " (" +
         to_string(s.status) + ")";
}
```
<!-- context:end -->

## Connections
- [[Sample_19]] - `references` [EXTRACTED]
- [[budget.cpp]] - `contains` [EXTRACTED]
- [[evaluate_within()]] - `calls` [EXTRACTED]
- [[string_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201