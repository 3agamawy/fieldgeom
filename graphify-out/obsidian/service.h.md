---
source_file: "apps/service/service.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# service.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/service.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h) · 110 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The engine behind the web viewer (docs/specs/P4.md, docs/ARCHITECTURE.md section 12.6): a small
// HTTP server around one engine, on this computer only unless it is given an address on the network
// to listen on (Config::listen, `--listen`). Models are kept in memory. Nothing is written to disk
// and nothing is sent anywhere.
//
// Who may ask: whoever holds the key made at this start, from a page this server gave out, sent to
// 127.0.0.1, localhost or the address it listens on. Never every address at once (0.0.0.0).
//
//   GET    /?key=K                        hands the key to the browser, then shows the page
//   GET    /api/v1/info
//   GET    /api/v1/state                  every model and job, with its progress
//   POST   /api/v1/models?name=N          the file is the body. Starts loading: {"id"}
//   DELETE /api/v1/models/ID              stops loading, and forgets the model and its jobs
//   GET    /api/v1/models/ID/view         the report, the outline, and what the field leaves open
//   GET    /api/v1/models/ID/patches?from=I   the faces that results number, from number I on
//   GET    /api/v1/models/ID/face?patch=N     the numbers of a face that results name
//   GET    /api/v1/models/ID/record?patch=N   its 64-bit record, part by part, and its feature
//   POST   /api/v1/models/ID/probe        {"points": [[x, y, z], ...]}. Always the reference
//   POST   /api/v1/models/ID/pick         {"origin", "direction", "keep": {"point", "normal"}}
//   POST   /api/v1/models/ID/curvature    {"point"}. The two curvatures of the surface there
//   POST   /api/v1/models/ID/slice        {"origin", "u", "v", "width", "height", "nx", "ny"}. Job
//   POST   /api/v1/models/ID/deviation?name=N   an STL file is the body. Starts a job: the scan
//                                         read out by status, and how much of each face it shows
//   POST   /api/v1/models/ID/dfm          {"check": "walls|corners|reach|clearance", ...}. Job
//
// Three ways to a picture, side by side (docs/specs/PHASE_1_5.md, #8). None replaces another:
//   POST   /api/v1/models/ID/surface      {"tolerance"}. Triangles, as before. Job
//   POST   /api/v1/models/ID/direct       {"camera", "tolerance", "cut": {"normal", "offset"}}.
```

> [!abstract]- Full source (110 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The engine behind the web viewer (docs/specs/P4.md, docs/ARCHITECTURE.md section 12.6): a small
> // HTTP server around one engine, on this computer only unless it is given an address on the network
> // to listen on (Config::listen, `--listen`). Models are kept in memory. Nothing is written to disk
> // and nothing is sent anywhere.
> //
> // Who may ask: whoever holds the key made at this start, from a page this server gave out, sent to
> // 127.0.0.1, localhost or the address it listens on. Never every address at once (0.0.0.0).
> //
> //   GET    /?key=K                        hands the key to the browser, then shows the page
> //   GET    /api/v1/info
> //   GET    /api/v1/state                  every model and job, with its progress
> //   POST   /api/v1/models?name=N          the file is the body. Starts loading: {"id"}
> //   DELETE /api/v1/models/ID              stops loading, and forgets the model and its jobs
> //   GET    /api/v1/models/ID/view         the report, the outline, and what the field leaves open
> //   GET    /api/v1/models/ID/patches?from=I   the faces that results number, from number I on
> //   GET    /api/v1/models/ID/face?patch=N     the numbers of a face that results name
> //   GET    /api/v1/models/ID/record?patch=N   its 64-bit record, part by part, and its feature
> //   POST   /api/v1/models/ID/probe        {"points": [[x, y, z], ...]}. Always the reference
> //   POST   /api/v1/models/ID/pick         {"origin", "direction", "keep": {"point", "normal"}}
> //   POST   /api/v1/models/ID/curvature    {"point"}. The two curvatures of the surface there
> //   POST   /api/v1/models/ID/slice        {"origin", "u", "v", "width", "height", "nx", "ny"}. Job
> //   POST   /api/v1/models/ID/deviation?name=N   an STL file is the body. Starts a job: the scan
> //                                         read out by status, and how much of each face it shows
> //   POST   /api/v1/models/ID/dfm          {"check": "walls|corners|reach|clearance", ...}. Job
> //
> // Three ways to a picture, side by side (docs/specs/PHASE_1_5.md, #8). None replaces another:
> //   POST   /api/v1/models/ID/surface      {"tolerance"}. Triangles, as before. Job
> //   POST   /api/v1/models/ID/direct       {"camera", "tolerance", "cut": {"normal", "offset"}}.
> //                                         Plan A: one view, straight from the field. With a cut,
> //                                         of the points x with dot(normal, x) <= offset. Job
> //   POST   /api/v1/models/ID/witnesses    {"spacing"}. Plan B: points on the surface, filled
> //                                         again after an edit only where it changed. Job
> //
> // The model as a document (#24 to #27). An edit happens in place: the model keeps its number
> // and nothing is read from disk. Every step gives a new state number, and every job says which
> // number it was made on: one made on another number is stale, and is listed as that, never
> // hidden and never run again by itself. In /state the model's number is its "change", and a job
> // has "made_on" and "stale".
> //   GET    /api/v1/models/ID/document     parameters, features with their states, datums, notes,
> //                                         the round features of an import, and the history
> //   POST   /api/v1/models/ID/set          {"sizes": {"name": value}}. A design's parameters
> //   POST   /api/v1/models/ID/edit         {"solid", "index", "op", "radius", "by"}. A round
> //                                         feature of an import: resize, move or remove
> //   POST   /api/v1/models/ID/undo         one step back
> //   POST   /api/v1/models/ID/redo         one step forward
> //   POST   /api/v1/models/ID/fingerprint  the code with its check, as `fg fingerprint --check`
> //
> // Kept out on purpose: sweeps over many versions, tool sweeps round a fixture and bulk batches
> // of points stay with the command line, Python and background jobs (Service::requests lists
> // what there is).
> //   GET    /api/v1/jobs/ID/result         what a finished job found, as a pack (pack.h)
> //   DELETE /api/v1/jobs/ID                stops it and forgets it
> //
> // A request that cannot be done gets a 4xx answer with {"error": "why"}.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/face_set.h"
>
> namespace fg::service {
>
> struct Config {
>   std::string web;       // folder with the page. Empty: none
>   std::string listen;    // the address others reach this computer at. Empty: this computer only
>   int port = 0;          // 0: any free one
>   unsigned threads = 1;  // for the engine's jobs
>   bool gpu = false;
>   // The bytes the bricks of all open files may take together. 0: learnt at the start
>   // (api::EngineConfig::gpu_memory).
>   std::uint64_t gpu_memory = 0;
>   // Which solids are searched for a surface that passes through itself
>   // (api::EngineConfig::overlap_check).
>   brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
>   std::size_t most_bytes = std::size_t{512} << 20;  // of one file
> };
>
> class Service {
>  public:
>   explicit Service(const Config& config);
>   ~Service();  // stops
>   Service(const Service&) = delete;
>   Service& operator=(const Service&) = delete;
>
>   bool start();  // false: the port is taken. Answers come from threads of its own
>   void wait();   // until somebody calls stop()
>   void stop();
>
>   int port() const;
>   // Every request the service answers, as "METHOD path" with ID for a number.
>   const std::vector<std::string>& requests() const;
>   const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
>   std::string url() const;         // for the browser, with the key
>   std::string banner() const;      // what to print at the start: the link, and who sees what
>
>  private:
>   struct Impl;
>   std::unique_ptr<Impl> impl_;
> };
>
> // Why the service cannot listen on this address; empty when it can.
> std::string listen_problem(const std::string& address);
>
> }  // namespace fg::service
> ```
<!-- context:end -->

## Connections
- [[Config]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Service]] - `contains` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[servicemain.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344