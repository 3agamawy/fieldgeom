---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Community 222"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# Diagnostic

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostic` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:27)

```cpp
struct Diagnostic {
  Severity severity = Severity::Info;
  std::string code;             // stable identifier, e.g. "step.syntax"
  std::uint64_t entity_id = 0;  // 0: not about one instance
  std::string entity_type;      // may be empty
  std::uint32_t line = 0;       // line in the file, from 1. 0: unknown
  std::string message;          // what was found
  std::string effect;           // what it means for the result
};
```
<!-- context:end -->

## Connections
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[dot-items()]] - `references` [EXTRACTED]
- [[Compiled]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Diagnosticsadd()]] - `references` [EXTRACTED]
- [[Graphvalidate()]] - `references` [EXTRACTED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `implements` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[Severity]] - `references` [EXTRACTED]
- [[check_node()]] - `references` [EXTRACTED]
- [[code_3]] - `defines` [EXTRACTED]
- [[diagnostic.h]] - `contains` [EXTRACTED]
- [[effect]] - `defines` [EXTRACTED]
- [[entity_id_1]] - `defines` [EXTRACTED]
- [[entity_type_1]] - `defines` [EXTRACTED]
- [[error()_1]] - `references` [EXTRACTED]
- [[error()]] - `references` [EXTRACTED]
- [[first()]] - `references` [EXTRACTED]
- [[line_4]] - `defines` [EXTRACTED]
- [[message_1]] - `defines` [EXTRACTED]
- [[severity_1]] - `defines` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]
- [[uint32_t_32]] - `references` [EXTRACTED]
- [[uint64_t_36]] - `references` [EXTRACTED]
- [[validate()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222