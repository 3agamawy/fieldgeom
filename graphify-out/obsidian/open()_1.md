---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:48)

```cpp
std::shared_ptr<Document> open(const std::string& file) {
  const auto engine = fg::api::Engine::create();
  const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/" + file);
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << file << ": " << job->failure();
  return Document::open(job->scene());
}
```
<!-- context:end -->

## Connections
- [[Document]] - `references` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_47]] - `references` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173