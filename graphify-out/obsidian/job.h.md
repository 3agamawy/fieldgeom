---
source_file: "include/fieldgeom/core/job.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# job.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/job.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/job.h) · 26 lines

Recent commits:

- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What long-running engine work sees of the job it runs in: a place to report progress and a
// cancellation flag to poll. The job system itself is in fieldgeom/api.
```

> [!abstract]- Full source (26 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // What long-running engine work sees of the job it runs in: a place to report progress and a
> // cancellation flag to poll. The job system itself is in fieldgeom/api.
> #pragma once
>
> #include <string_view>
>
> namespace fg {
>
> class JobContext {
>  public:
>   virtual ~JobContext() = default;
>
>   // `stage` names the current step in a few words. `fraction` is the share of the whole job that
>   // is done, from 0 to 1. May be called often. Implementations must be cheap and thread-safe.
>   virtual void report(std::string_view stage, double fraction) = 0;
>
>   // True once the job has been asked to stop. Work must poll this and return early.
>   virtual bool cancelled() const = 0;
> };
>
> // A context that reports nowhere and is never cancelled.
> JobContext& null_job_context() noexcept;
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[JobContext]] - `contains` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `implements` [INFERRED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[core_test.cpp]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[faces.h]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.cpp]] - `imports` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[part21_test.cpp]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[reader_test.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[simulator.h_1]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[string_view_38]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344