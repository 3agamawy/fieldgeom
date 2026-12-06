---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Exchange-File Records"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .type_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::type_text` · in [[reader_impl.h]] · [src/step/reader_impl.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:127)

```cpp
  std::string type_text(Inst i) const;  // "ADVANCED_FACE", or "A+B+C" for several type names
```
<!-- context:end -->

## Connections
- [[dot-account()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readerdiag()]] - `calls` [EXTRACTED]
- [[Readerlabel()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records