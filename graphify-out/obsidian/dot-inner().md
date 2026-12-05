---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L118"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Exchange-File_Records
---

# .inner()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::inner` · in [[part21.h]] · [include/fieldgeom/step/part21.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:118)

```cpp
  const Value& inner(const Value& typed) const { return values[typed.span.first]; }
```
<!-- context:end -->

## Connections
- [[dot-for_each_ref()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Readernumber()]] - `calls` [INFERRED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Exchange-File_Records