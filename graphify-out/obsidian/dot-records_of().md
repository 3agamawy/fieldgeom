---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L103"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Exchange-File_Records
---

# .records_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile::records_of` · in [[part21.h]] · [include/fieldgeom/step/part21.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:103)

```cpp
  std::span<const Record> records_of(const Instance& i) const {
    return {records.data() + i.first_record, i.record_count};
  }
```
<!-- context:end -->

## Connections
- [[dot-account()]] - `calls` [INFERRED]
- [[dot-for_each_ref()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `method` [EXTRACTED]
- [[Instance]] - `references` [EXTRACTED]
- [[ReaderReader()]] - `calls` [INFERRED]
- [[Readerget()]] - `calls` [INFERRED]
- [[Readeris()]] - `calls` [INFERRED]
- [[Readeris_view()]] - `calls` [INFERRED]
- [[Readerrole()]] - `calls` [INFERRED]
- [[Readertype_text()]] - `calls` [INFERRED]
- [[Record]] - `references` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[to_text()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Exchange-File_Records