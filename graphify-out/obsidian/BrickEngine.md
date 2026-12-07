---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 202"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# BrickEngine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:23)

```cpp
class BrickEngine {
 public:
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why);
  virtual ~BrickEngine() = default;
  virtual std::string device() const = 0;
  // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
  virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
                        BrickTimes& times, std::string& why) = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-create()_1]] - `method` [EXTRACTED]
- [[dot-device()]] - `method` [EXTRACTED]
- [[dot-evaluate()_1]] - `method` [EXTRACTED]
- [[dot-~BrickEngine()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `method` [EXTRACTED]
- [[Engine]] - `inherits` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202