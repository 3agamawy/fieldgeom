---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 368"
location: "L215"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_368
---

# E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L7 | **A face name is (feature, role, number) and holds where the face comes from now (node, face).** Rebuilding a feature from other nodes keeps its names and moves their origins, in one command | Whatever refers to "the wall of H1" still finds it after the hole became a counterbored one | Medium |

Open in VS Code: [docs/DECISIONS.md:215](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:215)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_368