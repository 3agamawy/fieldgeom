---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# write_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:61)

```cpp
void write_text(const api::DfmReport& r, std::string& out) {
  if (!r.note.empty()) {
    out += "no answer: " + r.note + "\n";
    return;
  }
  switch (r.check) {
    case api::DfmCheck::Clearance: {
      const dfm::Clearance& c = r.clearance;
      out += std::string("the bodies are ") + dfm::to_string(c.relation) + "\n";
      if (c.relation == dfm::Relation::Apart) {
        out += "least distance: between " + text_of(c.least) + " and " + text_of(c.most) +
               " mm (certified)" + (c.reached ? "" : ", wider than the tolerance asked") + "\n";
      } else if (c.relation == dfm::Relation::Touching) {
        out += "least distance: at most " + text_of(c.most) +
               " mm, and 0 is not excluded (a bound only)\n";
      } else if (c.relation == dfm::Relation::Cutting) {
        out += "a point inside both: " + point_text(c.inside_both) + "\n";
      }
      if (!c.note.empty()) out += c.note + "\n";
      break;
    }
    case api::DfmCheck::Walls: {
      const dfm::Walls& w = r.walls;
      out += std::to_string(w.thin.size()) + " face(s) with a wall under " + text_of(w.under) +
             " mm, " + std::to_string(w.points) + " points looked at, " +
             std::to_string(w.skipped) + " not measured\n";
      for (const dfm::ThinWall& t : w.thin) {
        out += "  " + text_of(t.least) + " mm, within " + text_of(t.bound) + ", at " +
               point_text(t.at) + ", face " + to_text(t.face) + " to " + to_text(t.opposite) + "\n";
      }
      if (!w.note.empty()) out += w.note + "\n";
      break;
    }
    case api::DfmCheck::Corners: {
      const dfm::Corners& c = r.corners;
      out += std::to_string(c.corners.size()) + " inside corner(s), a tool of radius " +
             text_of(c.tool_radius) + " mm is refused at " + std::to_string(c.refused) + "\n";
      for (const dfm::Corner& k : c.corners) {
        out += std::string("  ") + (k.fits ? "fits   " : "refused") + " " +
               (k.sharp ? std::string("a sharp edge")
                        : "a round of radius " + text_of(k.radius) + " mm") +
               " at " + point_text(k.at) + ", face " + to_text(k.a) +
               (k.b.none() ? "" : " and " + to_text(k.b)) + "\n";
      }
      break;
    }
    case api::DfmCheck::Reach: {
      const dfm::Reach& reach = r.reach;
      out += std::to_string(reach.faces.size()) + " face(s), " + std::to_string(reach.unreached) +
             " not reached at all, " + std::to_string(reach.rays) + " lines followed\n";
      for (const dfm::FaceReach& f : reach.faces) {
        out += "  " + percent(f.share()) + " of " + std::to_string(f.points) + " points, face " +
               to_text(f.face) + "\n";
      }
      if (!reach.note.empty()) out += reach.note + "\n";
      break;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[DfmReport]] - `references` [EXTRACTED]
- [[dfm()_1]] - `calls` [EXTRACTED]
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[percent()]] - `calls` [EXTRACTED]
- [[point_text()]] - `calls` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]
- [[text_of()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405