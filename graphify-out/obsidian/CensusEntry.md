---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Entity Census Entries"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Census_Entries
---

# CensusEntry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::CensusEntry` · in [[importer.h]] · [include/fieldgeom/io/importer.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:84)

```cpp
// One line of the census: a type of the file and what became of its instances.
struct CensusEntry {
  std::string type;  // for an instance written with several type names: the names joined by '+'
  Treatment treatment = Treatment::Unknown;  // what the importer does with this type as a rule
  std::string kind;  // what the type is, in a few words: "tessellated geometry". May be empty
  std::uint64_t count = 0;
  std::uint64_t used = 0;      // read into the result
  std::uint64_t ignored = 0;   // left out by a stated rule
  std::uint64_t reported = 0;  // could not be used: covered by a diagnostic
};
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - `implements` [INFERRED]
- [[P1.9 census, accounting, diagnostics]] - `implements` [INFERRED]
- [[Treatment]] - `references` [EXTRACTED]
- [[count_1]] - `defines` [EXTRACTED]
- [[ignored_1]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[kind_3]] - `defines` [EXTRACTED]
- [[reported_1]] - `defines` [EXTRACTED]
- [[string_20]] - `references` [EXTRACTED]
- [[treatment_1]] - `defines` [EXTRACTED]
- [[type_1]] - `defines` [EXTRACTED]
- [[uint64_t_14]] - `references` [EXTRACTED]
- [[used_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Census_Entries