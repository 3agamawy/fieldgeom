---
source_file: "apps/fg/view.h"
type: "code"
community: "Core Headers and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Headers_and_Tests
---

# view.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/view.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h) · 32 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// `fg view`: one imported model as a self-contained web page. The page holds the model's edges
// as polylines, the inspection report, and the script that draws and picks them. It loads
// nothing from anywhere, so it works offline. A client of the engine like any other: it sees
// the import result and nothing of the reader.
```

> [!abstract]- Full source (32 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // `fg view`: one imported model as a self-contained web page. The page holds the model's edges
> // as polylines, the inspection report, and the script that draws and picks them. It loads
> // nothing from anywhere, so it works offline. A client of the engine like any other: it sees
> // the import result and nothing of the reader.
> #pragma once
>
> #include <cstdint>
> #include <string>
>
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/io/report.h"
>
> namespace fg::cli {
>
> struct ViewStats {
>   double chord_tolerance = 0.0;       // mm: curved edges are drawn within this of the curve
>   std::uint64_t edges = 0;            // of all parts, each counted once
>   std::uint64_t edges_not_drawn = 0;  // listed in the page and shown as a chord between ends
>   std::uint64_t segments = 0;         // straight pieces, of all parts, each part counted once
>   std::uint64_t instances = 0;        // how often a part is placed
>   bool instances_complete = true;     // false: the assembly has more than the page holds
> };
>
> // The data the page draws, as JSON.
> std::string view_model_json(const io::ImportResult& r, const io::ModelExtent& extent,
>                             ViewStats& stats);
> // The whole page.
> std::string view_page(const io::ImportResult& r, const io::ModelExtent& extent, ViewStats& stats);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[ViewStats]] - `contains` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[string_29]] - `imports` [EXTRACTED]
- [[view.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Headers_and_Tests