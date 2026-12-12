---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 167"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# Job

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job` · in [[engine.h]] · [include/fieldgeom/api/engine.h:122](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:122)

```cpp
// A piece of work running on a thread of its own. Destroying the job cancels it and waits. A job
// that failed or was cancelled publishes nothing: its outputs are empty.
class Job {
 public:
  virtual ~Job();
  Job(const Job&) = delete;
  Job& operator=(const Job&) = delete;

  JobProgress progress() const;  // cheap, from any thread, at any time
  void cancel();                 // cooperative: the work stops at its next check
  // Waits for the job to end and says how it ended.
  JobState wait();
  // After wait() returned Failed: why.
  const std::string& failure() const;

 protected:
  struct Core;
  explicit Job(std::unique_ptr<Core> core);
  std::unique_ptr<Core> core_;
};
```
<!-- context:end -->

## Connections
- [[dot-Job()_1]] - `method` [EXTRACTED]
- [[dot-cancel()]] - `method` [EXTRACTED]
- [[dot-failure()]] - `method` [EXTRACTED]
- [[dot-job()]] - `references` [EXTRACTED]
- [[dot-operator=()_2]] - `method` [EXTRACTED]
- [[dot-progress()]] - `method` [EXTRACTED]
- [[dot-state()_3]] - `references` [INFERRED]
- [[dot-wait()]] - `method` [EXTRACTED]
- [[Core]] - `references` [EXTRACTED]
- [[DfmJob]] - `inherits` [EXTRACTED]
- [[DirectJob]] - `inherits` [EXTRACTED]
- [[EvalJob]] - `inherits` [EXTRACTED]
- [[ImportJob]] - `inherits` [EXTRACTED]
- [[Jobcancel()]] - `method` [EXTRACTED]
- [[Jobfailure()]] - `method` [EXTRACTED]
- [[Jobprogress()]] - `method` [EXTRACTED]
- [[Jobwait()]] - `method` [EXTRACTED]
- [[LoadJob]] - `inherits` [EXTRACTED]
- [[ScanJob]] - `inherits` [EXTRACTED]
- [[SimulateJob]] - `inherits` [EXTRACTED]
- [[SurfaceJob]] - `inherits` [EXTRACTED]
- [[WitnessJob]] - `inherits` [EXTRACTED]
- [[core_]] - `defines` [EXTRACTED]
- [[ended_well()]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[unique_ptr_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167