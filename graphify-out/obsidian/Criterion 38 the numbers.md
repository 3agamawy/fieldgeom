---
source_file: "docs/reports/STEP3.md"
type: "document"
community: "Community 133"
location: "L15"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_133
---

# Criterion 38: the numbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP3|docs/reports/STEP3.md]] › Step 3: the view, finished
> **Criterion 38: the numbers**
>
> The largest public file is a sprocket of the BenchCAD set: 9.8 MB, 2,930 faces, 6,837 edges.
> Measured in Microsoft Edge at 1920 x 1080 on this computer (GeForce GTX 1080).
>
> | | Largest file | RC chassis (60,230 triangles) | Proposed target |
> |---|---|---|---|
> | Page size | 2.7 MB | 3.4 MB | 5 MB at most |
> | Opening the page (3 runs) | 0.55 to 0.71 s | 0.65 to 0.71 s | 1.5 s at most |
> | One frame while turning (6 runs) | 0.3 to 2.4 ms | 0.4 to 0.5 ms | 16 ms at most, 60 frames a second |
> | Writing the page with `fg view` | 15.2 s | 14.1 s | 30 s at most |
>
> Almost all of the writing time is the CPU reference evaluator. Without slices the largest file
> takes 0.27 s. Making that fast is what step 4, the GPU check, is about.
>

Open in VS Code: [docs/reports/STEP3.md:15](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP3.md:15)
<!-- context:end -->

## Connections
- [[Step 3 the view, finished]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_133