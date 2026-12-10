---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 185"
location: "L469"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# Engine::import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::import` · in [[engine.cpp]] · [src/api/engine.cpp:469](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:469)

```cpp
std::unique_ptr<ImportJob> Engine::import(std::unique_ptr<io::ByteSource> source,
                                          const io::ImportOptions& options) {
  auto impl = std::make_unique<ImportJob::Impl>();
  ImportJob::Impl* job = impl.get();
  job->source = std::move(source);
  const ImporterRegistry* importers = &importers_;
  job->start("import", [job, importers, options] {
    return job->read(*job, *importers, job->source.get(), options, job->result);
  });
  return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[ByteSource]] - `references` [EXTRACTED]
- [[Engine_1]] - `method` [EXTRACTED]
- [[ImportJob]] - `references` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185