---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 65"
location: "L1149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_65
---

# BrickEngine::join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::join` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1149](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1149)

```text
std::unique_ptr<BrickEngine> BrickEngine::join(std::vector<std::shared_ptr<BrickEngine>> solids,
                                               std::span<const Place> places, std::string& why) {
  if (solids.empty() || solids[0] == nullptr) {
    why = "there is no solid";
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(static_cast<Engine*>(solids[0].get())->card());
  const bool good = engine->stand(std::move(solids), places);
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-stand()]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Place_9]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[shared_ptr_30]] - `references` [EXTRACTED]
- [[span_29]] - `references` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]
- [[unique_ptr_15]] - `references` [EXTRACTED]
- [[vector_110]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_65