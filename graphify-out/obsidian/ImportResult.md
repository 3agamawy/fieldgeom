---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Inspect Report Writer"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# ImportResult

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::ImportResult` · in [[importer.h]] · [include/fieldgeom/io/importer.h:115](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:115)

```cpp
struct ImportResult {
  FileInfo file;
  std::vector<Part> parts;
  Assembly assembly;
  std::vector<CensusEntry> census;  // sorted by type
  Accounting accounting;
  Diagnostics diagnostics;
  bool cancelled = false;  // the job was cancelled: the result is incomplete and must not be used
};
```
<!-- context:end -->

## Connections
- [[dot-import()_3]] - `references` [EXTRACTED]
- [[dot-import()_2]] - `references` [EXTRACTED]
- [[dot-read()_1]] - `references` [EXTRACTED]
- [[Accounting]] - `references` [EXTRACTED]
- [[Assembly]] - `references` [EXTRACTED]
- [[CensusEntry]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FileInfo]] - `references` [EXTRACTED]
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - `implements` [INFERRED]
- [[ImportJobImpl]] - `references` [EXTRACTED]
- [[ImportJobresult()]] - `references` [EXTRACTED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `implements` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Part]] - `references` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[ReaderReader()]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[accounting_1]] - `defines` [EXTRACTED]
- [[all_diagnostics()]] - `references` [EXTRACTED]
- [[assembly_1]] - `defines` [EXTRACTED]
- [[build_scene()]] - `references` [EXTRACTED]
- [[cancelled]] - `defines` [EXTRACTED]
- [[census]] - `defines` [EXTRACTED]
- [[count_at()]] - `references` [EXTRACTED]
- [[diagnostics_3]] - `defines` [EXTRACTED]
- [[expect_accounting()]] - `references` [EXTRACTED]
- [[expect_assembly()]] - `references` [EXTRACTED]
- [[expect_diagnostics()]] - `references` [EXTRACTED]
- [[file_2]] - `defines` [EXTRACTED]
- [[find_curve()]] - `references` [EXTRACTED]
- [[import()]] - `references` [EXTRACTED]
- [[import_step()]] - `references` [EXTRACTED]
- [[import_text()]] - `references` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[measure()]] - `references` [EXTRACTED]
- [[parts_1]] - `defines` [EXTRACTED]
- [[read()]] - `references` [EXTRACTED]
- [[read_model()]] - `references` [EXTRACTED]
- [[reference()]] - `references` [EXTRACTED]
- [[report_json()]] - `references` [EXTRACTED]
- [[report_of()]] - `references` [EXTRACTED]
- [[report_text()]] - `references` [EXTRACTED]
- [[spline_surface()]] - `references` [EXTRACTED]
- [[totals_of()]] - `references` [EXTRACTED]
- [[tower()]] - `references` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]
- [[view_model_json()]] - `references` [EXTRACTED]
- [[view_page()]] - `references` [EXTRACTED]
- [[walk()]] - `references` [EXTRACTED]
- [[write_census()]] - `references` [EXTRACTED]
- [[write_parts()]] - `references` [EXTRACTED]
- [[write_summary()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer