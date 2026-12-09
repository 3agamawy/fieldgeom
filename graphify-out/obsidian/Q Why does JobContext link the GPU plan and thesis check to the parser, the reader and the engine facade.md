---
source_file: "graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md"
type: "document"
community: "Community 181"
location: "L10"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_181
---

# Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c|graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md]]
> **Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?**
>
> **Answer**
>
> Expanded from original query via vocab: [job, context, cancelled, progress, spatial, cache, gpu, thesis, parser, reader, engine, facade]. Then ran graphify explain on include_fieldgeom_core_job_jobcontext and checked the sources.
> JobContext (include/fieldgeom/core/job.h L11) is the single channel through which long work reports progress (report, L17) and hears a stop request (cancelled, L20); ARCHITECTURE 12.2 L1031-1034 says it lives in core so kernels and importers report progress without depending on the facade. Users: Parser (part21.cpp L97, L228, parse_exchange_file L1281; checks cancelled and reports at L959-963), Re …
> The link to the GPU Plan and Thesis Check community is the inferred edge from Spatial cache (section 7): ARCHITECTURE L740-741 declares SpatialIndex::build(..., JobContext&) that reports progress and can be cancelled, so the text states it. Meaning: STEP import today and the planned GPU cache build share one progress and cancel interface in core (brief: long work runs as cancellable jobs; building …
> Bypass check: no code reimplements cancel or progress; cli.cpp L63, L149 and report.cpp L455 only read the cancelled result. Graph gap: header declarations taking JobContext (importer.h L147, part21.h L145, reader.h L34) have no edge to it.
>
> **Outcome**
>
> - Signal: useful
>
> **Source Nodes**
>
> - JobContext
> - Parser
> - Reader
> - ImportJob::Impl
> - NullJobContext
> - RecordingJob

Open in VS Code: [graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md:10](vscode://file/C:/Users/3agamawy/fieldgeom/graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md:10)
<!-- context:end -->

## Connections
- [[Answer_3]] - `contains` [EXTRACTED]
- [[Outcome]] - `contains` [EXTRACTED]
- [[Source Nodes]] - `contains` [EXTRACTED]
- [[query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_181