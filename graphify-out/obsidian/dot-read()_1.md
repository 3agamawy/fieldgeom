---
source_file: "src/api/engine.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::read` · in [[engine.cpp]] · [src/api/engine.cpp:96](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:96)

```cpp
  // Reads `from` with the importer that knows it. Only a finished import is handed out.
  JobState read(JobContext& context, const ImporterRegistry& importers, io::ByteSource* from,
                const io::ImportOptions& options, io::ImportResult& out) {
    if (from == nullptr) {
      failure = "there is nothing to read";
      return JobState::Failed;
    }
    const io::Importer* importer = importers.find(*from);
    if (importer == nullptr) {
      failure = "no importer recognizes \"" + from->name() + "\"";
      return JobState::Failed;
    }
    io::ImportResult result = importer->import(*from, options, context);
    if (result.cancelled || cancelled()) return JobState::Cancelled;
    out = std::move(result);
    return JobState::Succeeded;
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `calls` [EXTRACTED]
- [[dot-import()_1]] - `calls` [INFERRED]
- [[dot-name()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[ImporterRegistry]] - `references` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity