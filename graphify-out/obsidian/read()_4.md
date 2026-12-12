---
source_file: "tests/recognise_test.cpp"
type: "code"
community: "Community 353"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise_test.cpp]] · [tests/recognise_test.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:35)

```cpp
Read read(const std::string& file) {
  Read out;
  const auto engine = fg::api::Engine::create();
  const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << file << ": " << job->failure();
  out.scene = job->scene();
  if (out.scene == nullptr || out.scene->solids.empty()) {
    ADD_FAILURE() << file << " holds no solid";
    return out;
  }
  const fg::api::SceneSolid& solid = out.scene->solids[0];
  out.set = solid.set.get();
  out.found =
      fg::feature::recognise(out.scene->import.parts[solid.part].model, solid.solid, *solid.set);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Read]] - `references` [EXTRACTED]
- [[TEST()_36]] - `calls` [EXTRACTED]
- [[recognise_test.cpp]] - `contains` [EXTRACTED]
- [[scene_27]] - `calls` [EXTRACTED]
- [[string_98]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353