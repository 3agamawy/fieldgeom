---
source_file: "src/io/source.cpp"
type: "code"
community: "Library Sources and Version"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# FileSource::FileSource()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[source.cpp]] · [src/io/source.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp:21)

```cpp
FileSource::FileSource(const std::string& path) : name_(path) {
  std::FILE* f = nullptr;
#ifdef _WIN32
  if (fopen_s(&f, path.c_str(), "rb") != 0) f = nullptr;
#else
  f = std::fopen(path.c_str(), "rb");
#endif
  if (f == nullptr) return;
#ifdef _WIN32
  if (_fseeki64(f, 0, SEEK_END) != 0) {
    std::fclose(f);
    return;
  }
  const long long end = _ftelli64(f);
#else
  if (fseeko(f, 0, SEEK_END) != 0) {
    std::fclose(f);
    return;
  }
  const long long end = ftello(f);
#endif
  if (end < 0) {
    std::fclose(f);
    return;
  }
  size_ = static_cast<std::uint64_t>(end);
  file_ = f;
}
```
<!-- context:end -->

## Connections
- [[source.cpp]] - `contains` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version