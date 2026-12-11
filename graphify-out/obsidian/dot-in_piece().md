---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 321"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_321
---

# .in_piece()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:267)

```cpp
  bool in_piece(const Piece& piece, const Vec3& p) const {
    if (!holds(piece.box, p)) return false;
    return std::any_of(piece.any.begin(), piece.any.end(), [&](const std::vector<Side>& group) {
      return std::all_of(group.begin(), group.end(), [&](const Side& s) {
        return s.sign * value(carriers_[s.carrier], p) < 0.0;
      });
    });
  }
```
<!-- context:end -->

## Connections
- [[dot-inside()_1]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Piece_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[holds()]] - `calls` [EXTRACTED]
- [[value()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_321