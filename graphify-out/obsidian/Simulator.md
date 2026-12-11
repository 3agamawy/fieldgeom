---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# Simulator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator` · [src/api/simulator.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:22)

```cpp
class Simulator {
 public:
  explicit Simulator(bool gpu) : gpu_(gpu) {}
  // False with `why`: it cannot be done. False without: it was cancelled.
  bool run(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
           std::string& why);

 private:
  // A solid that is ready.
  struct Solid {
    std::shared_ptr<const brep::FaceSet> set;
    std::shared_ptr<const brep::Bricks> bricks;            // on the processor,
    std::vector<std::shared_ptr<gpu::BrickEngine>> cards;  // or on every card
    double slack = 0.0;
  };
  // One that stands somewhere.
  struct Stands {
    std::shared_ptr<const compile::Program> program;
    std::uint32_t leaf = 0;
    std::uint32_t what = 0;
    const brep::FaceSet* set = nullptr;
    Frame3 at;
  };

  bool simulate(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
                std::string& why);
  bool place(const Scene& scene, const Frame3& at, std::uint32_t what, std::vector<Stands>& all,
             std::string& why) const;
  bool prepare(const std::vector<Stands>& all, unsigned threads, JobContext& job,
               SimulationResult& out, std::string& why);

  bool lose() {
    lost_ = true;
    return false;
  }

  std::mutex mutex_;
  bool gpu_;
  bool lost_ = false;  // a card failed
  std::map<const brep::FaceSet*, Solid> solids_;
  std::vector<Stands> standing_;
  std::vector<std::unique_ptr<gpu::BrickEngine>> cards_;  // each with everything that stands
  std::shared_ptr<const Motions> motions_;                // looked over, and kept on every card
};
```
<!-- context:end -->

## Connections
- [[dot-Simulator()]] - `method` [EXTRACTED]
- [[dot-lose()]] - `method` [EXTRACTED]
- [[dot-place()]] - `method` [EXTRACTED]
- [[dot-prepare()]] - `method` [EXTRACTED]
- [[dot-run()_1]] - `method` [EXTRACTED]
- [[dot-simulate()_1]] - `method` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[Motions_2]] - `references` [EXTRACTED]
- [[Motions_3]] - `references` [EXTRACTED]
- [[Solid_1]] - `contains` [EXTRACTED]
- [[Stands]] - `contains` [EXTRACTED]
- [[cards_]] - `defines` [EXTRACTED]
- [[gpu_]] - `defines` [EXTRACTED]
- [[lost_]] - `defines` [EXTRACTED]
- [[map_3]] - `references` [EXTRACTED]
- [[map_4]] - `references` [EXTRACTED]
- [[motions_]] - `defines` [EXTRACTED]
- [[mutex_1]] - `references` [EXTRACTED]
- [[mutex_]] - `defines` [EXTRACTED]
- [[shared_ptr_6]] - `references` [EXTRACTED]
- [[simulator.h]] - `contains` [EXTRACTED]
- [[simulator.h_1]] - `contains` [EXTRACTED]
- [[solids_]] - `defines` [EXTRACTED]
- [[standing_]] - `defines` [EXTRACTED]
- [[unique_ptr_2]] - `references` [EXTRACTED]
- [[vector_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137