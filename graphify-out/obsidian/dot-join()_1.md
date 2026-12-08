---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 25"
location: "L433"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# .join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:433](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:433)

```cpp
  // A whole chain of joins, or of cuts, at once. The negative of one is the other.
  bool join(std::uint32_t i, bool flip, int waiting, int level) {
    const bool least = (program_.tape[i].op == Op::Min) != flip;
    std::vector<std::pair<std::uint32_t, bool>> open{{i, flip}};
    std::vector<std::pair<std::uint32_t, bool>> others;
    std::vector<Group> same[2];  // by flip
    while (!open.empty()) {
      auto [at, turned] = open.back();
      open.pop_back();
      while (program_.tape[at].op == Op::Neg) {
        at = program_.tape[at].a;
        turned = !turned;
      }
      const Instr& in = program_.tape[at];
      if ((in.op == Op::Min || in.op == Op::Max) && ((in.op == Op::Min) != turned) == least) {
        open.emplace_back(in.b, turned);
        open.emplace_back(in.a, turned);
      } else if (in.op == Op::Leaf) {
        same[turned ? 1 : 0].push_back({in.a, shape_of(program_.leaves[in.a])});
      } else {
        others.emplace_back(at, turned);
      }
      if (others.size() + same[0].size() + same[1].size() + open.size() > kMostSteps) {
        why_ = "it has too many shapes";
        return false;
      }
    }
    bool first = true;
    for (const auto& [at, turned] : others) {
      if (!add(at, turned, waiting + (first ? 0 : 1), level + 1)) return false;
      if (!first) {
        f::Step s{};
        s.op = least ? f::kMinTop : f::kMaxTop;
        s.upright = 1;
        out_.steps.push_back(s);
        out_.from.push_back(0);
      }
      first = false;
    }
    const auto put = [&](const Shape& s, std::uint32_t from, bool turned) {
      leaf(s, from, turned, first ? f::kLoad : (least ? f::kMinLeaf : f::kMaxLeaf));
      first = false;
    };
    for (const bool turned : {false, true}) {
      std::vector<Group>& group = same[turned ? 1 : 0];
      // Only where the boxes are joined: metal by a union, or air by cuts.
      if (least != turned) {
        for (Plates::Plate& p : Plates(group).find()) {
          put(p.shape, Formula::kPlateFrom + static_cast<std::uint32_t>(out_.plates.size()),
              turned);
          out_.plates.push_back(std::move(p.faces));
        }
      }
      for (const Group& g : group) {
        if (!g.used) put(g.shape, g.leaf, turned);
      }
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-Plates()]] - `calls` [EXTRACTED]
- [[dot-add()_6]] - `calls` [EXTRACTED]
- [[dot-leaf()_2]] - `calls` [EXTRACTED]
- [[Maker]] - `method` [EXTRACTED]
- [[shape_of()_1]] - `calls` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25