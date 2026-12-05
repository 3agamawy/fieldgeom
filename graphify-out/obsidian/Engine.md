---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Engine Facade"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Facade
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine` · in [[engine.h]] · [include/fieldgeom/api/engine.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:75)

```cpp
class Engine {
 public:
  // An engine with the importers that are built in: STEP.
  static std::unique_ptr<Engine> create(const EngineConfig& config = {});

  ApiVersion version() const noexcept { return {}; }
  ImporterRegistry& importers() noexcept { return importers_; }

  // Starts reading a model and returns at once. The source is read on the job's own thread.
  std::unique_ptr<ImportJob> import(std::unique_ptr<io::ByteSource> source,
                                    const io::ImportOptions& options = {});
  std::unique_ptr<ImportJob> import_file(const std::string& path,
                                         const io::ImportOptions& options = {});

 private:
  Engine() = default;
  ImporterRegistry importers_;
};
```
<!-- context:end -->

## Connections
- [[dot-Engine()]] - `method` [EXTRACTED]
- [[dot-create()]] - `method` [EXTRACTED]
- [[dot-import()]] - `method` [EXTRACTED]
- [[dot-import_file()]] - `method` [EXTRACTED]
- [[dot-importers()]] - `method` [EXTRACTED]
- [[dot-version()]] - `method` [EXTRACTED]
- [[Enginecreate()]] - `method` [EXTRACTED]
- [[Engineimport()]] - `method` [EXTRACTED]
- [[Engineimport_file()]] - `method` [EXTRACTED]
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - `implements` [INFERRED]
- [[ImporterRegistry]] - `references` [EXTRACTED]
- [[P1.10 engine facade, importer registry, import as a job]] - `implements` [INFERRED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `rationale_for` [INFERRED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[TEST()_11]] - `references` [EXTRACTED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `implements` [EXTRACTED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `references` [INFERRED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Facade