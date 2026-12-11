---
source_file: "include/fieldgeom/io/source.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# source.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/io/source.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/source.h) · 67 lines

Recent commits:

- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Byte sources: where an importer reads from. A file on disk and a buffer in memory look the
// same to it, and so will an upload received by the service.
```

> [!abstract]- Full source (67 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Byte sources: where an importer reads from. A file on disk and a buffer in memory look the
> // same to it, and so will an upload received by the service.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <string_view>
>
> namespace fg::io {
>
> class ByteSource {
>  public:
>   virtual ~ByteSource() = default;
>
>   // For messages only: a file name or a label.
>   virtual std::string name() const = 0;
>   // Total size in bytes.
>   virtual std::uint64_t size() const = 0;
>   // Copies up to out.size() bytes starting at `offset` and returns how many were copied. Fewer
>   // than asked means the end was reached or reading failed.
>   virtual std::size_t read_at(std::uint64_t offset, std::span<char> out) = 0;
> };
>
> // Bytes held in memory. The source keeps its own copy.
> class MemorySource final : public ByteSource {
>  public:
>   MemorySource(std::string name, std::string bytes);
>   std::string name() const override { return name_; }
>   std::uint64_t size() const override { return bytes_.size(); }
>   std::size_t read_at(std::uint64_t offset, std::span<char> out) override;
>
>  private:
>   std::string name_;
>   std::string bytes_;
> };
>
> // A file on disk, opened for reading. `ok()` is false when it could not be opened.
> class FileSource final : public ByteSource {
>  public:
>   explicit FileSource(const std::string& path);
>   ~FileSource() override;
>   FileSource(const FileSource&) = delete;
>   FileSource& operator=(const FileSource&) = delete;
>
>   bool ok() const noexcept { return file_ != nullptr; }
>   std::string name() const override { return name_; }
>   std::uint64_t size() const override { return size_; }
>   std::size_t read_at(std::uint64_t offset, std::span<char> out) override;
>
>  private:
>   std::string name_;
>   void* file_ = nullptr;  // FILE*
>   std::uint64_t size_ = 0;
> };
>
> // Reads the whole source. Returns false when it is larger than `max_bytes` or cannot be read in
> // full. `out` is then empty.
> bool read_all(ByteSource& source, std::uint64_t max_bytes, std::string& out);
>
> // The file name without its directories, for reports that must not depend on where a file lives.
> std::string_view base_name(std::string_view path) noexcept;
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[ByteSource]] - `contains` [EXTRACTED]
- [[FileSource]] - `contains` [EXTRACTED]
- [[MemorySource]] - `contains` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `implements` [INFERRED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[core_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `imports` [EXTRACTED]
- [[fgmodel.cpp]] - `imports` [EXTRACTED]
- [[field_apart_test.cpp]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[native.cpp]] - `imports` [EXTRACTED]
- [[reader.cpp]] - `imports` [EXTRACTED]
- [[reader_test.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[source.cpp]] - `imports` [EXTRACTED]
- [[span_37]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[string_view_40]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344