---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Diagnostic Severity"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Importer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Importer` · in [[importer.h]] · [include/fieldgeom/io/importer.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:140)

```cpp
class Importer {
 public:
  virtual ~Importer() = default;
  virtual ImporterInfo info() const = 0;
  // Cheap: looks at the beginning of the source only.
  virtual Probe probe(ByteSource& source) const = 0;
  virtual ImportResult import(ByteSource& source, const ImportOptions& options,
                              JobContext& job) const = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-import()_1]] - `method` [EXTRACTED]
- [[dot-info()_1]] - `method` [EXTRACTED]
- [[dot-probe()]] - `method` [EXTRACTED]
- [[dot-~Importer()]] - `method` [EXTRACTED]
- [[ImporterRegistry]] - `references` [EXTRACTED]
- [[ImporterRegistryadd()]] - `references` [EXTRACTED]
- [[ImporterRegistryfind()]] - `references` [EXTRACTED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `implements` [EXTRACTED]
- [[StepImporter]] - `inherits` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[make_importer()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity