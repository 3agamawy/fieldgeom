---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# Engine::import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::import` · in [[engine.cpp]] · [src/api/engine.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:140)

```cpp
std::unique_ptr<ImportJob> Engine::import(std::unique_ptr<io::ByteSource> source,
                                          const io::ImportOptions& options) {
  auto impl = std::make_unique<ImportJob::Impl>();
  ImportJob::Impl* job = impl.get();
  job->source = std::move(source);
  const ImporterRegistry* importers = &importers_;
  job->thread = std::thread([job, importers, options] {
    if (job->source == nullptr) {
      job->failure = "there is nothing to read";
      job->finish(JobState::Failed, "failed");
      return;
    }
    job->run(*importers, *job->source, options);
  });
  return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[ByteSource]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[ImportJob]] - `references` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[thread_1]] - `calls` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs