---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 7"
location: "L168"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# .knots_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::knots_of` · in [[reader_impl.h]] · [src/step/reader_impl.h:168](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:168)

```cpp
  // The knots of a B-spline curve or of a surface in one of its two directions, for `count`
  // control points. False after reporting why they cannot be used.
  bool knots_of(Inst i, Attr multiplicities, Attr knots, std::size_t count, std::int64_t degree,
                std::string_view effect, std::vector<double>& out);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerspline()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7