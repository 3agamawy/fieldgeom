---
source_file: "tests/determinism_test.cpp"
type: "code"
community: "Community 311"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_311
---

# digest_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[determinism_test.cpp]] · [tests/determinism_test.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/tests/determinism_test.cpp:122)

```cpp
// The digest of what the engine says about one file: which solids it holds, every sample of a
// batch of points, and the closest point at every sixteenth of them.
std::string digest_of(const std::string& file, unsigned threads) {
  fg::api::EngineConfig config;
  config.threads = threads;
  const auto engine = Engine::create(config);
  const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
  if (load->wait() != JobState::Succeeded) {
    return "not loaded: " + load->failure();
  }
  const std::shared_ptr<const fg::api::Scene> scene = load->scene();
  if (scene == nullptr || scene->program == nullptr) {
    return "no field";
  }
  const fg::Box3 box = scene->program->bounds;
  if (!box.is_finite()) {
    return "no box";
  }
  fg::Sha256 h;
  for (const fg::api::SceneSolid& solid : scene->solids) {
    h.update(solid.set->info().id);
  }
  const std::vector<fg::Vec3> points = points_around(box, kPoints, kSeed);
  const auto job = engine->evaluate(scene, points);
  if (job->wait() != JobState::Succeeded) {
    return "not evaluated: " + job->failure();
  }
  const std::span<const fg::eval::Sample> samples = job->samples();
  if (samples.size() != points.size()) {
    return "samples are missing";
  }
  for (std::size_t i = 0; i < points.size(); ++i) {
    const fg::eval::Sample& s = samples[i];
    put(h, points[i]);
    put(h, s.value);
    put(h, s.error_bound);
    put(h, s.gradient);
    put(h, s.patch);
    put(h, s.status);
  }
  for (std::size_t i = 0; i < points.size(); i += 16) {
    const fg::query::Closest c = fg::query::closest_point(*scene->program, points[i]);
    put(h, std::uint64_t{c.found ? 1U : 0U});
    put(h, c.point);
    put(h, c.point_error);
    put(h, c.distance);
    put(h, c.error_bound);
    put(h, c.patch);
    put(h, c.status);
  }
  return fg::to_hex(h.finish());
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Sha256]] - `references` [INFERRED]
- [[TEST()_35]] - `calls` [EXTRACTED]
- [[determinism_test.cpp]] - `contains` [EXTRACTED]
- [[points_around()_1]] - `calls` [EXTRACTED]
- [[put()_3]] - `calls` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_311