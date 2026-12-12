---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 295"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanReport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanReport` · in [[checks.h]] · [include/fieldgeom/api/checks.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h:43)

```cpp
struct ScanReport {
  scan::ReadOut read_out;   // certified deviations apart from lower bounds and unknowns
  scan::Coverage coverage;  // the other way round: how much of each face the scan shows
  double spacing = 0.0;     // the one that was used
};
```
<!-- context:end -->

## Connections
- [[Coverage_2]] - `references` [EXTRACTED]
- [[ReadOut]] - `references` [EXTRACTED]
- [[ScanJobImpl]] - `references` [EXTRACTED]
- [[ScanJobreport()]] - `references` [EXTRACTED]
- [[checks.h]] - `contains` [EXTRACTED]
- [[coverage_3]] - `defines` [EXTRACTED]
- [[read_out]] - `defines` [EXTRACTED]
- [[scan_report()]] - `references` [EXTRACTED]
- [[spacing_2]] - `defines` [EXTRACTED]
- [[write_json()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295