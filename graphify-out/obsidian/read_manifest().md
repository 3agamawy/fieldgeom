---
source_file: "tools/fetch_refs.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# read_manifest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_refs.py]] · [tools/fetch_refs.py:33](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_refs.py:33)

```python
def read_manifest() -> list[tuple[str, str]]:
    rows = []
    for line in MANIFEST.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        name, url = line.split("\t")[:2]
        rows.append((name.strip(), url.strip()))
    return rows
```
<!-- context:end -->

## Connections
- [[fetch_refs.py]] - `contains` [EXTRACTED]
- [[main()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures