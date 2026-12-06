---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .target()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::target` · in [[part21.h]] · [include/fieldgeom/step/part21.h:129](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:129)

```cpp
  // For a Ref value: index into `instances` of the instance it names, or -1.
  std::int64_t target(const Value& v) const {
    return v.kind == ValueKind::Ref ? static_cast<std::int64_t>(v.aux) - 1 : -1;
  }
```
<!-- context:end -->

## Connections
- [[dot-for_each_ref()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readertarget()]] - `calls` [INFERRED]
- [[Value]] - `references` [EXTRACTED]
- [[int64_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records