---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# ImportJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:70)

```cpp
// Reading a model.
class ImportJob final : public Job {
 public:
  // After wait(): what was read. Empty unless the job succeeded.
  const io::ImportResult& result() const;

 private:
  friend class Engine;
  struct Impl;
  explicit ImportJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-result()]] - `method` [EXTRACTED]
- [[Engineimport()]] - `references` [EXTRACTED]
- [[Engineimport_file()]] - `references` [EXTRACTED]
- [[ImportJobresult()]] - `method` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `implements` [INFERRED]
- [[P1.10 engine facade, importer registry, import as a job]] - `implements` [INFERRED]
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - `rationale_for` [INFERRED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission