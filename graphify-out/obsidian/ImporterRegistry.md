---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# ImporterRegistry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImporterRegistry` · in [[engine.h]] · [include/fieldgeom/api/engine.h:107](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:107)

```cpp
class ImporterRegistry {
 public:
  void add(std::unique_ptr<io::Importer> importer);
  std::vector<io::ImporterInfo> list() const;
  // The importer for a source: the first that recognizes its content, else the first that
  // lists the extension of its name. Null when there is none.
  const io::Importer* find(io::ByteSource& source) const;

 private:
  std::vector<std::unique_ptr<io::Importer>> importers_;
};
```
<!-- context:end -->

## Connections
- [[dot-add()_1]] - `method` [EXTRACTED]
- [[dot-find()]] - `method` [EXTRACTED]
- [[dot-importers()]] - `references` [EXTRACTED]
- [[dot-list()]] - `method` [EXTRACTED]
- [[dot-read()_1]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Enginecreate()]] - `references` [INFERRED]
- [[Importer]] - `references` [EXTRACTED]
- [[ImporterRegistryadd()]] - `method` [EXTRACTED]
- [[ImporterRegistryfind()]] - `method` [EXTRACTED]
- [[ImporterRegistrylist()]] - `method` [EXTRACTED]
- [[P1.10 engine facade, importer registry, import as a job]] - `implements` [INFERRED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[importers_]] - `defines` [EXTRACTED]
- [[unique_ptr_3]] - `references` [EXTRACTED]
- [[vector_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission