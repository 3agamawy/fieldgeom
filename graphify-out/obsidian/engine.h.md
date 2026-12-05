---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Core Headers and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Headers_and_Tests
---

# engine.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/api/engine.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h) · 94 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The engine facade: the one door every client goes through, the command-line tool and the
// tests included (docs/ARCHITECTURE.md, section 12). In P1 it holds the importers and runs an
// import as a job that reports progress and can be cancelled. Projects, commands and the other
// kinds of job come with the phases that need them.
//
// An engine has no global state: two engines in one process know nothing of each other. An
// engine must outlive the jobs it started, and importers are added before jobs are started.
```

> [!abstract]- Full source (94 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The engine facade: the one door every client goes through, the command-line tool and the
> // tests included (docs/ARCHITECTURE.md, section 12). In P1 it holds the importers and runs an
> // import as a job that reports progress and can be cancelled. Projects, commands and the other
> // kinds of job come with the phases that need them.
> //
> // An engine has no global state: two engines in one process know nothing of each other. An
> // engine must outlive the jobs it started, and importers are added before jobs are started.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/io/source.h"
>
> namespace fg::api {
>
> struct ApiVersion {
>   std::uint16_t major = 0;  // a change here may break clients. 0: nothing is promised yet
>   std::uint16_t minor = 1;
>   std::uint16_t patch = 0;
> };
>
> struct EngineConfig {};  // threads, backend, memory limit and seed arrive with their phases
>
> enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
> const char* to_string(JobState s) noexcept;
>
> struct JobProgress {
>   JobState state = JobState::Queued;
>   std::string stage;      // the current step in a few words
>   double fraction = 0.0;  // the share of the job that is done, from 0 to 1
> };
>
> // One import, running on a thread of its own. Destroying the job cancels it and waits.
> class ImportJob {
>  public:
>   ~ImportJob();
>   ImportJob(const ImportJob&) = delete;
>   ImportJob& operator=(const ImportJob&) = delete;
>
>   JobProgress progress() const;  // cheap, from any thread, at any time
>   void cancel();                 // cooperative: the import stops at its next check
>   // Waits for the job to end and says how it ended.
>   JobState wait();
>   // After wait(): what was read. Empty unless the job succeeded: a job that failed or was
>   // cancelled publishes nothing.
>   const io::ImportResult& result() const;
>   // After wait() returned Failed: why.
>   const std::string& failure() const;
>
>  private:
>   friend class Engine;
>   struct Impl;
>   explicit ImportJob(std::unique_ptr<Impl> impl);
>   std::unique_ptr<Impl> impl_;
> };
>
> class ImporterRegistry {
>  public:
>   void add(std::unique_ptr<io::Importer> importer);
>   std::vector<io::ImporterInfo> list() const;
>   // The importer for a source: the first that recognizes its content, else the first that
>   // lists the extension of its name. Null when there is none.
>   const io::Importer* find(io::ByteSource& source) const;
>
>  private:
>   std::vector<std::unique_ptr<io::Importer>> importers_;
> };
>
> class Engine {
>  public:
>   // An engine with the importers that are built in: STEP.
>   static std::unique_ptr<Engine> create(const EngineConfig& config = {});
>
>   ApiVersion version() const noexcept { return {}; }
>   ImporterRegistry& importers() noexcept { return importers_; }
>
>   // Starts reading a model and returns at once. The source is read on the job's own thread.
>   std::unique_ptr<ImportJob> import(std::unique_ptr<io::ByteSource> source,
>                                     const io::ImportOptions& options = {});
>   std::unique_ptr<ImportJob> import_file(const std::string& path,
>                                          const io::ImportOptions& options = {});
>
>  private:
>   Engine() = default;
>   ImporterRegistry importers_;
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[ApiVersion]] - `contains` [EXTRACTED]
- [[Engine]] - `contains` [EXTRACTED]
- [[EngineConfig]] - `contains` [EXTRACTED]
- [[ImportJob]] - `contains` [EXTRACTED]
- [[ImporterRegistry]] - `contains` [EXTRACTED]
- [[JobProgress]] - `contains` [EXTRACTED]
- [[JobState]] - `contains` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `implements` [INFERRED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[memory]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[string_36]] - `imports` [EXTRACTED]
- [[vector_36]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Headers_and_Tests