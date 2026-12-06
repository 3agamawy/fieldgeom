---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Diagnostic Severity"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .placement_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placement_frame` · in [[reader_impl.h]] · [src/step/reader_impl.h:190](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:190)

```cpp
  enum class Placement : std::uint8_t { Ok, Unsupported, Failed };  // the last two: reported
  Placement placement_frame(Inst item, const Context& c, Frame3& out);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity