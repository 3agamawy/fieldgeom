---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L317"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# turn_loops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:317](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:317)

```cpp
// Two loops that share an edge agree when they run along it in opposite directions. A loop on a
// sphere or a torus bounds two pieces of it, and its direction alone says which of them is the
// face, so nothing about the face itself shows that the direction is wrong. Such loops are turned
// round when they run against every other loop they meet, and those lie on surfaces that leave them
// no choice, among them a plane whose loops fit its normal. Where both sides of a disagreement
// could turn, or neither, nothing is changed. Returns how many loops were turned.
std::uint32_t turn_loops(Model& m, const Shell& shell, double area_noise, Scratch& s,
                         Diagnostics& diags) {
  if (!any_same_way(m, shell, s)) return 0;
  struct Entry {
    std::uint32_t face = 0;
    std::uint32_t loop = 0;
    bool free = false;
  };
  struct Use {
    std::uint32_t edge = 0;
    std::uint32_t loop = 0;
    bool reversed = false;
  };
  struct Link {
    std::uint32_t to = 0;
    bool agree = false;
  };
  std::vector<Entry> loops;
  std::vector<Use> uses;
  for (const std::uint32_t fi : shell.faces) {
    if (fi >= m.faces.size()) continue;
    const Face& face = m.faces[fi];
    const SurfaceKind kind =
        face.surface < m.surfaces.size() ? m.surfaces[face.surface].kind : SurfaceKind::Unsupported;
    const bool free = face.complete && (kind == SurfaceKind::Sphere || kind == SurfaceKind::Torus);
    for (std::uint32_t l = 0; l < face.loops.size(); ++l) {
      for (const CoEdge& ce : face.loops[l].coedges) {
        if (!valid(m, ce)) continue;
        uses.push_back({ce.edge, static_cast<std::uint32_t>(loops.size()), ce.reversed});
      }
      loops.push_back({fi, l, free});
    }
  }
  std::stable_sort(uses.begin(), uses.end(),
                   [](const Use& a, const Use& b) { return a.edge < b.edge; });
  std::vector<std::vector<Link>> links(loops.size());
  for (std::size_t i = 0; i < uses.size();) {
    std::size_t end = i + 1;
    while (end < uses.size() && uses[end].edge == uses[i].edge) ++end;
    if (end - i == 2) {
      const Use& a = uses[i];
      const Use& b = uses[i + 1];
      links[a.loop].push_back({b.loop, a.reversed != b.reversed});
      links[b.loop].push_back({a.loop, a.reversed != b.reversed});
    }
    i = end;
  }
  std::uint32_t turned = 0;
  std::vector<int> way(loops.size(), -1);  // 0 or 1 for the two directions within a group
  for (std::uint32_t start = 0; start < loops.size(); ++start) {
    if (way[start] >= 0) continue;
    way[start] = 0;
    std::vector<std::uint32_t> group{start};
    bool sound = true;
    bool some[2] = {false, false};
    bool fixed[2] = {false, false};
    for (std::size_t k = 0; k < group.size(); ++k) {
      const std::uint32_t at = group[k];
      some[way[at]] = true;
      fixed[way[at]] = fixed[way[at]] || !loops[at].free;
      for (const Link& link : links[at]) {
        const int expected = link.agree ? way[at] : 1 - way[at];
        if (way[link.to] < 0) {
          way[link.to] = expected;
          group.push_back(link.to);
        }
        sound = sound && way[link.to] == expected;
      }
    }
    if (!sound || !some[0] || !some[1] || fixed[0] == fixed[1]) continue;
    const int wrong = fixed[0] ? 1 : 0;
    bool fits = false;
    for (const std::uint32_t at : group) {
      const Face& face = m.faces[loops[at].face];
```
*… 26 more lines: [src/brep/check.cpp:311-416](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:311)*
<!-- context:end -->

## Connections
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[Scratch_2]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[any_same_way()]] - `calls` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]
- [[ref()]] - `calls` [EXTRACTED]
- [[uint32_t_6]] - `references` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117