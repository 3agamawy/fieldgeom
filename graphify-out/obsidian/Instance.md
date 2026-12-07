---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Instance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Instance` · in [[part21.h]] · [include/fieldgeom/step/part21.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:67)

```cpp
struct Instance {
  std::uint64_t id = 0;
  std::uint32_t line = 0;          // the line its "#id" stands on, from 1
  std::uint32_t first_record = 0;  // records[first_record .. first_record + record_count)
  std::uint32_t record_count = 0;
  bool complex = false;  // written as "( A(...) B(...) )": several types in one instance
};
```
<!-- context:end -->

## Connections
- [[dot-records_of()]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[complex]] - `defines` [EXTRACTED]
- [[first_record]] - `defines` [EXTRACTED]
- [[id_12]] - `defines` [EXTRACTED]
- [[line_2]] - `defines` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[record_count]] - `defines` [EXTRACTED]
- [[to_text()]] - `references` [EXTRACTED]
- [[uint32_t_31]] - `references` [EXTRACTED]
- [[uint64_t_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records