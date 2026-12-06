---
source_file: "src/io/source.cpp"
type: "code"
community: "Diagnostic Record"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# FileSource::read_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::FileSource::read_at` · in [[source.cpp]] · [src/io/source.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp:54)

```cpp
std::size_t FileSource::read_at(std::uint64_t offset, std::span<char> out) {
  if (file_ == nullptr || offset >= size_) return 0;
  auto* f = static_cast<std::FILE*>(file_);
#ifdef _WIN32
  if (_fseeki64(f, static_cast<long long>(offset), SEEK_SET) != 0) return 0;
#else
  if (fseeko(f, static_cast<off_t>(offset), SEEK_SET) != 0) return 0;
#endif
  return std::fread(out.data(), 1, out.size(), f);
}
```
<!-- context:end -->

## Connections
- [[FileSource]] - `method` [EXTRACTED]
- [[size_t_15]] - `references` [EXTRACTED]
- [[source.cpp]] - `contains` [EXTRACTED]
- [[span_13]] - `references` [EXTRACTED]
- [[uint64_t_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record