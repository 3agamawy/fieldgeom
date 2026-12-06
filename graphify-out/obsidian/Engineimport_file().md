---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L252"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Engine::import_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::import_file` · in [[engine.cpp]] · [src/api/engine.cpp:252](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:252)

```cpp
std::unique_ptr<ImportJob> Engine::import_file(const std::string& path,
                                               const io::ImportOptions& options) {
  auto file = std::make_unique<io::FileSource>(path);
  if (!file->ok()) {
    auto impl = std::make_unique<ImportJob::Impl>();
    impl->fail("cannot open \"" + path + "\"");
    return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
  }
  return import(std::move(file), options);
}
```
<!-- context:end -->

## Connections
- [[dot-fail()_3]] - `calls` [EXTRACTED]
- [[dot-import()]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[ImportJob]] - `references` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]
- [[unique_ptr_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission