---
source_file: "tests/export_test.cpp"
type: "code"
community: "Community 35"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# .mesh()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export_test.cpp]] · [tests/export_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:34)

```cpp
  ExportMesh mesh(double cell) const {
    fg::mesh::ExportOptions how;
    how.cell = cell;
    return fg::mesh::export_mesh(*program, *evaluator, how, fg::null_job_context());
  }
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `references` [EXTRACTED]
- [[Part_6]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35