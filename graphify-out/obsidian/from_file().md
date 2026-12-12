---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 397"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_397
---

# from_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:79)

```cpp
Part from_file(const std::string& file) {
  const auto engine = fg::api::Engine::create();
  const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << file;
  Part p;
  p.name = file;
  p.program = job->scene()->program;
  EXPECT_NE(p.program, nullptr) << file;
  if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
  return p;
}
```
<!-- context:end -->

## Connections
- [[Part_7]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_397