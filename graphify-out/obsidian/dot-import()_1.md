---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Import Job Internals"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Import_Job_Internals
---

# .import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Importer::import` · in [[importer.h]] · [include/fieldgeom/io/importer.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:146)

```cpp
  virtual ImportResult import(ByteSource& source, const ImportOptions& options,
                              JobContext& job) const = 0;
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [INFERRED]
- [[Importer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Import_Job_Internals