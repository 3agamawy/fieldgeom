---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 212"
location: "L758"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# Engine::load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::load` · in [[engine.cpp]] · [src/api/engine.cpp:758](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:758)

```cpp
std::unique_ptr<LoadJob> Engine::load(std::unique_ptr<io::ByteSource> source,
                                      const io::ImportOptions& options) {
  auto impl = std::make_unique<LoadJob::Impl>();
  LoadJob::Impl* job = impl.get();
  job->source = std::move(source);
  const ImporterRegistry* importers = &importers_;
  brep::FaceSetOptions solids;
  solids.overlap = config_.overlap_check;
  job->start("load", [job, importers, options, solids, threads = std::max(1U, config_.threads)] {
    // A shape file is the engine's own format, not an import: it is read here.
    if (io::ByteSource* from = job->source.get(); from != nullptr) {
      char head[64] = {};
      const std::size_t n = from->read_at(0, head);
      if (graph::looks_like_shape(std::string_view(head, n))) {
        std::string text(static_cast<std::size_t>(from->size()), '\0');
        text.resize(from->read_at(0, text));
        std::shared_ptr<const Scene> scene = shape_scene(text, from->name(), *job, threads);
        if (scene == nullptr || job->cancelled()) return JobState::Cancelled;
        job->scene = std::move(scene);
        return JobState::Succeeded;
      }
    }
    // Reading is the smaller share of the work, preparing the solids the larger.
    Share reading(*job, 0.0, 0.4);
    io::ImportResult result;
    const JobState read = job->read(reading, *importers, job->source.get(), options, result);
    if (read != JobState::Succeeded) return read;
    Share building(*job, 0.4, 1.0);
    std::shared_ptr<const Scene> scene = build_scene(std::move(result), building, solids);
    if (scene == nullptr || job->cancelled()) return JobState::Cancelled;
    job->scene = std::move(scene);  // only a finished scene is published
    return JobState::Succeeded;
  });
  return std::unique_ptr<LoadJob>(new LoadJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[dot-name()]] - `calls` [INFERRED]
- [[dot-read_at()]] - `calls` [INFERRED]
- [[dot-size()_1]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[Engine_1]] - `method` [EXTRACTED]
- [[H5 a shape file is told by its content (it starts with a brace), not by its name]] - `rationale_for` [INFERRED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[LoadJob]] - `references` [EXTRACTED]
- [[build_scene()]] - `calls` [INFERRED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shape_scene()]] - `calls` [INFERRED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212