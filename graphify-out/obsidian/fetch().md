---
source_file: "tools/fetch_refs.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# fetch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_refs.py]] · [tools/fetch_refs.py:44](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_refs.py:44)

```python
def fetch(url: str) -> tuple[bytes, str, str]:
    req = urllib.request.Request(url, headers={"User-Agent": USER_AGENT, "Accept": "application/pdf,*/*"})
    with urllib.request.urlopen(req, timeout=TIMEOUT_S) as resp:
        return resp.read(), resp.headers.get("Content-Type", ""), resp.geturl()
```
<!-- context:end -->

## Connections
- [[fetch_refs.py]] - `contains` [EXTRACTED]
- [[main()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures