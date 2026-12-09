---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L639"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# Array

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:639](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:639)

```cpp
  template <class T>
  class Array {
   public:
    explicit Array(OnThreads&) {}
    T* data() { return v_.data(); }
    const T* data() const { return v_.data(); }
    T* resize(std::size_t n) { return grow(n); }
    // The old and the new are held at once while it moves, so it grows by an eighth more than it
    // needs, not by what the library would take (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n > v_.size()) {
        if (n > v_.capacity()) {
          v_.reserve(std::max(n, v_.capacity() + v_.capacity() / 8));
        }
        v_.resize(n);
      }
      return v_.data();
    }
    std::vector<T>& all() { return v_; }

   private:
    std::vector<T> v_;
  };
```
<!-- context:end -->

## Connections
- [[dot-Array()_2]] - `method` [EXTRACTED]
- [[dot-all()]] - `method` [EXTRACTED]
- [[dot-data()]] - `method` [EXTRACTED]
- [[dot-grow()_2]] - `method` [EXTRACTED]
- [[dot-put()_1]] - `references` [EXTRACTED]
- [[dot-resize()]] - `method` [EXTRACTED]
- [[OnThreads]] - `contains` [EXTRACTED]
- [[v_]] - `defines` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157