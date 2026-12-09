---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 7"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# .swept()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::swept` · in [[reader_impl.h]] · [src/step/reader_impl.h:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:174)

```cpp
  // The curve and the axis of a surface of revolution or of extrusion. False after reporting.
  bool swept(Inst surface, std::string_view face_text, brep::Surface& out);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7