---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 150"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# Version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.cpp]] · [src/api/simulator.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:32)

```cpp
// A version of the part, ready for the card.
struct Version {
  std::shared_ptr<const compile::Program> program;
  compile::Formula formula;
  std::string why;
};
```
<!-- context:end -->

## Connections
- [[Formula_4]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[formula_5]] - `defines` [EXTRACTED]
- [[make_version()]] - `references` [EXTRACTED]
- [[program_4]] - `defines` [EXTRACTED]
- [[shared_ptr_12]] - `references` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_105]] - `references` [EXTRACTED]
- [[why_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150