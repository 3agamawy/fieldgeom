---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:46)

```text
  bool load(const brep::Bricks& b, std::string& why) {
    Check check;
    cudaDeviceProp device{};
    check(cudaGetDeviceProperties(&device, 0));
    name_ = device.name;
    copy(check, grid_, b.grid);
    copy(check, nodes_, b.nodes);
    copy(check, cells_, b.cells);
    copy(check, words_, b.words);
    check(cudaMalloc(&points_, kBatch * sizeof(Vec3)));
    check(cudaMalloc(&answers_, kBatch * sizeof(Answer)));
    view_ = b.view();
    view_.grid = grid_;
    view_.nodes = nodes_;
    view_.cells = cells_;
    view_.words = words_;
    why = check.ok() ? "" : cudaGetErrorString(check.first);
    return check.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-copy()]] - `calls` [EXTRACTED]
- [[BrickEnginecreate()]] - `calls` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190