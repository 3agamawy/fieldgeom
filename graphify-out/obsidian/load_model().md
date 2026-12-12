---
source_file: "apps/fg/model.cpp"
type: "code"
community: "Community 150"
location: "L94"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_150
---

# load_model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgmodel.cpp]] · [apps/fg/model.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.cpp:94)

```cpp
Model load_model(api::Engine& engine, const std::string& file, const std::vector<std::string>& sets,
                 const std::string& command, std::string& err) {
  Model out;
  std::unique_ptr<api::LoadJob> job;
  if (sets.empty()) {
    job = engine.load_file(file);
  } else {
    std::string text;
    if (!edited(file, sets, command, text, out.edits, err)) return out;
    job = engine.load(std::make_unique<io::MemorySource>(file, std::move(text)));
  }
  const api::JobState state = job->wait();
  if (state != api::JobState::Succeeded) {
    err += command + ": " +
           (state == api::JobState::Failed ? job->failure() : std::string("cancelled")) + "\n";
    return out;
  }
  out.scene = job->scene();
  return out;
}
```
<!-- context:end -->

## Connections
- [[Engine_8]] - `references` [EXTRACTED]
- [[Engine_1]] - `references` [INFERRED]
- [[LoadJob]] - `references` [INFERRED]
- [[Model_8]] - `references` [EXTRACTED]
- [[dfm()_1]] - `calls` [INFERRED]
- [[edited()]] - `calls` [EXTRACTED]
- [[features()]] - `calls` [INFERRED]
- [[fgmodel.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_2]] - `calls` [INFERRED]
- [[mesh()]] - `calls` [INFERRED]
- [[probe()_1]] - `calls` [INFERRED]
- [[simulate()_1]] - `calls` [INFERRED]
- [[string_27]] - `references` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_150