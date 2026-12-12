---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 332"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_332
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:28)

```cpp
struct Part {
  std::shared_ptr<const fg::compile::Program> program;
  std::unique_ptr<fg::eval::Evaluator> evaluator;
  Body body() const { return {program.get(), evaluator.get()}; }
  std::vector<fg::view::Witness> points(double spacing) const {
    fg::view::WitnessOptions how;
    how.pieces = false;  // places to measure at, as the checks ask for them
    how.spacing = spacing;
    fg::view::WitnessCache cache =
        fg::view::witnesses(*program, *evaluator, how, fg::null_job_context());
    EXPECT_TRUE(cache.note.empty()) << cache.note;
    return std::move(cache.points);
  }
  fg::mesh::Creases creases(double cell) const {
    fg::mesh::ExportOptions how;
    how.cell = cell;
    const fg::mesh::ExportMesh m =
        fg::mesh::export_mesh(*program, *evaluator, how, fg::null_job_context());
    EXPECT_TRUE(m.note.empty()) << m.note;
    return fg::mesh::creases(*program, *evaluator, m);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-body()]] - `method` [EXTRACTED]
- [[dot-creases()]] - `method` [EXTRACTED]
- [[dot-points()_1]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[between()_1]] - `references` [EXTRACTED]
- [[box_at()]] - `references` [EXTRACTED]
- [[dfm_test.cpp]] - `contains` [EXTRACTED]
- [[evaluator_2]] - `defines` [EXTRACTED]
- [[made()]] - `references` [EXTRACTED]
- [[program_7]] - `defines` [EXTRACTED]
- [[shared_ptr_27]] - `references` [EXTRACTED]
- [[tray()]] - `references` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_332