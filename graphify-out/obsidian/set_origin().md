---
source_file: "src/core/own_frame.cpp"
type: "code"
community: "Community 155"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# set_origin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[own_frame.cpp]] · [src/core/own_frame.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/own_frame.cpp:46)

```cpp
void set_origin(OwnVectors& o, std::span<const Vec3> points, double radius) {
  for (const Vec3& p : points) o.origin = o.origin + p / static_cast<double>(points.size());
  o.reach = radius;
  for (const Vec3& p : points) o.reach = std::max(o.reach, norm(p - o.origin));
  if (!(o.reach > 0.0)) o.reach = 1.0;
  for (Pointer& p : o.pointers) p.v = o.reach * p.v;
  for (const Vec3& p : points) o.pointers.push_back({0, p - o.origin});
}
```
<!-- context:end -->

## Connections
- [[OwnVectors]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[norm()_4]] - `calls` [INFERRED]
- [[own_frame.cpp]] - `contains` [EXTRACTED]
- [[pointers_of()]] - `calls` [INFERRED]
- [[span_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155