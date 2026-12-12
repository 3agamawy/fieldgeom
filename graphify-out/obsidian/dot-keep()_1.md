---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L151"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .keep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:151](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:151)

```cpp
  // The placements of an earlier compile keep their numbers: new ones are numbered after them.
  void keep(std::span<const InstanceInfo> placements) {
    for (const InstanceInfo& known : placements) instance_of(known.path);
  }
```
<!-- context:end -->

## Connections
- [[dot-instance_of()]] - `calls` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[span_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27