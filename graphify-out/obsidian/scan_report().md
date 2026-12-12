---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 295"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# scan_report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:95)

```cpp
// -------------------------------------------------------------------------------------- scan
ScanReport scan_report(std::span<const eval::Sample> samples, const io::TriangleMesh& scan,
                       const view::WitnessCache& points, const ScanOptions& options) {
  ScanReport r;
  r.read_out = scan::read_out(samples);
  r.spacing = points.cells.size;
  std::vector<Vec3> places;
  std::vector<PatchId> faces;
  std::vector<Vec3> normals;
  places.reserve(points.points.size());
  faces.reserve(points.points.size());
  normals.reserve(points.points.size());
  for (const view::Witness& w : points.points) {
    places.push_back(w.point);
    faces.push_back(w.patch);
    normals.push_back(w.normal);
  }
  const double reach = options.reach > 0.0 ? options.reach : r.spacing;
  // With the normals: a face the scan never saw is not counted as shown along its edges.
  r.coverage = scan::coverage(places, faces, scan, reach, normals);
  return r;
}
```
<!-- context:end -->

## Connections
- [[dot-run()_12]] - `calls` [INFERRED]
- [[Sample_25]] - `references` [EXTRACTED]
- [[ScanOptions]] - `references` [EXTRACTED]
- [[ScanReport]] - `references` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[span_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295