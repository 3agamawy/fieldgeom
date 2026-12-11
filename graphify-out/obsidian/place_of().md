---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# place_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:71)

```cpp
Place place_of(const JsonValue& v, const std::string& what) {
  const std::vector<double> n = numbers(&v, what);
  if (n.size() != 3 && n.size() != 6) throw Wrong{what + " is not three numbers, or six"};
  Place p;
  p.at = {n[0], n[1], n[2]};
  if (n.size() == 6) {
    const Vec3 a{n[3], n[4], n[5]};
    if (!(norm(a) > 1e-9)) throw Wrong{what + " has no direction"};
    p.axis = (1.0 / norm(a)) * a;
  }
  return p;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[Place_2]] - `references` [EXTRACTED]
- [[add_motion()]] - `calls` [EXTRACTED]
- [[numbers()]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97