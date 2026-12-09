---
source_file: "apps/fg/probe.h"
type: "code"
community: "Community 310"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# probe.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/probe.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.h) · 27 lines

Recent commits:

- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons
- 2026-12-05 · `bd4f6bebe` · fg probe: the signed distance to a model at a point, or at a file of points

Opening comment:

```cpp
// `fg probe`: the field of a model at given points.
```

> [!abstract]- Full source (27 lines)
> ```cpp
> // `fg probe`: the field of a model at given points.
> #pragma once
>
> #include <optional>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/query/query.h"
>
> namespace fg::cli {
>
> // Usage:
> //   fg probe <file> <x> <y> <z> [--json]
> //   fg probe <file> --points <file> [--json]
> // Coordinates are in millimetres, in the model's own frame. A points file holds one point per
> // line: three numbers separated by spaces, tabs, commas or semicolons. Empty lines and lines
> // that begin with '#' are skipped.
> int probe(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> // One answer as an object: the numbers with every bit, and the face in the words of the file.
> void sample_json(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
>                  const std::optional<query::Closest>& closest, JsonWriter& w);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[optional_2]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310