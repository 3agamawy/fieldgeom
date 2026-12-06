---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::import` · in [[engine.h]] · [include/fieldgeom/api/engine.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:128)

```cpp
  // Starts reading a model and returns at once. The source is read on the job's own thread.
  std::unique_ptr<ImportJob> import(std::unique_ptr<io::ByteSource> source,
                                    const io::ImportOptions& options = {});
```
<!-- context:end -->

## Connections
- [[Engine]] - `method` [EXTRACTED]
- [[Engineimport_file()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission