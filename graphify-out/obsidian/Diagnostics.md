---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Community 129"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_129
---

# Diagnostics

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:39](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:39)

```cpp
// A list of diagnostics with a cap per code, so that a file with a million faults cannot use
// unbounded memory. Everything is counted. Beyond the cap, entries are counted and not kept.
class Diagnostics {
 public:
  explicit Diagnostics(std::size_t max_per_code = 50);

  void add(Diagnostic d);
  void add(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
           std::string message, std::string effect = {});

  // Like add(), but only the first entry under a code is kept. Later ones are counted. For
  // findings that repeat without adding information, such as a spelling the reader tolerates.
  void add_once(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
                std::string message, std::string effect = {});

  // The kept entries, in the order they were added.
  const std::vector<Diagnostic>& items() const noexcept { return items_; }

  // How many were added with this severity, kept or not.
  std::uint64_t total(Severity s) const noexcept { return totals_[static_cast<int>(s)]; }
  bool has_errors() const noexcept { return total(Severity::Error) != 0; }

  struct CodeCount {
    std::string code;
    std::uint64_t total = 0;  // added
    std::uint64_t kept = 0;   // present in items()
  };
  // One entry per code, sorted by code.
  std::vector<CodeCount> by_code() const;
  // How many were added under this code, kept or not.
  std::uint64_t count(std::string_view code) const;

 private:
  struct Counts {
    std::uint64_t total = 0;
    std::uint64_t kept = 0;
  };
  std::size_t max_per_code_;
  std::vector<Diagnostic> items_;
  std::map<std::string, Counts, std::less<>> counts_;
  std::uint64_t totals_[3] = {0, 0, 0};
};
```
<!-- context:end -->

## Connections
- [[dot-Parser()_1]] - `references` [EXTRACTED]
- [[dot-Reader()]] - `references` [EXTRACTED]
- [[dot-add()]] - `method` [EXTRACTED]
- [[dot-add_once()]] - `method` [EXTRACTED]
- [[dot-by_code()]] - `method` [EXTRACTED]
- [[dot-count()]] - `method` [EXTRACTED]
- [[dot-has_errors()]] - `method` [EXTRACTED]
- [[dot-import()_3]] - `references` [INFERRED]
- [[dot-items()]] - `method` [EXTRACTED]
- [[dot-read_header()]] - `references` [INFERRED]
- [[dot-stopped()]] - `references` [INFERRED]
- [[dot-total()]] - `method` [EXTRACTED]
- [[Builder_2]] - `references` [EXTRACTED]
- [[Case_1]] - `references` [EXTRACTED]
- [[CodeCount]] - `contains` [EXTRACTED]
- [[Counts_1]] - `defines` [EXTRACTED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Diagnosticsadd()]] - `method` [EXTRACTED]
- [[Diagnosticsadd_once()]] - `method` [EXTRACTED]
- [[Diagnosticsby_code()]] - `method` [EXTRACTED]
- [[Diagnosticscount()]] - `method` [EXTRACTED]
- [[FaceSetbuild()]] - `references` [EXTRACTED]
- [[FaceSetbuild_with()]] - `references` [EXTRACTED]
- [[Historyapply()]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[P1.9 census, accounting, diagnostics]] - `implements` [INFERRED]
- [[Parsed]] - `references` [EXTRACTED]
- [[Parser_1]] - `references` [EXTRACTED]
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - `rationale_for` [INFERRED]
- [[Reader_2]] - `references` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[Readerdiag()]] - `references` [INFERRED]
- [[Readerremove_cycles()]] - `references` [INFERRED]
- [[Scene]] - `references` [EXTRACTED]
- [[Sceneno_faces()]] - `references` [EXTRACTED]
- [[Solid_2]] - `references` [EXTRACTED]
- [[TEST()_51]] - `references` [EXTRACTED]
- [[TEST()_3]] - `references` [INFERRED]
- [[all()]] - `references` [EXTRACTED]
- [[all_messages()]] - `references` [EXTRACTED]
- [[apply()]] - `references` [EXTRACTED]
- [[changed()]] - `references` [INFERRED]
- [[check()]] - `references` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[codes()_2]] - `references` [EXTRACTED]
- [[diagnostic.h]] - `contains` [EXTRACTED]
- [[expect_diagnostics()]] - `references` [INFERRED]
- [[first()]] - `references` [EXTRACTED]
- [[from_json()]] - `references` [EXTRACTED]
- [[join_vertices()]] - `references` [EXTRACTED]
- [[less]] - `references` [EXTRACTED]
- [[map_2]] - `references` [EXTRACTED]
- [[max_per_code_]] - `defines` [EXTRACTED]
- [[parse_exchange_file()]] - `references` [EXTRACTED]
- [[report_text()]] - `references` [INFERRED]
- [[said()]] - `references` [EXTRACTED]
- [[size_t_12]] - `references` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[totals_]] - `defines` [EXTRACTED]
- [[turn_loops()]] - `references` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[vector_148]] - `references` [EXTRACTED]
- [[write_diagnostics()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_129