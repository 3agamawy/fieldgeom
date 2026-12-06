---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 23"
location: "L262"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# Engine::load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::load` · in [[engine.cpp]] · [src/api/engine.cpp:262](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:262)

```cpp
std::unique_ptr<LoadJob> Engine::load(std::unique_ptr<io::ByteSource> source,
                                      const io::ImportOptions& options) {
  auto impl = std::make_unique<LoadJob::Impl>();
  LoadJob::Impl* job = impl.get();
  job->source = std::move(source);
  const ImporterRegistry* importers = &importers_;
  job->start("load", [job, importers, options] {
    // Reading is the smaller share of the work, preparing the solids the larger.
    Share reading(*job, 0.0, 0.4);
    io::ImportResult result;
    const JobState read = job->read(reading, *importers, job->source.get(), options, result);
    if (read != JobState::Succeeded) return read;
    Share building(*job, 0.4, 1.0);
    std::shared_ptr<const Scene> scene = build_scene(std::move(result), building);
    if (scene == nullptr || job->cancelled()) return JobState::Cancelled;
    job->scene = std::move(scene);  // only a finished scene is published
    return JobState::Succeeded;
  });
  return std::unique_ptr<LoadJob>(new LoadJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[ByteSource]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[LoadJob]] - `references` [EXTRACTED]
- [[build_scene()]] - `calls` [INFERRED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23