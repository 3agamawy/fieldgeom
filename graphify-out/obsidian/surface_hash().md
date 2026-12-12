---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 454"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_454
---

# surface_hash()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_golden_test.cpp]] · [tests/surface_golden_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp:48)

```cpp
std::string surface_hash(const std::string& name) {
  fg::api::EngineConfig config;
  config.threads = 4;
  config.gpu = false;  // the processor's float64 answers: the same bits on every computer
  const auto engine = fg::api::Engine::create(config);
  const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/shape/" + name);
  EXPECT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
  const auto job = engine->surface(load->scene());
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
  const fg::mesh::Surface s = job->surface();
  Hasher h;
  h.put(static_cast<std::uint64_t>(s.points.size()));
  for (const fg::Vec3& p : s.points) h.put(p);
  for (const fg::Vec3& n : s.normals) h.put(n);
  for (const std::uint32_t p : s.patch) h.put(p);
  h.put(static_cast<std::uint64_t>(s.patches.size()));
  for (const fg::eval::PatchId& p : s.patches) put_face(h, p);
  h.put(static_cast<std::uint64_t>(s.triangles.size()));
  for (const std::uint32_t t : s.triangles) h.put(t);
  h.put(s.suspect);
  h.put(s.tolerance);
  return h.hex();
}
```
<!-- context:end -->

## Connections
- [[TEST()_43]] - `calls` [EXTRACTED]
- [[put_face()]] - `calls` [EXTRACTED]
- [[string_122]] - `references` [EXTRACTED]
- [[surface_golden_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_454