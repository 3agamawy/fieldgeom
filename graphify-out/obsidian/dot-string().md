---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::string` · in [[part21.h]] · [include/fieldgeom/step/part21.h:122](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:122)

```cpp
  // For a String, Binary or Other value: its content.
  std::string_view string(const Value& v) const {
    return std::string_view(text).substr(v.span.first, v.span.count);
  }
```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readertext()]] - `calls` [INFERRED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `calls` [INFERRED]
- [[string_view_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records