---
source_file: "tests/scan_test.cpp"
type: "code"
community: "Community 366"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_366
---

# scan_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scan_test.cpp]] · [tests/scan_test.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scan_test.cpp:42)

```cpp
// The triangles of a shape, as a scan of it would give them.
fg::io::TriangleMesh scan_of(const Part& part, double cell) {
  fg::mesh::ExportOptions how;
  how.cell = cell;
  const fg::mesh::ExportMesh m =
      fg::mesh::export_mesh(*part.program, *part.evaluator, how, fg::null_job_context());
  EXPECT_TRUE(m.note.empty()) << m.note;
  return {m.points, m.triangles};
}
```
<!-- context:end -->

## Connections
- [[Part_5]] - `references` [EXTRACTED]
- [[TEST()_32]] - `calls` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[scan_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_366