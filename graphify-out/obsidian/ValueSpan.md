---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Community 239"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# ValueSpan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ValueSpan` · in [[part21.h]] · [include/fieldgeom/step/part21.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:45)

```cpp
// One parameter. 16 bytes. Which members are meaningful depends on `kind`:
//   Integer  integer            Real    real             Ref    ref (the id), aux (see target())
//   String, Binary, Other       span: offset and length in ExchangeFile::text
//   Enum     aux: index into ExchangeFile::names
//   List     span: first element and element count in ExchangeFile::values
//   Typed    aux: index of the keyword in names. span.first: index of its parameter in values
struct ValueSpan {
  std::uint32_t first;
  std::uint32_t count;
};
```
<!-- context:end -->

## Connections
- [[count_8]] - `defines` [EXTRACTED]
- [[first_9]] - `defines` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239