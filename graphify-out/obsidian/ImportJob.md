---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Engine Import Jobs"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# ImportJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:40)

```cpp
// One import, running on a thread of its own. Destroying the job cancels it and waits.
class ImportJob {
 public:
  ~ImportJob();
  ImportJob(const ImportJob&) = delete;
  ImportJob& operator=(const ImportJob&) = delete;

  JobProgress progress() const;  // cheap, from any thread, at any time
  void cancel();                 // cooperative: the import stops at its next check
  // Waits for the job to end and says how it ended.
  JobState wait();
  // After wait(): what was read. Empty unless the job succeeded: a job that failed or was
  // cancelled publishes nothing.
  const io::ImportResult& result() const;
  // After wait() returned Failed: why.
  const std::string& failure() const;

 private:
  friend class Engine;
  struct Impl;
  explicit ImportJob(std::unique_ptr<Impl> impl);
  std::unique_ptr<Impl> impl_;
};
```
<!-- context:end -->

## Connections
- [[dot-ImportJob()]] - `method` [EXTRACTED]
- [[dot-cancel()]] - `method` [EXTRACTED]
- [[dot-failure()]] - `method` [EXTRACTED]
- [[dot-operator=()]] - `method` [EXTRACTED]
- [[dot-progress()]] - `method` [EXTRACTED]
- [[dot-result()]] - `method` [EXTRACTED]
- [[dot-wait()]] - `method` [EXTRACTED]
- [[Engineimport()]] - `references` [EXTRACTED]
- [[Engineimport_file()]] - `references` [EXTRACTED]
- [[Impl]] - `references` [EXTRACTED]
- [[ImportJobcancel()]] - `method` [EXTRACTED]
- [[ImportJobfailure()]] - `method` [EXTRACTED]
- [[ImportJobprogress()]] - `method` [EXTRACTED]
- [[ImportJobresult()]] - `method` [EXTRACTED]
- [[ImportJobwait()]] - `method` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `implements` [INFERRED]
- [[P1.10 engine facade, importer registry, import as a job]] - `implements` [INFERRED]
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - `rationale_for` [INFERRED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[impl_]] - `defines` [EXTRACTED]
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs