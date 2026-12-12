---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 309"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_309
---

# .simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::simulate` · in [[simulator.h]] · [src/api/simulator.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:46)

```cpp
  bool simulate(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
                std::string& why);
```

Defined at [src/api/simulator.cpp:187](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:187):

```cpp
bool Simulator::simulate(const Simulation& ask, unsigned threads, JobContext& job,
                         SimulationResult& out, std::string& why) {
  if (ask.motions == nullptr || ask.motions->poses.empty() || ask.motions->runs == 0) {
    why = "there are no motions";
    return false;
  }
  if (ask.part == nullptr && ask.around.empty()) {
    why = "there is nothing to move around";
    return false;
  }
  const bool design = ask.part != nullptr && ask.part->faces != nullptr && !ask.by_faces;
  const std::size_t width = ask.sizes.size();
  if (width == 0 ? !ask.values.empty() : (ask.values.empty() || ask.values.size() % width != 0)) {
    why = "the values are not whole rows, one for each version";
    return false;
  }
  if (width != 0 && !design) {
    why = "only a design that is held by its formula has versions";
    return false;
  }
  const std::size_t versions = width == 0 ? 1 : ask.values.size() / width;
  const Motions& motions = *ask.motions;
  if (versions * motions.runs >= brick::kNoPose ||
      versions * motions.poses.size() >= brick::kNoPose) {
    why = "too many poses for one call";
    return false;
  }
  out.versions = static_cast<std::uint32_t>(versions);
  out.runs = motions.runs;
  out.devices = gpu_ ? gpu::devices() : 0;
  if (out.devices == 0)
    out.why = gpu_ ? "there is no graphics card to use" : "it was not asked for";

  // What stands there.
  Clock::time_point start = Clock::now();
  std::vector<Stands> all;
  for (std::uint32_t k = 0; k < ask.around.size(); ++k) {
    if (ask.around[k].scene == nullptr) {
      why = "number " + std::to_string(k + 1) + " of what stands around the part is missing";
      return false;
    }
    if (!place(*ask.around[k].scene, ask.around[k].at, k + 1, all, why)) return false;
  }
  if (ask.part != nullptr && !design && !place(*ask.part, Frame3{}, 0, all, why)) return false;
  if (!prepare(all, threads, job, out, why)) return false;
  out.preparing = since(start);

  // The versions of the part.
  start = Clock::now();
  std::vector<Version> made(design ? versions : 0);
  std::atomic<std::size_t> next{0};
  const auto build = [&] {
    for (std::size_t i = next++; i < made.size() && !job.cancelled(); i = next++) {
      made[i] = make_version(ask, i);
    }
  };
  std::vector<std::thread> pool;
  for (std::size_t t = 1; t < std::min<std::size_t>(threads, 1 + made.size() / 8); ++t) {
    pool.emplace_back(build);
  }
  build();
  for (std::thread& t : pool) t.join();
  if (job.cancelled()) return false;
  out.problems.resize(versions);
  std::vector<std::uint32_t> good;  // the versions that can be built
  std::vector<prim::formula::View> views;
  for (std::uint32_t i = 0; i < versions; ++i) {
    if (design) out.problems[i] = made[i].why;
    if (!out.problems[i].empty()) continue;
    good.push_back(i);
    if (design) views.push_back(made[i].formula.view());
  }
  out.building = since(start);

  // The motions.
  start = Clock::now();
  brick::Score nothing;
  nothing.at_least = -brick::kFar;
  std::vector<std::uint32_t> places(motions.runs);  // of each motion
  std::vector<brick::Score> scores(good.size() * motions.runs);
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-lose()]] - `calls` [INFERRED]
- [[dot-place()]] - `calls` [INFERRED]
- [[dot-prepare()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[dot-run()_1]] - `calls` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[make_version()]] - `calls` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[since()_3]] - `calls` [EXTRACTED]
- [[string_86]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_309