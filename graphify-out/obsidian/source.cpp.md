---
source_file: "src/io/source.cpp"
type: "code"
community: "Library Sources and Version"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# source.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/io/source.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp) · 89 lines

Recent commits:

- 2026-12-03 · `d081c52` · P1.1: core types, B-rep data model, byte sources

> [!abstract]- Full source (89 lines)
> ```cpp
> #include "fieldgeom/io/source.h"
>
> #include <algorithm>
> #include <cstdio>
> #include <cstring>
> #include <utility>
>
> namespace fg::io {
>
> MemorySource::MemorySource(std::string name, std::string bytes)
>     : name_(std::move(name)), bytes_(std::move(bytes)) {}
>
> std::size_t MemorySource::read_at(std::uint64_t offset, std::span<char> out) {
>   if (offset >= bytes_.size()) return 0;
>   const std::size_t n =
>       std::min<std::uint64_t>(out.size(), bytes_.size() - static_cast<std::size_t>(offset));
>   std::memcpy(out.data(), bytes_.data() + static_cast<std::size_t>(offset), n);
>   return n;
> }
>
> FileSource::FileSource(const std::string& path) : name_(path) {
>   std::FILE* f = nullptr;
> #ifdef _WIN32
>   if (fopen_s(&f, path.c_str(), "rb") != 0) f = nullptr;
> #else
>   f = std::fopen(path.c_str(), "rb");
> #endif
>   if (f == nullptr) return;
> #ifdef _WIN32
>   if (_fseeki64(f, 0, SEEK_END) != 0) {
>     std::fclose(f);
>     return;
>   }
>   const long long end = _ftelli64(f);
> #else
>   if (fseeko(f, 0, SEEK_END) != 0) {
>     std::fclose(f);
>     return;
>   }
>   const long long end = ftello(f);
> #endif
>   if (end < 0) {
>     std::fclose(f);
>     return;
>   }
>   size_ = static_cast<std::uint64_t>(end);
>   file_ = f;
> }
>
> FileSource::~FileSource() {
>   if (file_ != nullptr) std::fclose(static_cast<std::FILE*>(file_));
> }
>
> std::size_t FileSource::read_at(std::uint64_t offset, std::span<char> out) {
>   if (file_ == nullptr || offset >= size_) return 0;
>   auto* f = static_cast<std::FILE*>(file_);
> #ifdef _WIN32
>   if (_fseeki64(f, static_cast<long long>(offset), SEEK_SET) != 0) return 0;
> #else
>   if (fseeko(f, static_cast<off_t>(offset), SEEK_SET) != 0) return 0;
> #endif
>   return std::fread(out.data(), 1, out.size(), f);
> }
>
> bool read_all(ByteSource& source, std::uint64_t max_bytes, std::string& out) {
>   out.clear();
>   const std::uint64_t size = source.size();
>   if (size > max_bytes) return false;
>   out.resize(static_cast<std::size_t>(size));
>   std::size_t done = 0;
>   while (done < out.size()) {
>     const std::size_t n =
>         source.read_at(done, std::span<char>(out.data() + done, out.size() - done));
>     if (n == 0) break;
>     done += n;
>   }
>   if (done != out.size()) {
>     out.clear();
>     return false;
>   }
>   return true;
> }
>
> std::string_view base_name(std::string_view path) noexcept {
>   const std::size_t cut = path.find_last_of("/\\");
>   return cut == std::string_view::npos ? path : path.substr(cut + 1);
> }
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[FileSourceFileSource()]] - `contains` [EXTRACTED]
- [[FileSourceread_at()]] - `contains` [EXTRACTED]
- [[MemorySourceMemorySource()]] - `contains` [EXTRACTED]
- [[MemorySourceread_at()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[base_name()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[read_all()]] - `contains` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version