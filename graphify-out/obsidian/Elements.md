---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# Elements

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements` · in [[elements.h]] · [src/mesh/elements.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:45)

```cpp
class Elements {
 public:
  explicit Elements(const compile::Program& program);

  std::size_t size() const { return list_.size(); }
  bool blob(std::uint32_t e) const { return list_[e].kind == Element::Kind::Blob; }
  // Two pieces of one offset shape run into each other without an edge.
  bool same_skin(std::uint32_t a, std::uint32_t b) const {
    return list_[a].place == list_[b].place && places_[list_[a].place].rounded;
  }
  Seen see(std::uint32_t e, const Vec3& from) const;

 private:
  // A leaf in the world, in plain numbers: own = m * p + c, and an own length times `stretch` is
  // a world length.
  struct Place {
    double m[3][3] = {};
    Vec3 c;
    double stretch = 1.0;
    double level = 0.0;  // the surface is where the leaf's distance is this, in the leaf's lengths
    std::uint32_t leaf = 0;
    bool rounded = false;
  };
  void add_leaf(const compile::Leaf& leaf, std::uint32_t index, double level, bool flipped);

  const compile::Program& program_;
  std::vector<Place> places_;
  std::vector<Element> list_;
};
```
<!-- context:end -->

## Connections
- [[dot-add_leaf()]] - `method` [EXTRACTED]
- [[dot-blob()]] - `method` [EXTRACTED]
- [[dot-same_skin()]] - `method` [EXTRACTED]
- [[dot-see()]] - `method` [EXTRACTED]
- [[dot-size()_4]] - `method` [EXTRACTED]
- [[Builder_1]] - `references` [EXTRACTED]
- [[Element]] - `references` [EXTRACTED]
- [[Place_3]] - `contains` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[elements.h]] - `contains` [EXTRACTED]
- [[list_]] - `defines` [EXTRACTED]
- [[places_]] - `defines` [EXTRACTED]
- [[vector_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103