---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 180"
location: "L609"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# Array

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:609](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:609)

```cpp
  template <class T>
  class Array {
   public:
    explicit Array(OnThreads&) {}
    T* data() { return v_.data(); }
    const T* data() const { return v_.data(); }
    T* resize(std::size_t n) { return grow(n); }
    T* grow(std::size_t n) {
      if (n > v_.size()) {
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
- [[dot-Array()_1]] - `method` [EXTRACTED]
- [[dot-all()]] - `method` [EXTRACTED]
- [[dot-data()]] - `method` [EXTRACTED]
- [[dot-grow()_1]] - `method` [EXTRACTED]
- [[dot-put()]] - `references` [EXTRACTED]
- [[dot-resize()]] - `method` [EXTRACTED]
- [[OnThreads]] - `contains` [EXTRACTED]
- [[v_]] - `defines` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180