---
source_file: "include/fieldgeom/io/source.h"
type: "code"
community: "Diagnostic Record"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# FileSource

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::FileSource` · in [[source.h]] · [include/fieldgeom/io/source.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/source.h:42)

```cpp
// A file on disk, opened for reading. `ok()` is false when it could not be opened.
class FileSource final : public ByteSource {
 public:
  explicit FileSource(const std::string& path);
  ~FileSource() override;
  FileSource(const FileSource&) = delete;
  FileSource& operator=(const FileSource&) = delete;

  bool ok() const noexcept { return file_ != nullptr; }
  std::string name() const override { return name_; }
  std::uint64_t size() const override { return size_; }
  std::size_t read_at(std::uint64_t offset, std::span<char> out) override;

 private:
  std::string name_;
  void* file_ = nullptr;  // FILE*
  std::uint64_t size_ = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-FileSource()]] - `method` [EXTRACTED]
- [[dot-name()_1]] - `method` [EXTRACTED]
- [[dot-ok()]] - `method` [EXTRACTED]
- [[dot-operator=()_2]] - `method` [EXTRACTED]
- [[dot-read_at()_1]] - `method` [EXTRACTED]
- [[dot-size()_2]] - `method` [EXTRACTED]
- [[ByteSource]] - `inherits` [EXTRACTED]
- [[FileSourceread_at()]] - `method` [EXTRACTED]
- [[TEST()_19]] - `references` [EXTRACTED]
- [[file_]] - `defines` [EXTRACTED]
- [[source.h]] - `contains` [EXTRACTED]
- [[string_61]] - `references` [EXTRACTED]
- [[uint64_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record