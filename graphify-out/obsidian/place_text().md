---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 187"
location: "L375"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# place_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:375](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:375)

```cpp
std::string place_text(const Frame3& f) {
  const auto vec = [](Vec3 v) {
    return "(" + number(v.x) + ", " + number(v.y) + ", " + number(v.z) + ")";
  };
  std::string out;
  if (norm(f.x - Vec3{1, 0, 0}) + norm(f.y - Vec3{0, 1, 0}) + norm(f.z - Vec3{0, 0, 1}) > 1e-12) {
    out = "turned, with its axes along " + vec(f.x) + ", " + vec(f.y) + " and " + vec(f.z);
  }
  if (norm(f.origin) > 1e-9)
    out += (out.empty() ? "moved by " : ", then moved by ") + vec(f.origin);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[norm()_4]] - `calls` [INFERRED]
- [[number()_3]] - `calls` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187