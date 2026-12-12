---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 402"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_402
---

# .creases()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:41)

```cpp
  fg::mesh::Creases creases(double cell) const {
    fg::mesh::ExportOptions how;
    how.cell = cell;
    const fg::mesh::ExportMesh m =
        fg::mesh::export_mesh(*program, *evaluator, how, fg::null_job_context());
    EXPECT_TRUE(m.note.empty()) << m.note;
    return fg::mesh::creases(*program, *evaluator, m);
  }
```
<!-- context:end -->

## Connections
- [[Creases]] - `references` [EXTRACTED]
- [[Part_4]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_402