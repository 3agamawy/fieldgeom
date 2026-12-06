---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "View Page Builder"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# ImportOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::ImportOptions` · in [[importer.h]] · [include/fieldgeom/io/importer.h:125](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:125)

```cpp
struct ImportOptions {
  std::uint64_t max_bytes = std::uint64_t{2} << 30;  // a larger file is refused
};
```
<!-- context:end -->

## Connections
- [[dot-import()_3]] - `references` [EXTRACTED]
- [[dot-import()_2]] - `references` [EXTRACTED]
- [[dot-read()_1]] - `references` [EXTRACTED]
- [[Engineimport()]] - `references` [EXTRACTED]
- [[Engineimport_file()]] - `references` [EXTRACTED]
- [[Engineload()]] - `references` [EXTRACTED]
- [[Engineload_file()]] - `references` [EXTRACTED]
- [[R9 the reader stops after a fixed amount of work per file and says so]] - `rationale_for` [INFERRED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[max_bytes_1]] - `defines` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder