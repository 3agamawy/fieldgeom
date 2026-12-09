---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 308"
location: "L386"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_308
---

# .~Memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:386](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:386)

```text
  ~Memory() {
    for (void* m : all) {
      cudaFree(m);
    }
  }
```
<!-- context:end -->

## Connections
- [[Memory_2]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_308