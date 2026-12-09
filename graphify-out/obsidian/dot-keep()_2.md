---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L687"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .keep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::keep` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:687](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:687)

```text
  bool keep(std::span<const Pose> poses, std::string& why) override {
    use();
    kept_ = {};
    run_.put(kept_poses_, std::vector<Pose>(poses.begin(), poses.end()));
    why = run_.why();
    if (run_.ok()) {
      kept_ = poses;
    }
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-load()_3]] - `calls` [EXTRACTED]
- [[dot-make()_1]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-use()_6]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Engine]] - `method` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Tables_2]] - `references` [EXTRACTED]
- [[fine_of()]] - `calls` [INFERRED]
- [[span_3]] - `references` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131