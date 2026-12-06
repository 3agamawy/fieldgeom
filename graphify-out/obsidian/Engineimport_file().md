---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# Engine::import_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::import_file` · in [[engine.cpp]] · [src/api/engine.cpp:157](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:157)

```cpp
std::unique_ptr<ImportJob> Engine::import_file(const std::string& path,
                                               const io::ImportOptions& options) {
  auto file = std::make_unique<io::FileSource>(path);
  if (!file->ok()) {
    // A job that has failed already, so that the caller has one way to learn of every failure.
    auto impl = std::make_unique<ImportJob::Impl>();
    impl->failure = "cannot open \"" + path + "\"";
    impl->finish(JobState::Failed, "failed");
    return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
  }
  return import(std::move(file), options);
}
```
<!-- context:end -->

## Connections
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[dot-import()]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[ImportJob]] - `references` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs