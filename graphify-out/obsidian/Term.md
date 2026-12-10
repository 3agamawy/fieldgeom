---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# Term

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:21)

```cpp
struct Term {
  Op op = Op::Leaf;
  Kind kind = Kind::Union;
  std::string name;
  Frame3 at;                     // a leaf's own frame. A plane: a point on it, and its normal as z
  std::array<double, 3> size{};  // radii and half lengths
  double by = 0.0;               // Grow: the field minus this
  ResourceId solid;
  std::vector<Term> in;
};
```
<!-- context:end -->

## Connections
- [[dot-build()_3]] - `references` [EXTRACTED]
- [[dot-count()_2]] - `references` [EXTRACTED]
- [[dot-gather()]] - `references` [EXTRACTED]
- [[dot-is_sum()]] - `references` [EXTRACTED]
- [[dot-leaf()]] - `references` [EXTRACTED]
- [[dot-leaf()_1]] - `references` [EXTRACTED]
- [[dot-write()_1]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Kind_14]] - `references` [EXTRACTED]
- [[Op]] - `references` [EXTRACTED]
- [[ResourceId]] - `references` [EXTRACTED]
- [[array_10]] - `references` [EXTRACTED]
- [[at_16]] - `defines` [EXTRACTED]
- [[by_2]] - `defines` [EXTRACTED]
- [[collect()_1]] - `references` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[in_5]] - `defines` [EXTRACTED]
- [[kind_15]] - `defines` [EXTRACTED]
- [[name_22]] - `defines` [EXTRACTED]
- [[op_5]] - `defines` [EXTRACTED]
- [[points_of()]] - `references` [EXTRACTED]
- [[size_5]] - `defines` [EXTRACTED]
- [[solid_6]] - `defines` [EXTRACTED]
- [[string_109]] - `references` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224