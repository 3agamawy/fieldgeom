---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L980"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .none_again()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::none_again` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:980](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:980)

```text
  // An empty list with room for `most`.
  Again none_again(std::size_t most) {
    again_.resize(most);
    run_.put(again_count_, std::vector<unsigned>{0U, 0U});  // and for Looks
    return {again_.data(), again_count_.data()};
  }
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[Again]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[size_t_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132