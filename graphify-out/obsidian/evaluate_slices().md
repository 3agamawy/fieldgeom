---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 199"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_199
---

# evaluate_slices()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:116)

```cpp
bool evaluate_slices(api::Engine& engine, const std::shared_ptr<const api::Scene>& scene,
                     Slices& slices, std::string& why) {
  std::vector<Vec3> all;
  for (const Slice& s : slices.list) {
    const std::vector<Vec3> points = query::slice_points(s.request);
    all.insert(all.end(), points.begin(), points.end());
  }
  if (all.empty()) return true;
  // One solid is quick with every bit. The time for several is the sum of theirs, and a design
  // can have fitted edges, which are slow. So there the GPU may answer, if the engine has one.
  // Every point shows its own bound.
  eval::EvalOptions options;
  const bool several =
      scene->program != nullptr && (scene->program->leaves.size() > 1 || scene->faces != nullptr);
  options.within_mm = several ? 0.001 : 0.0;
  const auto job = engine.evaluate(scene, std::move(all), options);
  const api::JobState state = job->wait();
  if (state != api::JobState::Succeeded) {
    why = state == api::JobState::Failed ? job->failure() : "cancelled";
    return false;
  }
  const std::span<const eval::Sample> samples = job->samples();
  std::size_t at = 0;
  for (Slice& s : slices.list) {
    const std::size_t n = std::size_t{s.request.nx} * s.request.ny;
    s.samples.assign(samples.begin() + static_cast<std::ptrdiff_t>(at),
                     samples.begin() + static_cast<std::ptrdiff_t>(at + n));
    at += n;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Engine_8]] - `references` [EXTRACTED]
- [[Engine_1]] - `references` [INFERRED]
- [[Scene_14]] - `references` [EXTRACTED]
- [[Slices]] - `references` [EXTRACTED]
- [[shared_ptr_15]] - `references` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_199