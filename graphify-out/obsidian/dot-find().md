---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImporterRegistry::find` · in [[engine.h]] · [include/fieldgeom/api/engine.h:113](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:113)

```cpp
  // The importer for a source: the first that recognizes its content, else the first that
  // lists the extension of its name. Null when there is none.
  const io::Importer* find(io::ByteSource& source) const;
```
<!-- context:end -->

## Connections
- [[ImporterRegistry]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission