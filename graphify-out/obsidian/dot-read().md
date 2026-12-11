---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 213"
location: "L248"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# .read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:248](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:248)

```cpp
  template <class T>
  void read(T& v) {
    skip();
    const auto r = std::from_chars(s_.data(), s_.data() + s_.size(), v);
    good_ = good_ && r.ec == std::errc();
    if (good_) s_.remove_prefix(static_cast<std::size_t>(r.ptr - s_.data()));
  }
```
<!-- context:end -->

## Connections
- [[dot-index()_1]] - `calls` [EXTRACTED]
- [[dot-number()_2]] - `calls` [EXTRACTED]
- [[dot-skip()]] - `calls` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213