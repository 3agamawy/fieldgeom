---
source_file: "include/fieldgeom/io/stl.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# stl.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/io/stl.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/stl.h) · 28 lines

Recent commits:

- 2026-12-08 · `0845ddc94` · io: read STL scans, text and binary

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// STL files, text and binary. They are read for comparing a mesh with a field, not as models: an
// STL states no units, so its numbers are taken as millimetres.
```

> [!abstract]- Full source (28 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // STL files, text and binary. They are read for comparing a mesh with a field, not as models: an
> // STL states no units, so its numbers are taken as millimetres.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/core/vec.h"
>
> namespace fg::io {
>
> struct TriangleMesh {
>   std::vector<Vec3> points;              // corners at the same place are one
>   std::vector<std::uint32_t> triangles;  // three corners each
> };
>
> // False, with `why`, when it is not an STL or is cut short.
> bool read_stl(std::string_view bytes, TriangleMesh& out, std::string& why);
>
> // Cuts triangles until no side is longer than `longest`, or until there are `most` of them. The
> // new corners lie on the old sides and no point of the mesh moves.
> void refine(TriangleMesh& mesh, double longest, std::size_t most);
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[TriangleMesh]] - `contains` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[compare.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[export_test.cpp]] - `imports` [EXTRACTED]
- [[scan_test.cpp]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[stl.cpp]] - `imports` [EXTRACTED]
- [[stl_test.cpp]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344