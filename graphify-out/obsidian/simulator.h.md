---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# simulator.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/simulator.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h) · 67 lines

Recent commits:

- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Runs the simulations of an engine, one after the other, and keeps what the next one can use.
```

> [!abstract]- Full source (67 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Runs the simulations of an engine, one after the other, and keeps what the next one can use.
> #pragma once
>
> #include <map>
> #include <memory>
> #include <mutex>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/simulate.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::api {
>
> // The leaf's own frame in the world. False: it is scaled.
> bool frame_of(const compile::Placement& place, Frame3& out);
>
> class Simulator {
>  public:
>   explicit Simulator(bool gpu) : gpu_(gpu) {}
>   // False with `why`: it cannot be done. False without: it was cancelled.
>   bool run(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
>            std::string& why);
>
>  private:
>   // A solid that is ready.
>   struct Solid {
>     std::shared_ptr<const brep::FaceSet> set;
>     std::shared_ptr<const brep::Bricks> bricks;            // on the processor,
>     std::vector<std::shared_ptr<gpu::BrickEngine>> cards;  // or on every card
>     double slack = 0.0;
>   };
>   // One that stands somewhere.
>   struct Stands {
>     std::shared_ptr<const compile::Program> program;
>     std::uint32_t leaf = 0;
>     std::uint32_t what = 0;
>     const brep::FaceSet* set = nullptr;
>     Frame3 at;
>   };
>
>   bool simulate(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
>                 std::string& why);
>   bool place(const Scene& scene, const Frame3& at, std::uint32_t what, std::vector<Stands>& all,
>              std::string& why) const;
>   bool prepare(const std::vector<Stands>& all, unsigned threads, JobContext& job,
>                SimulationResult& out, std::string& why);
>
>   bool lose() {
>     lost_ = true;
>     return false;
>   }
>
>   std::mutex mutex_;
>   bool gpu_;
>   bool lost_ = false;  // a card failed
>   std::map<const brep::FaceSet*, Solid> solids_;
>   std::vector<Stands> standing_;
>   std::vector<std::unique_ptr<gpu::BrickEngine>> cards_;  // each with everything that stands
>   std::shared_ptr<const Motions> motions_;                // looked over, and kept on every card
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[Simulator]] - `contains` [EXTRACTED]
- [[apisimulate.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[map_13]] - `imports` [EXTRACTED]
- [[memory_6]] - `imports` [EXTRACTED]
- [[mutex_15]] - `imports` [EXTRACTED]
- [[simulator.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284