---
source_file: "include/fieldgeom/io/source.h"
type: "code"
community: "Diagnostic Record"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# MemorySource

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::MemorySource` · in [[source.h]] · [include/fieldgeom/io/source.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/source.h:29)

```cpp
// Bytes held in memory. The source keeps its own copy.
class MemorySource final : public ByteSource {
 public:
  MemorySource(std::string name, std::string bytes);
  std::string name() const override { return name_; }
  std::uint64_t size() const override { return bytes_.size(); }
  std::size_t read_at(std::uint64_t offset, std::span<char> out) override;

 private:
  std::string name_;
  std::string bytes_;
};
```
<!-- context:end -->

## Connections
- [[dot-name()_2]] - `method` [EXTRACTED]
- [[dot-read_at()_2]] - `method` [EXTRACTED]
- [[dot-size()_3]] - `method` [EXTRACTED]
- [[ByteSource]] - `inherits` [EXTRACTED]
- [[MemorySourceread_at()]] - `method` [EXTRACTED]
- [[TEST()_19]] - `references` [EXTRACTED]
- [[bytes__2]] - `defines` [EXTRACTED]
- [[source.h]] - `contains` [EXTRACTED]
- [[string_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record