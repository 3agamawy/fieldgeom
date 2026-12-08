---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 86"
location: "L656"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# .corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:656](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:656)

```cpp
  // Adds the corners of one face to the normals of its vertices.
  void corners(const PFace& f, const Face& face, std::vector<Vec3>& sum,
               std::vector<double>& angle) {
    for (const Loop& loop : face.loops) {
      const std::size_t n = loop.coedges.size();
      for (std::size_t i = 0; i < n; ++i) {
        const CoEdge& in = loop.coedges[i];
        const CoEdge& out = loop.coedges[(i + 1) % n];
        const Edge& e_in = m.edges[in.edge];
        const std::uint32_t v = in.reversed ? e_in.v0 : e_in.v1;
        if (!f.exact) {
          vertex_bad[v] = 1;
          continue;
        }
        const PEdge& pin = d.edges[edge_of[in.edge]];
        const PEdge& pout = d.edges[edge_of[out.edge]];
        const bool along_in = e_in.same_sense != in.reversed;
        const bool along_out = m.edges[out.edge].same_sense != out.reversed;
        // Travelling along its stretch an edge arrives at the stretch's end and leaves from
        // its start. Against it, the other way round.
        const Vec3 arrive = travel(d, pin, along_in, along_in);
        const Vec3 leave = travel(d, pout, !along_out, along_out);
        IVec3 box;
        if (!normal_at(f.g, IVec3(m.vertices[v].point), box)) {
          vertex_bad[v] = 1;  // the apex of a cone, a point of an axis
          continue;
        }
        if (!(norm(arrive) > 0.0) || !(norm(leave) > 0.0)) {
          vertex_bad[v] = 1;  // a curve that has no direction at its end
          continue;
        }
        const Vec3 normal = f.sense * box.mid();
        const double turn = std::atan2(dot(normal, cross(arrive, leave)), dot(arrive, leave));
        if (std::fabs(std::fabs(turn) - kPi) < 1e-6) {
          vertex_bad[v] = 1;  // the boundary turns back on itself: no angle to speak of
          continue;
        }
        sum[v] = sum[v] + (kPi - turn) * normal;
        angle[v] += kPi - turn;
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[Face_29]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_2]] - `calls` [INFERRED]
- [[dot()_4]] - `calls` [INFERRED]
- [[norm()_4]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[travel()]] - `calls` [EXTRACTED]
- [[vector_98]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86