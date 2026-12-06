---
type: community
members: 17
---

# Format Sources and Process

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 8
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 4
- [[specsP1|docs/specs/P1.md]]: 2
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
- [[entity_table.inc|src/step/entity_table.inc]]: 1
<!-- context:end -->

## Members
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - concept - docs/OPEN_QUESTIONS.md
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - concept - docs/specs/P1.md
- [[Legal and licensing rules (brief section 7)]] - concept - docs/PROJECT_BRIEF.md
- [[Legal and patent concerns do not steer design and stay out of the repo]] - rationale - docs/PROJECT_BRIEF.md
- [[Process P1 reference papers only from the brief's links and legitimate open copies]] - rationale - docs/DECISIONS.md
- [[Process P2 the git author identity is set for this repository only]] - rationale - docs/DECISIONS.md
- [[Process P3 legal and patent observations are reported in chat only]] - rationale - docs/DECISIONS.md
- [[Process P4 sample CAD files from outside our generator stay in samples, which git ignores]] - rationale - docs/DECISIONS.md
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - rationale - docs/DECISIONS.md
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - rationale - docs/DECISIONS.md
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - rationale - docs/DECISIONS.md
- [[Process decisions (P1 to P9)]] - concept - docs/DECISIONS.md
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - rationale - docs/specs/TEST_PLAN.md
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - concept - docs/specs/P1.md
- [[The ISO STEP standards are paywalled do not copy their text]] - rationale - docs/PROJECT_BRIEF.md
- [[Verify the licence of sample STEP files and keep them out of git]] - rationale - docs/PROJECT_BRIEF.md
- [[entity_table.inc]] - code - src/step/entity_table.inc

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Format_Sources_and_Process
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 10]]
- 4 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Community 45]]
- 2 edges to [[_COMMUNITY_EXPRESS Attribute Tool]]
- 2 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 2 edges to [[_COMMUNITY_Community 51]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 147]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Reference Rules and Papers]]
- 1 edge to [[_COMMUNITY_Reading List Papers]]

## Top bridge nodes
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - degree 8, connects to 4 communities
- [[Process decisions (P1 to P9)]] - degree 10, connects to 3 communities
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - degree 7, connects to 3 communities
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - degree 5, connects to 3 communities
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - degree 4, connects to 3 communities