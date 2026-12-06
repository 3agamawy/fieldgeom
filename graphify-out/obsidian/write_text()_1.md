---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Expected Shell Data"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# write_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:124)

```cpp
void write_text(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
                const std::optional<query::Closest>& closest, std::string& out) {
  const Named n = name(scene, s);
  out += "point " + text_of(p) + " mm\n";
  out += "  value        " + text_of(s.value) + " mm, " + side_of(s) + "\n";
  out += "  error bound  " + text_of(s.error_bound) + " mm\n";
  out += std::string("  status       ") + eval::to_string(s.status) + "\n";
  out += "  gradient     " + text_of(s.gradient) + "\n";
  if (n.part != nullptr) {
    out += "  part         \"" + n.part->name + "\"";
    if (n.part->model.solids.size() > 1) out += ", solid " + std::to_string(n.info.solid + 1);
    out += "\n";
  }
  if (n.face != nullptr) {
    out += "  face         #" + std::to_string(n.face->source.entity_id) + " " +
           std::string(n.face->source.entity_type) + ", " + n.surface;
    if (!n.face->name.empty()) out += ", \"" + n.face->name + "\"";
    out += "\n";
  }
  if (!n.occurrence.empty()) out += "  occurrence   " + n.occurrence + "\n";
  if (n.node != nullptr) {
    out += "  node         #" + std::to_string(n.node->id.v) + " " +
           std::string(graph::kind_name(n.node->kind));
    if (!n.node->name.empty()) out += " \"" + n.node->name + "\"";
    out += ", face " + std::to_string(s.patch.face) + "\n";
  }
  if (n.feature != nullptr) {
    out += "  feature      #" + std::to_string(n.feature->id.v) +
           (n.feature->name.empty() ? "" : " \"" + n.feature->name + "\"") + ", " + n.feature->kind;
    if (!n.owner.role.empty()) {
      out += ", face \"" + n.owner.role + "\"" +
             (n.owner.number > 1 ? " " + std::to_string(n.owner.number) : "");
    }
    out += "\n";
  }
  if (closest && closest->found) out += "  closest      " + text_of(closest->point) + "\n";
}
```
<!-- context:end -->

## Connections
- [[Closest]] - `references` [EXTRACTED]
- [[Sample_10]] - `references` [EXTRACTED]
- [[Scene_12]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[name()_1]] - `calls` [EXTRACTED]
- [[optional]] - `references` [EXTRACTED]
- [[probe()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[side_of()]] - `calls` [EXTRACTED]
- [[string_47]] - `references` [EXTRACTED]
- [[text_of()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data