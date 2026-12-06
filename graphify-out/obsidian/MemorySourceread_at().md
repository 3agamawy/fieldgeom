---
source_file: "src/io/source.cpp"
type: "code"
community: "Diagnostic Record"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# MemorySource::read_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::MemorySource::read_at` · in [[source.cpp]] · [src/io/source.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp:13)

```cpp
std::size_t MemorySource::read_at(std::uint64_t offset, std::span<char> out) {
  if (offset >= bytes_.size()) return 0;
  const std::size_t n =
      std::min<std::uint64_t>(out.size(), bytes_.size() - static_cast<std::size_t>(offset));
  std::memcpy(out.data(), bytes_.data() + static_cast<std::size_t>(offset), n);
  return n;
}
```
<!-- context:end -->

## Connections
- [[MemorySource]] - `method` [EXTRACTED]
- [[size_t_15]] - `references` [EXTRACTED]
- [[source.cpp]] - `contains` [EXTRACTED]
- [[span_13]] - `references` [EXTRACTED]
- [[uint64_t_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record