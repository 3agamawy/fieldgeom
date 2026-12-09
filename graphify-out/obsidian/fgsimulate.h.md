---
source_file: "apps/fg/simulate.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# fg/simulate.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/simulate.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.h) · 15 lines

Recent commits:

- 2026-12-08 · `68ff55b4a` · fg simulate: does a tool come too close to a part or its fixture?

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// `fg simulate`: motions of a tool around a part and its fixture.
```

> [!abstract]- Full source (15 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // `fg simulate`: motions of a tool around a part and its fixture.
> #pragma once
>
> #include <string>
> #include <vector>
>
> namespace fg::cli {
>
> // Exit codes: 0 every motion is clear, 1 wrong input, 2 the engine could not do it, 3 not all
> // clear.
> int simulate(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[simulate.cpp]] - `imports` [EXTRACTED]
- [[string_111]] - `imports` [EXTRACTED]
- [[vector_117]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225