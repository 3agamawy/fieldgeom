---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Community 239"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# .string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::string` · in [[part21.h]] · [include/fieldgeom/step/part21.h:124](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:124)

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
- [[string_view_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239