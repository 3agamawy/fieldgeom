---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 130"
location: "L240"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_130
---

# write_curvature()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:240](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:240)

```cpp
// The two curvatures in words: a radius where the surface bends, "straight" where it does not.
void write_curvature(const query::Curvature& c, std::string& out) {
  if (!c.found) {
    out += "curvature  none: " + c.why + "\n";
    return;
  }
  const auto bend_text = [](double k) {
    if (k == 0.0) return std::string("straight");
    char buffer[64];
    std::snprintf(buffer, sizeof buffer, "%.17g 1/mm, radius %.17g mm", k,
                  query::Curvature::radius(k));
    return std::string(buffer);
  };
  out += "curvature  k1 " + bend_text(c.k1) + "\n";
  out += "           k2 " + bend_text(c.k2) + "\n";
  out += std::string("           by ") + query::to_string(c.by) + ", " +
         std::to_string(c.evaluations) + " evaluation(s) of one face, record " + to_text(c.patch) +
         "\n";
}
```
<!-- context:end -->

## Connections
- [[Curvature_2]] - `references` [EXTRACTED]
- [[probe()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_130