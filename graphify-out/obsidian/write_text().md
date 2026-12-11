---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 130"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_130
---

# write_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:132](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:132)

```cpp
void write_text(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
                const std::optional<query::Closest>& closest, std::string& out) {
  const Named n = name(scene, s);
  out += "point " + text_of(p) + " mm\n";
  out += "  value        " + text_of(s.value) + " mm, " + side_of(s) + "\n";
  out += "  error bound  " + text_of(s.error_bound) + " mm\n";
  out += std::string("  status       ") + eval::to_string(s.status) + "\n";
  out += "  gradient     " + text_of(s.gradient) + "\n";
  if (!s.patch.none()) {
    const char* role = role_name(s.patch.role());
    out += "  face id      " + to_text(s.patch) + " (" + (role != nullptr ? role : "?") + ")\n";
  }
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
    out += ", face " + std::to_string(s.patch.face()) + "\n";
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
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-none()]] - `calls` [INFERRED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[Closest]] - `references` [EXTRACTED]
- [[Sample_7]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[name()]] - `calls` [EXTRACTED]
- [[optional_2]] - `references` [EXTRACTED]
- [[probe()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[role_name()]] - `calls` [INFERRED]
- [[side_of()]] - `calls` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]
- [[text_of()_1]] - `calls` [EXTRACTED]
- [[to_text()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_130