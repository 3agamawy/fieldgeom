---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Diagnostic Severity"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .src()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::src` · in [[reader_impl.h]] · [src/step/reader_impl.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:128)

```cpp
  std::string type_text(Inst i) const;  // "ADVANCED_FACE", or "A+B+C" for several type names
  std::string label(Inst i) const;      // "ADVANCED_FACE #12"
  SourceRef src(Inst i) const;          // for the model: id and a type name in static storage
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readeradd_occurrence()]] - `calls` [EXTRACTED]
- [[Readerbuild_part()]] - `calls` [EXTRACTED]
- [[Readercomponent_for_group()]] - `calls` [EXTRACTED]
- [[Readercomponent_for_product()]] - `calls` [EXTRACTED]
- [[Readercurve()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `calls` [EXTRACTED]
- [[Readerplaceholder_surface()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersolid()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity