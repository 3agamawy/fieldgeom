---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L242"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:242](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:242)

```cpp
// `frames`: twelve numbers for each scene around the part: its origin and its x, y and z axes.
FG_OUT void* fg_simulate(void* engine, void* part, void* const* around, const double* frames,
                         std::uint32_t around_count, void* motions, const char* names,
                         const double* values, std::uint64_t value_count, double tolerance,
                         int by_faces, char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    api::Simulation ask;
    if (part != nullptr) ask.part = *static_cast<Scene*>(part);
    for (std::uint32_t k = 0; k < around_count; ++k) {
      const double* f = frames + 12 * std::size_t{k};
      ask.around.push_back(
          {*static_cast<Scene*>(around[k]),
           {{f[0], f[1], f[2]}, {f[3], f[4], f[5]}, {f[6], f[7], f[8]}, {f[9], f[10], f[11]}}});
    }
    ask.motions = *static_cast<Motions*>(motions);
    ask.sizes = lines(names);
    ask.values.assign(values, values + value_count);
    ask.tolerance = static_cast<float>(tolerance);
    ask.by_faces = by_faces != 0;
    const auto job = static_cast<api::Engine*>(engine)->simulate(std::move(ask));
    if (!ended_well(*job, said)) return nullptr;
    return new api::SimulationResult(job->result());
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[ended_well()]] - `calls` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[lines()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_111]] - `references` [EXTRACTED]
- [[uint64_t_77]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85