---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_distances()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:166)

```cpp
// Distances, with a stated error for each. `within`: how far off they may be, so that the GPU can
// answer. 0: the reference does. state: 1 exact within the error, 0 only a bound.
// `patch`: null, or room for the provenance record of every point (fieldgeom/core/patch_id.h).
FG_OUT int fg_distances(void* engine, void* scene, const double* points, std::uint64_t count,
                        double within, double* value, double* error, std::uint8_t* state,
                        std::uint64_t* patch, char* why, int room) {
  const Text said{why, room};
  return guarded<int>(said, -1, [&] {
    std::vector<fg::Vec3> at(static_cast<std::size_t>(count));
    for (std::size_t i = 0; i < at.size(); ++i) {
      at[i] = {points[3 * i], points[3 * i + 1], points[3 * i + 2]};
    }
    fg::eval::EvalOptions options;
    options.within_mm = within;
    const auto job = static_cast<api::Engine*>(engine)->evaluate(*static_cast<Scene*>(scene),
                                                                 std::move(at), options);
    if (!ended_well(*job, said)) return -1;
    for (std::size_t i = 0; i < job->samples().size(); ++i) {
      const fg::eval::Sample& s = job->samples()[i];
      value[i] = s.value;
      error[i] = s.error_bound;
      state[i] = s.status == fg::eval::Status::Certified ? 1 : 0;
      if (patch != nullptr) patch[i] = s.patch.bits;
    }
    return 0;
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[ended_well()]] - `calls` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_77]] - `references` [EXTRACTED]
- [[uint8_t_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85