---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:46)

```cpp
// A part that was designed here.
int shape(const api::Scene& scene, bool equation, bool checking, std::string& out) {
  const graph::Fingerprint print = graph::fingerprint(scene.graph, scene.root);
  out += "  " + (print.code.empty() ? std::string("(no code)") : print.code);
  int code = print.complete ? 0 : 2;
  if (!print.complete) out += "  INCOMPLETE: " + print.missing;
  if (checking && print.complete) {
    std::mt19937_64 rng(1);
    bool same = true;
    for (int i = 0; i < 5; ++i) {
      const Frame3 f = any_place(rng);
      graph::Graph moved = scene.graph;
      const graph::NodeId at = moved.add(graph::Kind::Transform, {scene.root},
                                         {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z,
                                          f.y.x, f.y.y, f.y.z, f.z.x, f.z.y, f.z.z});
      // Twice the same size, half the size again: the move goes down into every piece.
      const graph::NodeId twice = moved.add(graph::Kind::Scale, {at}, {2.0});
      const graph::NodeId again = moved.add(graph::Kind::Scale, {twice}, {0.5});
      same = same && graph::fingerprint(moved, at).code == print.code &&
             graph::fingerprint(moved, again).code == print.code;
    }
    out += same ? "  moves checked" : "  FAILED: another code after a move";
    code = same ? code : 1;
  }
  out += "\n";
  if (equation && !print.formula.empty()) {
    out += "\n" + print.formula;
    if (!print.place.empty()) out += "# The part is " + print.place + ".\n";
    out += "\n";
  }
  return code;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[Scene_14]] - `references` [EXTRACTED]
- [[any_place()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[fingerprint_lines()]] - `calls` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186