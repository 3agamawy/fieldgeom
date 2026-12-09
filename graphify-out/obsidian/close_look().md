---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 159"
location: "L849"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# close_look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:849](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:849)

```cpp
// The distance by all faces and edges. `air`: the point is in the air, or else in the metal.
// `noise`: how exact that is, if it is less exact than it says.
FG_HOT void close_look(const View& v, const Point& p, bool air, Answer& a, V& to, float& noise) {
  // The nearest edge.
  float near = kFar;   // no place that is known to be on the part is nearer
  float vague = kFar;  // and no other
  std::uint32_t which = v.edge_count;
  float second = kFar;
  for (std::uint32_t i = 0; i < v.edge_count; ++i) {
    bool space = false;
    const float least = from_afar(v.edges, i, p, space);
    if (space) {
      vague = min_of(vague, in_space(v, i, p, vague));
      continue;
    }
    second = min_of(second, max_of(near, least));
    if (least < near) {
      near = least;
      which = i;
    }
  }
  float far = kFar;
  if (which != v.edge_count) {
    const Edge e = edge_at(v.edges, which);
    const V d = from_edge(e, p);
    V into{};
    const V way = to_edge(e, d, into);
    near = min_of(length(way) - edge_off(e, d), second);
    const Slot here = run(v, moved(p, way));
    const float hair = 2.0F * edge_off(e, d) + 1.6F * (here.hi - here.lo);
    const V behind = scaled_sum(1.0F, way, hair, into);
    const Slot s = run(v, moved(p, behind));
    if (air ? inside(s) : outside(s)) {
      far = most_of(behind);
      noise = 0.25F * hair;
      to = way;
      a.step = e.step;
      a.face = e.face;
    }
  }
  // And every face that is nearer, if its nearest place is on the part. Every lane of the GPU looks
  // for its own next one, and then they ask about it together.
  Step l{};
  V q{};
  float e = 0.0F;
  std::uint32_t next = 0;
  std::uint32_t face = 0;
  std::uint32_t faces = 0;
  while (true) {
    Foot f{};
    V own{};
    float least = kFar;
    while (least >= near && (face != faces || next != v.count)) {
      if (face == faces) {
        l = step_at(v, next++);
        face = faces = 0;
        if (l.op <= kMaxLeaf) {
          q = into(l, p);
          e = off_at(l, q);
          faces = abs_of(distance(l, q)) - e < near ? face_count(l) : 0U;
        }
      } else if (foot_on(l, q, face++, e, f)) {
        own = {f.at.x - q.x, f.at.y - q.y, f.at.z - q.z};
        least = length(own) - e;
      }
    }
    if (least >= near) {
      break;
    }
    const V way = out_of(l, own);
    const float clear = 2.0F * off_at(l, f.at) + 0.5F * e;
    if (off_surface(run(v, moved(p, way)), clear)) {
      continue;
    }
    near = least;
    const bool out = (l.flip != 0U) == air;  // the way out of the shape leads to the other side
    const V behind = sum(way, out_of(l, times(out ? clear : -clear, f.out)));
    const Slot s = run(v, moved(p, behind));
    if ((air ? inside(s) : outside(s)) && most_of(behind) < far) {
      far = most_of(behind);
```
*… 15 more lines: [include/fieldgeom/prim/formula.h:847-941](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:847)*
<!-- context:end -->

## Connections
- [[Answer_1]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[edge_at()]] - `calls` [INFERRED]
- [[edge_off()]] - `calls` [INFERRED]
- [[finish()]] - `calls` [EXTRACTED]
- [[foot_on()]] - `calls` [INFERRED]
- [[from_afar()]] - `calls` [INFERRED]
- [[from_edge()]] - `calls` [INFERRED]
- [[in_space()]] - `calls` [EXTRACTED]
- [[inside()_1]] - `calls` [EXTRACTED]
- [[into()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[most_of()]] - `calls` [EXTRACTED]
- [[moved()_1]] - `calls` [EXTRACTED]
- [[off_at()]] - `calls` [EXTRACTED]
- [[off_surface()]] - `calls` [EXTRACTED]
- [[out_of()]] - `calls` [EXTRACTED]
- [[outside()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[scaled_sum()]] - `calls` [INFERRED]
- [[step_at()]] - `calls` [EXTRACTED]
- [[times()_3]] - `calls` [EXTRACTED]
- [[to_edge()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_159