---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Community 80"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_80
---

# diagnostic.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/diagnostic.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h) · 80 lines

Recent commits:

- 2026-12-03 · `a617feb57` · P1.2: exchange-file parser
- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Diagnostics: what an importer or a check found, where, and what it means for the result.
// Nothing in the engine fails silently. Whatever cannot be used is reported through these.
```

> [!abstract]- Full source (80 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Diagnostics: what an importer or a check found, where, and what it means for the result.
> // Nothing in the engine fails silently. Whatever cannot be used is reported through these.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <map>
> #include <string>
> #include <string_view>
> #include <vector>
>
> namespace fg {
>
> enum class Severity : std::uint8_t { Info, Warning, Error };
>
> const char* to_string(Severity s) noexcept;
>
> // Where a piece of imported data came from. The type name points into static storage (a name
> // from the importer's own table), so copies are cheap and never dangle.
> struct SourceRef {
>   std::uint64_t entity_id = 0;   // "#1234" in a STEP file. 0: not tied to one instance
>   std::string_view entity_type;  // "ADVANCED_FACE"
> };
>
> struct Diagnostic {
>   Severity severity = Severity::Info;
>   std::string code;             // stable identifier, e.g. "step.syntax"
>   std::uint64_t entity_id = 0;  // 0: not about one instance
>   std::string entity_type;      // may be empty
>   std::uint32_t line = 0;       // line in the file, from 1. 0: unknown
>   std::string message;          // what was found
>   std::string effect;           // what it means for the result
> };
>
> // A list of diagnostics with a cap per code, so that a file with a million faults cannot use
> // unbounded memory. Everything is counted. Beyond the cap, entries are counted and not kept.
> class Diagnostics {
>  public:
>   explicit Diagnostics(std::size_t max_per_code = 50);
>
>   void add(Diagnostic d);
>   void add(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
>            std::string message, std::string effect = {});
>
>   // Like add(), but only the first entry under a code is kept. Later ones are counted. For
>   // findings that repeat without adding information, such as a spelling the reader tolerates.
>   void add_once(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
>                 std::string message, std::string effect = {});
>
>   // The kept entries, in the order they were added.
>   const std::vector<Diagnostic>& items() const noexcept { return items_; }
>
>   // How many were added with this severity, kept or not.
>   std::uint64_t total(Severity s) const noexcept { return totals_[static_cast<int>(s)]; }
>   bool has_errors() const noexcept { return total(Severity::Error) != 0; }
>
>   struct CodeCount {
>     std::string code;
>     std::uint64_t total = 0;  // added
>     std::uint64_t kept = 0;   // present in items()
>   };
>   // One entry per code, sorted by code.
>   std::vector<CodeCount> by_code() const;
>   // How many were added under this code, kept or not.
>   std::uint64_t count(std::string_view code) const;
>
>  private:
>   struct Counts {
>     std::uint64_t total = 0;
>     std::uint64_t kept = 0;
>   };
>   std::size_t max_per_code_;
>   std::vector<Diagnostic> items_;
>   std::map<std::string, Counts, std::less<>> counts_;
>   std::uint64_t totals_[3] = {0, 0, 0};
> };
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `contains` [EXTRACTED]
- [[Diagnostics]] - `contains` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `implements` [INFERRED]
- [[Severity]] - `contains` [EXTRACTED]
- [[SourceRef]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[core_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[diagnostic.cpp]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[part21_test.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_80