---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 69"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# BrickEngine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:49)

```cpp
class BrickEngine {
 public:
  // Takes over bricks that the processor has built. `device` is below devices(). `limit`: the
  // bytes the engine may take on the card, for everything it keeps there, or kNoLimit.
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why,
                                             int device = 0, std::size_t limit = kNoLimit);
  // Builds them on the card, from brep::brick_tables(). The bits are those of brep::build_bricks().
  static std::unique_ptr<BrickEngine> build(const brep::brick::Tables& tables, double& seconds,
                                            std::string& why, int device = 0,
                                            std::size_t limit = kNoLimit);
  // Several solids on one card, answered as one (brep/brick_scene.h). Answer::solid and
  // Score::solid are then numbers of places.
  static std::unique_ptr<BrickEngine> join(std::vector<std::shared_ptr<BrickEngine>> solids,
                                           std::span<const Place> places, std::string& why);
  // No solids: for designs alone.
  static std::unique_ptr<BrickEngine> empty(std::string& why, int device = 0);
  virtual ~BrickEngine() = default;
  virtual std::string device() const = 0;
  // The bytes it takes on the card now.
  virtual std::size_t bytes() const = 0;
  // In place of its bricks, another part of the same bricks (brep::split_bricks()). The tables
  // stay. Only for an engine of one solid where it was read, made by create().
  virtual bool swap(const brep::Bricks& part, std::string& why) = 0;
  // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
  virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
                        BrickTimes& times, std::string& why) = 0;
  // As brep::score, for the poses that `take` hands out. Only the scores come back.
  virtual bool score(std::span<const brep::brick::Ball> body, const brep::brick::Poses& poses,
                     float tolerance, const TakePoses& take, std::span<brep::brick::Score> runs,
                     std::vector<brep::brick::Open>& open, std::string& why) = 0;
  // Copies poses to the card, where they stay: while score() is given the same span it does not
  // copy them again. Poses that were changed have to be kept again.
  virtual bool keep(std::span<const brep::brick::Pose> poses, std::string& why) = 0;
  // Designs by their formulas, in place of those before. They are only copied, so thousands of
  // versions take milliseconds. From then on score() holds every pose against its Pose::design too,
  // beside the solids, which stay as they are.
  virtual bool designs(std::span<const prim::formula::View> designs, std::string& why) = 0;
  virtual std::size_t designs() const = 0;
  // As prim::formula::evaluate, for one of the designs.
  virtual bool evaluate(std::uint32_t design, std::span<const Vec3> points,
                        std::span<prim::formula::Answer> out, BrickTimes& times,
                        std::string& why) = 0;
  // The bricks, back from the card. Bricks::set is left alone. Not for joined solids.
  virtual bool copy(brep::Bricks& out, std::string& why) = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-build()_2]] - `method` [EXTRACTED]
- [[dot-bytes()_1]] - `method` [EXTRACTED]
- [[dot-copy()]] - `method` [EXTRACTED]
- [[dot-create()_3]] - `method` [EXTRACTED]
- [[dot-designs()]] - `method` [EXTRACTED]
- [[dot-device()]] - `method` [EXTRACTED]
- [[dot-empty()]] - `method` [EXTRACTED]
- [[dot-evaluate()_1]] - `method` [EXTRACTED]
- [[dot-join()]] - `method` [EXTRACTED]
- [[dot-keep()]] - `method` [EXTRACTED]
- [[dot-score()]] - `method` [EXTRACTED]
- [[dot-stand()]] - `references` [EXTRACTED]
- [[dot-swap()]] - `method` [EXTRACTED]
- [[dot-~BrickEngine()]] - `method` [EXTRACTED]
- [[BrickEnginebuild()_1]] - `method` [EXTRACTED]
- [[BrickEnginebuild()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `method` [EXTRACTED]
- [[BrickEngineempty()]] - `method` [EXTRACTED]
- [[BrickEngineempty()_1]] - `method` [EXTRACTED]
- [[BrickEnginejoin()]] - `method` [EXTRACTED]
- [[BrickEnginejoin()_1]] - `method` [EXTRACTED]
- [[Engine]] - `inherits` [EXTRACTED]
- [[FormulaCard]] - `references` [EXTRACTED]
- [[Simulator]] - `references` [EXTRACTED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]
- [[check()_4]] - `references` [EXTRACTED]
- [[compare()_4]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[load()_3]] - `references` [EXTRACTED]
- [[on_gpu()]] - `references` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]
- [[steady()_1]] - `references` [EXTRACTED]
- [[versions()]] - `references` [EXTRACTED]
- [[whole()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69