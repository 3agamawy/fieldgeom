---
source_file: "src/api/engine.cpp"
type: "code"
community: "Import Job Internals"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Import_Job_Internals
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:47)

```cpp
  void run(const ImporterRegistry& importers, io::ByteSource& from,
           const io::ImportOptions& options) {
    {
      const std::lock_guard<std::mutex> lock(mutex);
      progress.state = JobState::Running;
    }
    try {
      if (cancelled()) {
        finish(JobState::Cancelled, "cancelled");
        return;
      }
      const io::Importer* importer = importers.find(from);
      if (importer == nullptr) {
        failure = "no importer recognizes \"" + from.name() + "\"";
        finish(JobState::Failed, "failed");
        return;
      }
      io::ImportResult read = importer->import(from, options, *this);
      if (read.cancelled || cancelled()) {
        finish(JobState::Cancelled, "cancelled");
        return;
      }
      result = std::move(read);  // only a finished import is published
      finish(JobState::Succeeded, "done");
    } catch (const std::exception& e) {
      failure = std::string("the import stopped: ") + e.what();
      finish(JobState::Failed, "failed");
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_3]] - `calls` [EXTRACTED]
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[dot-import()_1]] - `calls` [INFERRED]
- [[dot-name()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[ImportJobImpl]] - `method` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[ImporterRegistry]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Import_Job_Internals