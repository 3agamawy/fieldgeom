---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L242"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# Swept::make()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::make` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:242](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:242)

```cpp
std::shared_ptr<const Swept> Swept::make(Profile tool, std::vector<Move> moves, std::string* why) {
  const auto refuse = [&](std::string what) {
    if (why != nullptr) *why = std::move(what);
    return std::shared_ptr<const Swept>();
  };
  if (std::string problem = problem_of(tool); !problem.empty()) {
    return refuse(std::move(problem));
  }
  if (moves.empty()) {
    return refuse("there is no move");
  }
  for (std::size_t i = 0; i < moves.size(); ++i) {
    if (!finite(moves[i].from) || !finite(moves[i].to)) {
      return refuse("move " + std::to_string(i) + ": one of its ends is not finite");
    }
  }
  std::shared_ptr<Swept> out(new Swept());
  out->tool_ = std::move(tool);
  out->moves_ = std::move(moves);
  const Extent e = extent_of(out->tool_);
  const Interval side(-e.radius, e.radius);
  const Interval height(e.bottom, e.top);
  Sha256 h;
  for (const Stage& s : out->tool_.stages) {
    feed(h, s.radius);
    feed(h, s.corner);
    feed(h, s.bottom);
    feed(h, s.top);
    feed(h, static_cast<double>(static_cast<std::uint8_t>(s.role)));
  }
  out->boxes_.reserve(out->moves_.size());
  out->spans_.reserve(out->moves_.size());
  for (std::size_t i = 0; i < out->moves_.size(); ++i) {
    const Move& mv = out->moves_[i];
    const IVec3 path = hull(IVec3(mv.from), IVec3(mv.to));
    const Box3 box = IVec3(path.x + side, path.y + side, path.z + height).box();
    out->boxes_.push_back(box);
    out->spans_.push_back({difference(mv.to.x, mv.from.x), difference(mv.to.y, mv.from.y),
                           difference(mv.to.z, mv.from.z)});
    out->bounds_ = i == 0 ? box : hull(out->bounds_, box);
    for (const double x : {mv.from.x, mv.from.y, mv.from.z, mv.to.x, mv.to.y, mv.to.z}) {
      feed(h, x);
    }
  }
  out->id_ = h.finish();
  return out;
}
```
<!-- context:end -->

## Connections
- [[Move_9]] - `references` [EXTRACTED]
- [[Profile_8]] - `references` [EXTRACTED]
- [[Sha256]] - `references` [INFERRED]
- [[Swept_5]] - `references` [EXTRACTED]
- [[Swept]] - `method` [EXTRACTED]
- [[difference()]] - `calls` [EXTRACTED]
- [[extent_of()]] - `calls` [INFERRED]
- [[feed()]] - `calls` [EXTRACTED]
- [[finite()_3]] - `calls` [EXTRACTED]
- [[problem_of()]] - `calls` [INFERRED]
- [[shared_ptr_45]] - `references` [EXTRACTED]
- [[string_110]] - `references` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]
- [[vector_127]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40