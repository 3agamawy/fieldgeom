---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L109"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Exchange-File_Records
---

# .type_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::type_name` · in [[part21.h]] · [include/fieldgeom/step/part21.h:109](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:109)

```cpp
  std::string_view type_name(const Record& r) const { return names[r.type]; }
```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readeris_view()]] - `calls` [INFERRED]
- [[Readerrole()]] - `calls` [INFERRED]
- [[Readertype_text()]] - `calls` [INFERRED]
- [[Record]] - `references` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `calls` [INFERRED]
- [[string_view_13]] - `references` [EXTRACTED]
- [[to_text()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Exchange-File_Records