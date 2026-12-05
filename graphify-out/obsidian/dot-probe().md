---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Importer Interface"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Interface
---

# .probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Importer::probe` · in [[importer.h]] · [include/fieldgeom/io/importer.h:145](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:145)

```cpp
  // Cheap: looks at the beginning of the source only.
  virtual Probe probe(ByteSource& source) const = 0;
```
<!-- context:end -->

## Connections
- [[Importer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Interface