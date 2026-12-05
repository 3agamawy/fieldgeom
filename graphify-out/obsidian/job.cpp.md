---
source_file: "src/core/job.cpp"
type: "code"
community: "Library Sources and Version"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# job.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/core/job.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/job.cpp) · 18 lines

Recent commits:

- 2026-12-03 · `d081c52` · P1.1: core types, B-rep data model, byte sources

> [!abstract]- Full source (18 lines)
> ```cpp
> #include "fieldgeom/core/job.h"
>
> namespace fg {
>
> namespace {
> class NullJobContext final : public JobContext {
>  public:
>   void report(std::string_view, double) override {}
>   bool cancelled() const override { return false; }
> };
> }  // namespace
>
> JobContext& null_job_context() noexcept {
>   static NullJobContext context;
>   return context;
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[NullJobContext]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[null_job_context()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version