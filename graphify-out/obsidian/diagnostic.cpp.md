---
source_file: "src/core/diagnostic.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# diagnostic.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/core/diagnostic.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/diagnostic.cpp) · 67 lines

Recent commits:

- 2026-12-03 · `a617feb` · P1.2: exchange-file parser
- 2026-12-03 · `d081c52` · P1.1: core types, B-rep data model, byte sources

> [!abstract]- Full source (67 lines)
> ```cpp
> #include "fieldgeom/core/diagnostic.h"
>
> #include <utility>
>
> namespace fg {
>
> const char* to_string(Severity s) noexcept {
>   switch (s) {
>     case Severity::Info:
>       return "info";
>     case Severity::Warning:
>       return "warning";
>     case Severity::Error:
>       return "error";
>   }
>   return "unknown";
> }
>
> Diagnostics::Diagnostics(std::size_t max_per_code) : max_per_code_(max_per_code) {}
>
> void Diagnostics::add(Diagnostic d) {
>   ++totals_[static_cast<int>(d.severity)];
>   auto it = counts_.find(d.code);
>   if (it == counts_.end()) it = counts_.emplace(d.code, Counts{}).first;
>   ++it->second.total;
>   if (it->second.kept >= max_per_code_) return;
>   ++it->second.kept;
>   items_.push_back(std::move(d));
> }
>
> void Diagnostics::add(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
>                       std::string message, std::string effect) {
>   Diagnostic d;
>   d.severity = severity;
>   d.code = std::string(code);
>   d.entity_id = where.entity_id;
>   d.entity_type = std::string(where.entity_type);
>   d.line = line;
>   d.message = std::move(message);
>   d.effect = std::move(effect);
>   add(std::move(d));
> }
>
> void Diagnostics::add_once(Severity severity, std::string_view code, SourceRef where,
>                            std::uint32_t line, std::string message, std::string effect) {
>   const auto it = counts_.find(code);
>   if (it == counts_.end()) {
>     add(severity, code, where, line, std::move(message), std::move(effect));
>     return;
>   }
>   ++totals_[static_cast<int>(severity)];
>   ++it->second.total;
> }
>
> std::vector<Diagnostics::CodeCount> Diagnostics::by_code() const {
>   std::vector<CodeCount> out;
>   out.reserve(counts_.size());
>   for (const auto& [code, c] : counts_) out.push_back({code, c.total, c.kept});
>   return out;
> }
>
> std::uint64_t Diagnostics::count(std::string_view code) const {
>   const auto it = counts_.find(code);
>   return it == counts_.end() ? 0 : it->second.total;
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[DiagnosticsDiagnostics()]] - `contains` [EXTRACTED]
- [[Diagnosticsadd()]] - `contains` [EXTRACTED]
- [[Diagnosticsadd_once()]] - `contains` [EXTRACTED]
- [[Diagnosticsby_code()]] - `contains` [EXTRACTED]
- [[Diagnosticscount()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[to_string()_3]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity