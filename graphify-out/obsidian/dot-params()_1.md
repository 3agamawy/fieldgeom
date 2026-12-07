---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .params()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::params` · in [[part21.h]] · [include/fieldgeom/step/part21.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:106)

```cpp
  std::span<const Value> params(const Record& r) const {
    return {values.data() + r.first, r.count};
  }
```
<!-- context:end -->

## Connections
- [[dot-for_each_ref()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readerget()]] - `calls` [INFERRED]
- [[Record]] - `references` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]
- [[to_text()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records