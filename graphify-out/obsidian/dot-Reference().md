---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L328"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# .Reference()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:328](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:328)

```cpp
  Reference(std::shared_ptr<const Program> program, unsigned threads)
      : program_(std::move(program)), threads_(std::max(1U, threads)) {}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Reference]] - `method` [EXTRACTED]
- [[shared_ptr_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51