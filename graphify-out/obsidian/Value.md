---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Community 239"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# Value

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Value` · in [[part21.h]] · [include/fieldgeom/step/part21.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:50)

```cpp
struct Value {
  ValueKind kind = ValueKind::Omitted;
  std::uint32_t aux = 0;
  union {
    std::int64_t integer;
    double real;
    std::uint64_t ref;
    ValueSpan span;
  };
  Value() : ref(0) {}
};
```
<!-- context:end -->

## Connections
- [[dot-Value()_2]] - `method` [EXTRACTED]
- [[dot-enum_name()]] - `references` [EXTRACTED]
- [[dot-inner()]] - `references` [EXTRACTED]
- [[dot-items()_1]] - `references` [EXTRACTED]
- [[dot-params()_1]] - `references` [EXTRACTED]
- [[dot-push()_1]] - `references` [EXTRACTED]
- [[dot-string()_1]] - `references` [EXTRACTED]
- [[dot-target()_1]] - `references` [EXTRACTED]
- [[dot-type_name()]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[Parser_1]] - `references` [EXTRACTED]
- [[Readerenum_text()]] - `references` [EXTRACTED]
- [[Readerflag()]] - `references` [EXTRACTED]
- [[Readerfollow_item()]] - `references` [EXTRACTED]
- [[Readerget()]] - `references` [EXTRACTED]
- [[Readerlist()]] - `references` [EXTRACTED]
- [[Readernumber()]] - `references` [EXTRACTED]
- [[Readertarget()]] - `references` [EXTRACTED]
- [[Readertext()]] - `references` [EXTRACTED]
- [[ValueKind]] - `references` [EXTRACTED]
- [[append_value()]] - `references` [EXTRACTED]
- [[aux]] - `defines` [EXTRACTED]
- [[kind_18]] - `defines` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[to_text()]] - `references` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239