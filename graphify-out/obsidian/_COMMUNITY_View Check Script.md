---
type: community
members: 2
---

# View Check Script

**Members:** 2 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[check_view.sh|tools/check_view.sh]]: 2
<!-- context:end -->

## Members
- [[check_view.sh]] - code - tools/check_view.sh
- [[check_view.sh script]] - code - tools/check_view.sh

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/View_Check_Script
SORT file.name ASC
```
