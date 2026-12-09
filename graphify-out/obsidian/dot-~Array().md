---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .~Array()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::~Array` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:65)

```text
    ~Array() { run_->give_back(data_, room_ * sizeof(T)); }
```
<!-- context:end -->

## Connections
- [[dot-give_back()_1]] - `calls` [INFERRED]
- [[Array]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131