---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L854"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# entry_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:854](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:854)

```cpp
// The entry of the octree for a part: the eight of the whole cube are the first of the nodes.
std::uint32_t entry_of(const Bricks& whole, int level, std::size_t part) {
  const auto mask = static_cast<std::uint32_t>((1U << level) - 1U);
  const auto px = static_cast<std::uint32_t>(part) & mask;
  const auto py = static_cast<std::uint32_t>(part >> level) & mask;
  const auto pz = static_cast<std::uint32_t>(part >> (2 * level)) & mask;
  std::uint32_t at = 0;
  for (int shift = level - 1; shift >= 0; --shift) {
    at = whole.nodes[at + (((pz >> shift) & 1U) << 2 | ((py >> shift) & 1U) << 1 |
                           ((px >> shift) & 1U))];
    if ((at & brick::kLeafBit) != 0U) {
      break;  // a brick larger than the part
    }
  }
  return at;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[part_bricks()]] - `calls` [EXTRACTED]
- [[part_bytes()]] - `calls` [EXTRACTED]
- [[size_t_20]] - `references` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217