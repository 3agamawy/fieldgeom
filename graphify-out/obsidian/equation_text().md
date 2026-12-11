---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L456"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# equation_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:456](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:456)

```cpp
std::string equation_text(const Model& m, const Fingerprint& print) {
  std::string t = "fieldgeom fingerprint 1\ncode " + print.code + "\nstatus " +
                  (print.complete ? "complete" : "INCOMPLETE: " + print.missing) + "\n" + kMeaning;
  for (std::size_t i = 0; i < m.vertices.size(); ++i) {
    t += "V" + std::to_string(i + 1) + " = " + place(m.vertices[i].point) + "\n";
  }
  for (std::size_t i = 0; i < m.edges.size(); ++i) {
    t += "E" + std::to_string(i + 1) + " = " + edge_text(m, m.edges[i]) + "\n";
  }
  for (std::size_t i = 0; i < m.faces.size(); ++i) {
    t += "F" + std::to_string(i + 1) + " = " + surface_text(m, m.faces[i]) + " :";
    bool first = true;
    for (const Loop& l : m.faces[i].loops) {
      t += first ? "" : " |";
      first = false;
      for (const CoEdge& c : l.coedges) {
        t += (c.reversed ? " -E" : " E") + std::to_string(c.edge < m.edges.size() ? c.edge + 1 : 0);
      }
      if (l.coedges.empty()) {
        t += " V" + std::to_string(l.vertex < m.vertices.size() ? l.vertex + 1 : 0);
      }
    }
    t += "\n";
  }
  for (const Shell& s : m.solids[0].shells) {
    t += s.is_void ? "cavity =" : "shell =";
    for (const std::uint32_t f : s.faces) t += " F" + std::to_string(f + 1);
    t += "\n";
  }
  return t;
}
```
<!-- context:end -->

## Connections
- [[Fingerprint_4]] - `references` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[edge_text()]] - `calls` [EXTRACTED]
- [[fingerprint()_2]] - `calls` [INFERRED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[string_62]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243