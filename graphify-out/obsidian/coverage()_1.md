---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 454"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_454
---

# coverage()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:171)

```cpp
Coverage coverage(std::span<const Vec3> points, std::span<const PatchId> faces,
                  const io::TriangleMesh& scan, double reach, std::span<const Vec3> normals) {
  Coverage out;
  out.reach = reach;
  if (!(reach > 0.0) || !std::isfinite(reach)) {
    out.note = "the reach must be above 0";
    return out;
  }
  if (points.size() != faces.size()) {
    out.note = "every point needs its face";
    return out;
  }
  if (!normals.empty() && normals.size() != points.size()) {
    out.note = "every point needs its normal, or none has one";
    return out;
  }
  for (const std::uint32_t corner : scan.triangles) {
    if (corner >= scan.points.size()) {
      out.note = "the scan names a corner it does not have";
      return out;
    }
  }
  std::map<std::uint64_t, FaceCover> by_face;  // in the order of the bits
  const bool empty = scan.points.empty() || scan.triangles.size() < 3;
  std::optional<Grid> grid;
  if (!empty) grid.emplace(scan, reach);
  for (std::size_t i = 0; i < points.size(); ++i) {
    FaceCover& f = by_face[faces[i].bits];
    f.face = faces[i];
    ++f.points;
    if (grid.has_value() && grid->reaches(points[i], normals.empty() ? nullptr : &normals[i])) {
      ++f.covered;
    }
  }
  out.faces.reserve(by_face.size());
  for (const auto& [bits, f] : by_face) {
    out.faces.push_back(f);
    out.points += f.points;
    out.covered += f.covered;
    out.flagged += f.flagged() ? 1 : 0;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[compare.cpp]] - `contains` [EXTRACTED]
- [[span_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_454