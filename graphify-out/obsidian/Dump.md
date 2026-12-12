---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 113"
location: "L1138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_113
---

# Dump

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1138](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1138)

```cpp
// The bytes the content id is the hash of: every number and flag an answer depends on, in the
// order of the solid's shells, faces and loops. Numbers go in as their 64 bits, lowest byte
// first. Vertices and edges are numbered as they are first met, so the id does not depend on
// where they sit in the model. Changing what is written here changes every id: the tag at the
// start is then counted up.
class Dump {
 public:
  explicit Dump(const Model& m) : m_(m) {
    for (const char c : std::string_view("fieldgeom.face_set.1")) {
      u8(static_cast<std::uint8_t>(c));
    }
  }
  Digest finish() {
    flush();
    return hash_.finish();
  }

  void u8(std::uint8_t v) {
    bytes_.push_back(v);
    if (bytes_.size() >= 65536) {
      flush();
    }
  }
  void flag(bool v) { u8(v ? 1 : 0); }
  void u32(std::uint32_t v) {
    for (int i = 0; i < 4; ++i) {
      u8(static_cast<std::uint8_t>(v >> (8 * i)));
    }
  }
  void f64(double v) {
    const auto bits = std::bit_cast<std::uint64_t>(v);
    for (int i = 0; i < 8; ++i) {
      u8(static_cast<std::uint8_t>(bits >> (8 * i)));
    }
  }
  void vec(const Vec3& v) {
    f64(v.x);
    f64(v.y);
    f64(v.z);
  }
  void frame(const Frame3& f) {
    vec(f.origin);
    vec(f.x);
    vec(f.y);
    vec(f.z);
  }

  void solid(const Solid& s) {
    u32(static_cast<std::uint32_t>(s.shells.size()));
    for (const Shell& shell : s.shells) {
      flag(shell.closed);
      u32(static_cast<std::uint32_t>(shell.faces.size()));
      for (const std::uint32_t fi : shell.faces) {
        u32(fi);  // the number an answer reports for this face
        if (!known(fi < m_.faces.size())) {
          continue;
        }
        const Face& f = m_.faces[fi];
        flag(f.same_sense);
        flag(f.complete);
        surface(f.surface);
        u32(static_cast<std::uint32_t>(f.loops.size()));
        for (const Loop& loop : f.loops) {
          u32(static_cast<std::uint32_t>(loop.coedges.size()));
          if (loop.coedges.empty()) {
            vertex(loop.vertex);
          }
          for (const CoEdge& ce : loop.coedges) {
            flag(ce.reversed);
            edge(ce.edge);
          }
        }
      }
    }
  }

 private:
  // Writes whether the thing is there at all, and says so.
  bool known(bool there) {
    flag(there);
```
*… 114 more lines: [src/brep/face_set_build.cpp:1133-1326](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1133)*
<!-- context:end -->

## Connections
- [[dot-Dump()]] - `method` [EXTRACTED]
- [[dot-curve()_1]] - `method` [EXTRACTED]
- [[dot-edge()_1]] - `method` [EXTRACTED]
- [[dot-f64()]] - `method` [EXTRACTED]
- [[dot-finish()_3]] - `method` [EXTRACTED]
- [[dot-first()_1]] - `method` [EXTRACTED]
- [[dot-flag()_2]] - `method` [EXTRACTED]
- [[dot-flush()]] - `method` [EXTRACTED]
- [[dot-frame()_1]] - `method` [EXTRACTED]
- [[dot-known()]] - `method` [EXTRACTED]
- [[dot-solid()_1]] - `method` [EXTRACTED]
- [[dot-surface()_3]] - `method` [EXTRACTED]
- [[dot-u32()]] - `method` [EXTRACTED]
- [[dot-u8()]] - `method` [EXTRACTED]
- [[dot-vec()]] - `method` [EXTRACTED]
- [[dot-vertex()_1]] - `method` [EXTRACTED]
- [[Model_9]] - `references` [EXTRACTED]
- [[Sha256]] - `references` [EXTRACTED]
- [[bytes_]] - `defines` [EXTRACTED]
- [[edge_numbers_]] - `defines` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[hash_]] - `defines` [EXTRACTED]
- [[next_edge_]] - `defines` [EXTRACTED]
- [[next_vertex_]] - `defines` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]
- [[uint8_t_2]] - `references` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]
- [[vertex_numbers_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_113