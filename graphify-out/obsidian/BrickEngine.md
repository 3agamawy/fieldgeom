---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 152"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# BrickEngine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:41)

```cpp
class BrickEngine {
 public:
  // Takes over bricks that the processor has built. `device` is below devices().
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why,
                                             int device = 0);
  // Builds them on the card, from brep::brick_tables(). The bits are those of brep::build_bricks().
  static std::unique_ptr<BrickEngine> build(const brep::brick::Tables& tables, double& seconds,
                                            std::string& why, int device = 0);
  // Several solids on one card, answered as one (brep/brick_scene.h). Answer::solid and
  // Score::solid are then numbers of places.
  static std::unique_ptr<BrickEngine> join(std::vector<std::shared_ptr<BrickEngine>> solids,
                                           std::span<const Place> places, std::string& why);
  virtual ~BrickEngine() = default;
  virtual std::string device() const = 0;
  // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
  virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
                        BrickTimes& times, std::string& why) = 0;
  // As brep::score, for the poses that `take` hands out. Only the scores come back.
  virtual bool score(std::span<const brep::brick::Ball> body,
                     std::span<const brep::brick::Pose> poses, float tolerance,
                     const TakePoses& take, std::span<brep::brick::Score> runs,
                     std::vector<brep::brick::Open>& open, std::string& why) = 0;
  // The bricks, back from the card. Bricks::set is left alone. Not for joined solids.
  virtual bool copy(brep::Bricks& out, std::string& why) = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-build()_1]] - `method` [EXTRACTED]
- [[dot-copy()]] - `method` [EXTRACTED]
- [[dot-create()_2]] - `method` [EXTRACTED]
- [[dot-device()]] - `method` [EXTRACTED]
- [[dot-evaluate()_1]] - `method` [EXTRACTED]
- [[dot-join()]] - `method` [EXTRACTED]
- [[dot-score()]] - `method` [EXTRACTED]
- [[dot-stand()]] - `references` [EXTRACTED]
- [[dot-~BrickEngine()]] - `method` [EXTRACTED]
- [[BrickEnginebuild()_1]] - `method` [EXTRACTED]
- [[BrickEnginebuild()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `method` [EXTRACTED]
- [[BrickEnginejoin()_1]] - `method` [EXTRACTED]
- [[BrickEnginejoin()]] - `method` [EXTRACTED]
- [[Engine]] - `inherits` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152