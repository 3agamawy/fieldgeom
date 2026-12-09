---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L499"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .stand()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::stand` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:499](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:499)

```text
  // The others keep the bricks. This one knows where they stand.
  bool stand(std::vector<std::shared_ptr<BrickEngine>> solids, std::span<const Place> places) {
    std::vector<Placed> all;
    for (const Place& p : places) {
      const auto* from = p.solid < solids.size() ? static_cast<Engine*>(solids[p.solid].get()) : nullptr;
      if (from == nullptr || from->device_ != device_ || from->places_ != 1) {
        run_.fail("a place without a solid of this card");
        return false;
      }
      freeform_ = freeform_ || from->freeform_;
      all.push_back(brep::brick::placed(from->view_, p.at, p.box));
    }
    if (all.empty()) {
      run_.fail("there is no solid");
      return false;
    }
    if (all.size() == 1 && all[0].still != 0) {
      alone_ = true;
      view_ = all[0].view;
    }
    solids_ = std::move(solids);
    return ready(all);
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_6]] - `calls` [INFERRED]
- [[dot-ready()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[BrickEnginejoin()_1]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Place_10]] - `references` [EXTRACTED]
- [[shared_ptr_34]] - `references` [EXTRACTED]
- [[span_2]] - `references` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131