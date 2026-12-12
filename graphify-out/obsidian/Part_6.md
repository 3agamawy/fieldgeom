---
source_file: "tests/export_test.cpp"
type: "code"
community: "Community 35"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export_test.cpp]] · [tests/export_test.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:31)

```cpp
struct Part {
  std::shared_ptr<const fg::compile::Program> program;
  std::unique_ptr<fg::eval::Evaluator> evaluator;
  ExportMesh mesh(double cell) const {
    fg::mesh::ExportOptions how;
    how.cell = cell;
    return fg::mesh::export_mesh(*program, *evaluator, how, fg::null_job_context());
  }
};
```
<!-- context:end -->

## Connections
- [[dot-mesh()_1]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[evaluator_4]] - `defines` [EXTRACTED]
- [[export_test.cpp]] - `contains` [EXTRACTED]
- [[made()_2]] - `references` [EXTRACTED]
- [[program_11]] - `defines` [EXTRACTED]
- [[shared_ptr_37]] - `references` [EXTRACTED]
- [[unique_ptr_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35