---
source_file: "graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md"
type: "document"
community: "Community 181"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_181
---

# query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md](vscode://file/C:/Users/3agamawy/fieldgeom/graphify-out/memory/query_20261205_043443_09fe6305_why_does_jobcontext_link_the_gpu_plan_and_thesis_c.md) · 30 lines

Recent commits:

- 2026-12-04 · `b2e2b30f7` · graphify: commit the knowledge graph, its Obsidian vault and the refresh scripts

### Full text

---
type: "query"
date: "2026-12-05T04:34:43.049273+00:00"
question: "Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
contributor: "graphify"
outcome: "useful"
source_nodes: ["JobContext", "Parser", "Reader", "ImportJob::Impl", "NullJobContext", "RecordingJob"]
---

#### Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?

##### Answer

Expanded from original query via vocab: [job, context, cancelled, progress, spatial, cache, gpu, thesis, parser, reader, engine, facade]. Then ran graphify explain on include_fieldgeom_core_job_jobcontext and checked the sources.
JobContext (include/fieldgeom/core/job.h L11) is the single channel through which long work reports progress (report, L17) and hears a stop request (cancelled, L20); ARCHITECTURE 12.2 L1031-1034 says it lives in core so kernels and importers report progress without depending on the facade. Users: Parser (part21.cpp L97, L228, parse_exchange_file L1281; checks cancelled and reports at L959-963), Reader (reader_impl.h L202, reader.cpp L105, L584, L617; polls every 1024 steps at L359, reports four stages at L397-409), ImportJob::Impl (engine.cpp L31, the real context behind the facade ImportJob), NullJobContext (job.cpp L6), tests (core_test L200, api_test L49, RecordingJob part21_test L694).
The link to the GPU Plan and Thesis Check community is the inferred edge from Spatial cache (section 7): ARCHITECTURE L740-741 declares SpatialIndex::build(..., JobContext&) that reports progress and can be cancelled, so the text states it. Meaning: STEP import today and the planned GPU cache build share one progress and cancel interface in core (brief: long work runs as cancellable jobs; building a cache is named a job at L1015).
Bypass check: no code reimplements cancel or progress; cli.cpp L63, L149 and report.cpp L455 only read the cancelled result. Graph gap: header declarations taking JobContext (importer.h L147, part21.h L145, reader.h L34) have no edge to it.

##### Outcome

- Signal: useful

##### Source Nodes

- JobContext
- Parser
- Reader
- ImportJob::Impl
- NullJobContext
- RecordingJob
<!-- context:end -->

## Connections
- [[Q Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_181