---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L151"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# Counter

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:151](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:151)

```cpp
// The tree as whole numbers of steps, seen from a frame. Complements and offsets are carried down
// to the leaves, a union in a union is one union, and the order of the inputs does not matter.
struct Counter {
  double reach = 1.0;
  const Frame3* frame = nullptr;

  // `sign` times the field of `t`, minus `grow`.
  Numbers count(const Term& t, int sign, double grow) const {
    if (t.op == Op::Negate) return count(t.in[0], -sign, grow);
    if (t.op == Op::Grow) return count(t.in[0], sign, grow + sign * t.by);
    if (t.op == Op::Leaf) return leaf(t, sign, grow);
    if (t.in.size() == 1) return count(t.in[0], sign, grow);
    const bool least = (t.op == Op::Min) == (sign > 0);
    std::vector<Numbers> parts;
    gather(t, sign, grow, least, parts);
    std::sort(parts.begin(), parts.end());
    Numbers out{least ? -1 : -2, static_cast<std::int64_t>(parts.size())};
    for (const Numbers& p : parts) {
      out.push_back(static_cast<std::int64_t>(p.size()));
      out.insert(out.end(), p.begin(), p.end());
    }
    return out;
  }

 private:
  void gather(const Term& t, int sign, double grow, bool least, std::vector<Numbers>& to) const {
    if (t.op == Op::Negate) return gather(t.in[0], -sign, grow, least, to);
    if (t.op == Op::Grow) return gather(t.in[0], sign, grow + sign * t.by, least, to);
    if (t.op != Op::Leaf && (t.in.size() == 1 || ((t.op == Op::Min) == (sign > 0)) == least)) {
      for (const Term& i : t.in) gather(i, sign, grow, least, to);
      return;
    }
    to.push_back(count(t, sign, grow));
  }

  Numbers leaf(const Term& t, int sign, double grow) const {
    Numbers out{static_cast<std::int64_t>(t.kind), sign, steps(grow)};
    if (t.kind == Kind::Plane) {
      const Vec3 n = t.at.z;
      for (const Vec3& axis : {frame->x, frame->y, frame->z})
        out.push_back(steps(reach * dot(n, axis)));
      out.push_back(steps(dot(n, t.at.origin - frame->origin)));
      return out;
    }
    if (t.kind == Kind::FaceSet) {
      for (const std::uint8_t b : t.solid.hash) out.push_back(b);
    } else if (t.kind == Kind::Torus) {
      out.push_back(steps(2.0 * t.size[1]));
    } else if (t.kind != Kind::Box && t.kind != Kind::Cone) {
      out.push_back(steps(2.0 * t.size[0]));
    }
    std::vector<Vec3> points;
    points_of(t, points);
    std::vector<std::array<std::int64_t, 4>> seen;
    for (std::size_t i = 0; i < points.size(); ++i) {
      const Vec3 p = to_local(*frame, points[i]);
      // Each end of a cone has a size of its own.
      seen.push_back(
          {steps(p.x), steps(p.y), steps(p.z), t.kind == Kind::Cone ? steps(2.0 * t.size[i]) : 0});
    }
    if (t.kind != Kind::FaceSet) std::sort(seen.begin(), seen.end());
    for (const auto& p : seen) out.insert(out.end(), p.begin(), p.end());
    return out;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-count()_2]] - `method` [EXTRACTED]
- [[dot-gather()]] - `method` [EXTRACTED]
- [[dot-leaf()]] - `method` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[frame_3]] - `defines` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[reach_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224