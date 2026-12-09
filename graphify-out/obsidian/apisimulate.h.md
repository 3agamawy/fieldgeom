---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# api/simulate.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/api/simulate.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h) · 101 lines

Recent commits:

- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Simulated motions of a tool around a part and what holds it (docs/OPEN_QUESTIONS.md, B15). Made
// for very many: the fixture and the motions stay on the graphics card from one call to the next,
// and one call tries many versions of a design. Every motion gets a score: how close the tool
// comes, where, and at how many places it cuts in.
```

> [!abstract]- Full source (101 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Simulated motions of a tool around a part and what holds it (docs/OPEN_QUESTIONS.md, B15). Made
> // for very many: the fixture and the motions stay on the graphics card from one call to the next,
> // and one call tries many versions of a design. Every motion gets a score: how close the tool
> // comes, where, and at how many places it cuts in.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::api {
>
> // What moves, and where to. Not changed once it was used: the engine knows it again by its address.
> struct Motions {
>   std::vector<brep::brick::Ball> body;   // the tool with its holder
>   std::vector<brep::brick::Pose> poses;  // Pose::run is the motion, Pose::design is 0
>   std::uint32_t runs = 0;                // how many motions
> };
>
> struct PlacedScene {
>   std::shared_ptr<const Scene> scene;
>   Frame3 at;  // its own frame in the world
> };
>
> struct Simulation {
>   // A design is held by its formula, an import by its faces. May be null.
>   std::shared_ptr<const Scene> part;
>   // The fixture, and whatever else stands there. It is the same for all versions of the part. A
>   // design here is held by its faces, so it needs them (Scene::exact).
>   std::vector<PlacedScene> around;
>   std::shared_ptr<const Motions> motions;
>   // Versions of a designed part: values for these parameters, one row after the other. With no
>   // names the part is taken as it is.
>   std::vector<std::string> sizes;
>   std::vector<double> values;
>   // A clearance below -tolerance counts as cutting in.
>   float tolerance = 0.01F;
>   // Holds a design by its faces, for one version only. They take up to a second to work out, but
>   // nothing is unsure, and for very many motions around a design of many shapes it is quicker.
>   bool by_faces = false;
> };
>
> struct MotionScore {
>   // The least clearance of a whole motion is certain to be between at_least and clearance + bound,
>   // the gaps of a file included. `clearance` is brick::kFar when no distance is known, and then
>   // at_least is all there is. `pose` counts in Motions::poses.
>   brep::brick::Score score;
>   std::uint32_t what = 0;  // what the tool is nearest to: 0 the part, 1 the first one of `around`
>   eval::PatchId patch;     // and which face of it
> };
>
> struct SimulationResult {
>   std::uint32_t versions = 0;
>   std::uint32_t runs = 0;
>   // All motions of the first version, then those of the next.
>   std::vector<MotionScore> scores;
>   // One for each version. Not empty: it cannot be built, and this is why. Its scores then say that
>   // nothing is known: at_least is -brick::kFar and every pose is unsure.
>   std::vector<std::string> problems;
>
>   std::string device;        // empty: the processor did it
>   std::string why;           // and why
>   int devices = 0;           // graphics cards that shared the work
>   std::size_t solids = 0;    // in `around`, and the part if it is held by its faces
>   std::size_t prepared = 0;  // of those, the ones that were not ready from the last call
>   bool copied = false;       // the motions had to go to the card
>   double preparing = 0.0;    // seconds for the solids
>   double building = 0.0;     // for the versions
>   double scoring = 0.0;      // for the motions
> };
>
> // A tool that turns about its z axis, as balls. The tip is at 0.
> struct BallNoseTool {
>   double radius = 3.0;
>   double length = 45.0;  // from the tip to the holder
>   double holder_radius = 12.0;
>   double holder_length = 60.0;
>   double miss = 0.1;         // how far the shank may stick out of its balls
>   double holder_miss = 1.0;  // the holder is taken up to about 1.5 times this too large
> };
> // The ball nose is exact. The balls of the shank lie inside it, so the true clearance can be
> // smaller than the one for the balls, by no more than `miss`. Few balls cannot fill the corners of
> // the holder, so its balls are larger than it: near the holder the true clearance is larger than
> // said, by no more than `larger`. The last balls reach into what holds the tool.
> struct ToolBalls {
>   std::vector<brep::brick::Ball> balls;  // empty: this is not a tool
>   std::uint32_t holder = 0;              // the first ball of the holder. Their count: there is none
>   double miss = 0.0;
>   double larger = 0.0;
> };
> ToolBalls balls(const BallNoseTool& tool);
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[BallNoseTool]] - `contains` [EXTRACTED]
- [[MotionScore]] - `contains` [EXTRACTED]
- [[Motions]] - `contains` [EXTRACTED]
- [[PlacedScene]] - `contains` [EXTRACTED]
- [[Simulation]] - `contains` [EXTRACTED]
- [[SimulationResult]] - `contains` [EXTRACTED]
- [[ToolBalls]] - `contains` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[memory_6]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284