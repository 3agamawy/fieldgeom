---
type: community
members: 1
---

# Expected Models Include

**Members:** 1 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[expected_models.inc|tests/data/step/expected_models.inc]]: 1
<!-- context:end -->

## Members
- [[expected_models.inc]] - code - tests/data/step/expected_models.inc

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Models_Include
SORT file.name ASC
```
