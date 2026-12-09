---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 345"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# brick_engine.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/gpu/brick_engine.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h) · 115 lines

Recent commits:

- 2026-12-09 · `a59d23999` · Take the bricks to the GPU a part of space at a time
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `793ac57d4` · Toolpaths can stay on the GPU, and a test of the GPU alone
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks of an imported solid on the graphics card (docs/ARCHITECTURE.md, sections 7.5 and 11).
// It runs the same kernel as brep::evaluate and gives the same bits. No CUDA header is needed to
// use it, and without the toolkit it still builds: create() then returns null and says why.
```

> [!abstract]- Full source (115 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The bricks of an imported solid on the graphics card (docs/ARCHITECTURE.md, sections 7.5 and 11).
> // It runs the same kernel as brep::evaluate and gives the same bits. No CUDA header is needed to
> // use it, and without the toolkit it still builds: create() then returns null and says why.
> #pragma once
>
> #include <cstddef>
> #include <functional>
> #include <memory>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/prim/formula.h"
>
> namespace fg::gpu {
>
> struct BrickTimes {
>   double kernel = 0.0;  // seconds on the card
>   double total = 0.0;   // seconds with both transfers
> };
>
> // Hands out the next poses to score: where they start and how many. False: there are none left.
> using TakePoses = std::function<bool(std::size_t& first, std::size_t& count)>;
>
> // How many graphics cards there are.
> int devices();
> // The bytes free on a card now. 0 when that cannot be told.
> std::size_t free_memory(int device = 0);
> // No limit on the bytes an engine may take on its card.
> inline constexpr std::size_t kNoLimit = ~std::size_t{0};
> // Did an engine fail because its card, or the bytes it was allowed, had no more room? Then a
> // smaller piece of work may still go.
> bool short_of_memory(const std::string& why);
>
> // Solid number `solid` of a list, in a place: `at` is its own frame in the world, `box` its box in
> // that frame. The same solid may stand in many places.
> struct Place {
>   std::uint32_t solid = 0;
>   Frame3 at;
>   Box3 box;
> };
>
> class BrickEngine {
>  public:
>   // Takes over bricks that the processor has built. `device` is below devices(). `limit`: the
>   // bytes the engine may take on the card, for everything it keeps there, or kNoLimit.
>   static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why,
>                                              int device = 0, std::size_t limit = kNoLimit);
>   // Builds them on the card, from brep::brick_tables(). The bits are those of brep::build_bricks().
>   static std::unique_ptr<BrickEngine> build(const brep::brick::Tables& tables, double& seconds,
>                                             std::string& why, int device = 0,
>                                             std::size_t limit = kNoLimit);
>   // Several solids on one card, answered as one (brep/brick_scene.h). Answer::solid and
>   // Score::solid are then numbers of places.
>   static std::unique_ptr<BrickEngine> join(std::vector<std::shared_ptr<BrickEngine>> solids,
>                                            std::span<const Place> places, std::string& why);
>   // No solids: for designs alone.
>   static std::unique_ptr<BrickEngine> empty(std::string& why, int device = 0);
>   virtual ~BrickEngine() = default;
>   virtual std::string device() const = 0;
>   // The bytes it takes on the card now.
>   virtual std::size_t bytes() const = 0;
>   // In place of its bricks, another part of the same bricks (brep::split_bricks()). The tables
>   // stay. Only for an engine of one solid where it was read, made by create().
>   virtual bool swap(const brep::Bricks& part, std::string& why) = 0;
>   // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
>   virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
>                         BrickTimes& times, std::string& why) = 0;
>   // As brep::score, for the poses that `take` hands out. Only the scores come back.
>   virtual bool score(std::span<const brep::brick::Ball> body, const brep::brick::Poses& poses,
>                      float tolerance, const TakePoses& take, std::span<brep::brick::Score> runs,
>                      std::vector<brep::brick::Open>& open, std::string& why) = 0;
>   // Copies poses to the card, where they stay: while score() is given the same span it does not
>   // copy them again. Poses that were changed have to be kept again.
>   virtual bool keep(std::span<const brep::brick::Pose> poses, std::string& why) = 0;
>   // Designs by their formulas, in place of those before. They are only copied, so thousands of
>   // versions take milliseconds. From then on score() holds every pose against its Pose::design too,
>   // beside the solids, which stay as they are.
>   virtual bool designs(std::span<const prim::formula::View> designs, std::string& why) = 0;
>   virtual std::size_t designs() const = 0;
>   // As prim::formula::evaluate, for one of the designs.
>   virtual bool evaluate(std::uint32_t design, std::span<const Vec3> points,
>                         std::span<prim::formula::Answer> out, BrickTimes& times,
>                         std::string& why) = 0;
>   // The bricks, back from the card. Bricks::set is left alone. Not for joined solids.
>   virtual bool copy(brep::Bricks& out, std::string& why) = 0;
> };
>
> struct ScoreReport {
>   std::size_t open = 0;   // poses with a ball that only the reference can answer
>   std::size_t asked = 0;  // those it was asked about, because they can change a score
>   double seconds = 0.0;   // in all
>   double settling = 0.0;  // of that, asking the reference
> };
>
> // Scores all poses on all engines at once: one for each card, each with the bricks of the same
> // solid or solids. A card that is done takes the next poses, so a faster one does more. The scores
> // do not depend on how many there are. `solids` are the solids themselves, for what is left over.
> // Every engine must hold the same designs, or none. False with an empty `why`: `go` stopped it.
> bool score(std::span<BrickEngine* const> engines, std::span<const brep::Stand> solids,
>            std::span<const brep::brick::Ball> body, const brep::brick::Poses& poses,
>            float tolerance, std::vector<brep::brick::Score>& runs, unsigned threads,
>            ScoreReport& report, std::string& why, const brep::brick::Go& go = {});
>
> // Memory the card reads and writes without a copy in between. Null when there is none.
> void* pinned(std::size_t bytes);
> void unpin(void* memory);
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `contains` [EXTRACTED]
- [[BrickTimes]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Place]] - `contains` [EXTRACTED]
- [[ScoreReport]] - `contains` [EXTRACTED]
- [[TakePoses]] - `contains` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[brick_engine.cu]] - `imports` [EXTRACTED]
- [[brick_engine_none.cpp]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[design_speed.cpp]] - `imports` [EXTRACTED]
- [[formula_17]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[score.cpp]] - `imports` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[simulator.h_1]] - `imports` [EXTRACTED]
- [[span_34]] - `imports` [EXTRACTED]
- [[speed_check.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_123]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345