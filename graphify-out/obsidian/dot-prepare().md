---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 309"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_309
---

# .prepare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::prepare` · in [[simulator.h]] · [src/api/simulator.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:50)

```cpp
  bool prepare(const std::vector<Stands>& all, unsigned threads, JobContext& job,
               SimulationResult& out, std::string& why);
```

Defined at [src/api/simulator.cpp:104](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:104):

```cpp
// Every solid that is not ready yet, and then all of them in their places.
bool Simulator::prepare(const std::vector<Stands>& all, unsigned threads, JobContext& job,
                        SimulationResult& out, std::string& why) {
  const int devices = out.devices;
  const bool same =
      (devices == 0 || !cards_.empty()) &&
      std::equal(all.begin(), all.end(), standing_.begin(), standing_.end(),
                 [](const Stands& a, const Stands& b) { return a.set == b.set && a.at == b.at; });
  out.solids = all.size();
  if (same) {
    standing_ = all;
    return true;
  }
  cards_.clear();  // the room first
  motions_ = nullptr;
  standing_.clear();
  std::map<const brep::FaceSet*, Solid> still;
  for (const Stands& s : all) {
    const auto found = solids_.find(s.set);
    if (found != solids_.end()) still.insert(solids_.extract(found));
  }
  solids_ = std::move(still);
  brep::BrickOptions options = brep::motion_options();
  options.threads = threads;
  options.cells = kMostCells;
  for (std::size_t k = 0; k < all.size(); ++k) {
    if (solids_.contains(all[k].set)) continue;
    if (job.cancelled()) return false;
    job.report("preparing the solids",
               0.2 * static_cast<double>(k) / static_cast<double>(all.size()));
    Solid solid;
    solid.set = all[k].program->face_sets[all[k].program->leaves[all[k].leaf].resource];
    if (devices == 0) {
      solid.bricks = brep::build_bricks(solid.set, options);
      if (solid.bricks != nullptr) solid.slack = solid.bricks->slack;
    } else if (const auto tables = brep::brick_tables(*solid.set, options)) {
      solid.slack = tables->plan.slack;
      for (int d = 0; d < devices; ++d) {
        double seconds = 0.0;
        solid.cards.push_back(gpu::BrickEngine::build(*tables, seconds, why, d));
        if (solid.cards.back() == nullptr) return lose();
      }
    }
    if (solid.bricks == nullptr && solid.cards.empty()) {
      why = "a solid is not closed, or has a face without a box";
      return false;
    }
    ++out.prepared;
    solids_.emplace(all[k].set, std::move(solid));
  }
  for (int d = 0; d < devices; ++d) {
    std::vector<std::shared_ptr<gpu::BrickEngine>> solids;
    std::vector<gpu::Place> places;
    std::map<const brep::FaceSet*, std::uint32_t> number;
    for (const Stands& s : all) {
      const auto [at, fresh] = number.emplace(s.set, static_cast<std::uint32_t>(solids.size()));
      if (fresh) solids.push_back(solids_.at(s.set).cards[static_cast<std::size_t>(d)]);
      places.push_back({at->second, s.at, s.set->info().bounds});
    }
    cards_.push_back(all.empty() ? gpu::BrickEngine::empty(why, d)
                                 : gpu::BrickEngine::join(std::move(solids), places, why));
    if (cards_.back() == nullptr) {
      return lose();
    }
  }
  standing_ = all;
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-lose()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_81]] - `references` [EXTRACTED]
- [[vector_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_309