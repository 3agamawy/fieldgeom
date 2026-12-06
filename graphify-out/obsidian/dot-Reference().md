---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 126"
location: "L249"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_126
---

# .Reference()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:249](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:249)

```cpp
  Reference(std::shared_ptr<const Program> program, unsigned threads)
      : program_(std::move(program)), threads_(std::max(1U, threads)) {}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Reference]] - `method` [EXTRACTED]
- [[shared_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_126