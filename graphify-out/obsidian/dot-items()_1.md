---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .items()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::items` · in [[part21.h]] · [include/fieldgeom/step/part21.h:112](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:112)

```cpp
  // For a List value: its elements. For anything else: empty.
  std::span<const Value> items(const Value& v) const {
    if (v.kind != ValueKind::List) return {};
    return {values.data() + v.span.first, v.span.count};
  }
```
<!-- context:end -->

## Connections
- [[dot-for_each_ref()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readerlist()]] - `calls` [INFERRED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `calls` [INFERRED]
- [[span_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records