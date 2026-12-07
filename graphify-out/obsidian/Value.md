---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Value

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Value` · in [[part21.h]] · [include/fieldgeom/step/part21.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:45)

```cpp
// One parameter. 16 bytes. Which members are meaningful depends on `kind`:
//   Integer  integer            Real    real             Ref    ref (the id), aux (see target())
//   String, Binary, Other       span: offset and length in ExchangeFile::text
//   Enum     aux: index into ExchangeFile::names
//   List     span: first element and element count in ExchangeFile::values
//   Typed    aux: index of the keyword in names. span.first: index of its parameter in values
struct Value {
  ValueKind kind = ValueKind::Omitted;
  std::uint32_t aux = 0;
  union {
    std::int64_t integer;
    double real;
    std::uint64_t ref;
    struct {
      std::uint32_t first;
      std::uint32_t count;
    } span;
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
- [[dot-push()]] - `references` [EXTRACTED]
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
- [[kind_14]] - `defines` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[to_text()]] - `references` [EXTRACTED]
- [[uint32_t_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records