---
type: community
members: 24
---

# Format Sources and Process

**Members:** 24 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 9
- [[specsP1|docs/specs/P1.md]]: 5
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 4
- [[reportsP1|docs/reports/P1.md]]: 3
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 2
- [[entity_table.inc|src/step/entity_table.inc]]: 1
<!-- context:end -->

## Members
- [[1,478 faces (18.5%) are not exact yet on a B-spline surface or bounded by a B-spline edge]] - concept - docs/reports/P1.md
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - concept - docs/OPEN_QUESTIONS.md
- [[Faces 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges 50.9% line, 38.7% circle, 9.2% B-spline]] - concept - docs/reports/P1.md
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - concept - docs/specs/P1.md
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[Legal and licensing rules (brief section 7)]] - concept - docs/PROJECT_BRIEF.md
- [[Legal and patent concerns do not steer design and stay out of the repo]] - rationale - docs/PROJECT_BRIEF.md
- [[Measured on the 37 public files 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet]] - concept - docs/OPEN_QUESTIONS.md
- [[Not in P1 distance, sign, B-spline evaluation, display, face matching, writing STEP]] - concept - docs/specs/P1.md
- [[Process P1 reference papers only from the brief's links and legitimate open copies]] - rationale - docs/DECISIONS.md
- [[Process P2 the git author identity is set for this repository only]] - rationale - docs/DECISIONS.md
- [[Process P3 legal and patent observations are reported in chat only]] - rationale - docs/DECISIONS.md
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - rationale - docs/DECISIONS.md
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - rationale - docs/DECISIONS.md
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - rationale - docs/DECISIONS.md
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - rationale - docs/DECISIONS.md
- [[Process decisions (P1 to P9)]] - concept - docs/DECISIONS.md
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - concept - docs/specs/P1.md
- [[The ISO STEP standards are paywalled do not copy their text]] - rationale - docs/PROJECT_BRIEF.md
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - concept - docs/reports/P1.md
- [[Verify the licence of sample STEP files and keep them out of git]] - rationale - docs/PROJECT_BRIEF.md
- [[docsDECISIONS]] - document - docs/DECISIONS.md
- [[entity_table.inc]] - code - src/step/entity_table.inc
- [[specsP1]] - document - docs/specs/P1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Format_Sources_and_Process
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 10]]
- 4 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 3 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 3 edges to [[_COMMUNITY_Community 61]]
- 2 edges to [[_COMMUNITY_Community 45]]
- 2 edges to [[_COMMUNITY_Community 0]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_EXPRESS Attribute Tool]]
- 2 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 2 edges to [[_COMMUNITY_Community 94]]
- 2 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Community 30]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Reading List Papers]]

## Top bridge nodes
- [[specsP1]] - degree 13, connects to 9 communities
- [[docsDECISIONS]] - degree 7, connects to 6 communities
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - degree 4, connects to 3 communities
- [[Process decisions (P1 to P9)]] - degree 10, connects to 2 communities
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - degree 8, connects to 2 communities