---
source_file: "src/api/engine.cpp"
type: "code"
community: "Geometry Reader"
location: "L297"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Engine::load_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::load_file` · in [[engine.cpp]] · [src/api/engine.cpp:297](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:297)

```cpp
std::unique_ptr<LoadJob> Engine::load_file(const std::string& path,
                                           const io::ImportOptions& options) {
  auto file = std::make_unique<io::FileSource>(path);
  if (!file->ok()) {
    auto impl = std::make_unique<LoadJob::Impl>();
    impl->fail("cannot open \"" + path + "\"");
    return std::unique_ptr<LoadJob>(new LoadJob(std::move(impl)));
  }
  return load(std::move(file), options);
}
```
<!-- context:end -->

## Connections
- [[dot-fail()_3]] - `calls` [EXTRACTED]
- [[dot-load()]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[LoadJob]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[string_31]] - `references` [EXTRACTED]
- [[unique_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader