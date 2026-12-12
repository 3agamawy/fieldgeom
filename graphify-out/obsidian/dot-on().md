---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L246"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:246](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:246)

```cpp
  // Is the point, which lies on the surface of these faces, inside one of them?
  bool on(const std::vector<std::uint32_t>& faces, const Vec3& p) {
    bool maybe = false;
    for (const std::uint32_t f : faces) {
      ++asked_;
      const Tri t = set_.in_trim(f, p);
      if (t == Tri::Yes) return true;
      maybe = maybe || t == Tri::Maybe;
    }
    if (!maybe) return false;
    // Too near to a border of a face to tell from the face alone: the solid's field says whether
    // the surface is there, and which face it is.
    ++asked_;
    const brep::FaceSetSample s = set_.eval(p);
    if (!s.lower_ok || !s.upper_ok) return false;
    if (s.value.lo() > tol_ || s.value.hi() < -tol_) return false;
    return std::find(faces.begin(), faces.end(), s.face) != faces.end();
  }
```
<!-- context:end -->

## Connections
- [[dot-cover()]] - `calls` [EXTRACTED]
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-side()_1]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]
- [[vector_74]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238