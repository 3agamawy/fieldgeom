---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Record

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Record` · in [[part21.h]] · [include/fieldgeom/step/part21.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:61)

```cpp
// "KEYWORD( parameters )".
struct Record {
  std::uint32_t type = 0;   // index into ExchangeFile::names
  std::uint32_t first = 0;  // its parameters are values[first .. first + count)
  std::uint32_t count = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-ent()]] - `references` [EXTRACTED]
- [[dot-list_param()]] - `references` [EXTRACTED]
- [[dot-params()_1]] - `references` [EXTRACTED]
- [[dot-records_of()]] - `references` [EXTRACTED]
- [[dot-string_param()]] - `references` [EXTRACTED]
- [[dot-type_name()]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[count_10]] - `defines` [EXTRACTED]
- [[first_5]] - `defines` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[type_1]] - `defines` [EXTRACTED]
- [[uint32_t_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records