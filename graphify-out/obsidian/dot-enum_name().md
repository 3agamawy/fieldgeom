---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .enum_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::enum_name` · in [[part21.h]] · [include/fieldgeom/step/part21.h:120](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:120)

```cpp
  // For an Enum value: its name without the full stops.
  std::string_view enum_name(const Value& v) const { return names[v.aux]; }
```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readerenum_text()]] - `calls` [INFERRED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `calls` [INFERRED]
- [[string_view_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records