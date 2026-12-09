---
source_file: "apps/web/src/app.tsx"
type: "code"
community: "Community 252"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# close()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[app.tsx]] · [apps/web/src/app.tsx:57](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/app.tsx:57)

```text
  const close = (id: number) => {
    forget(id);
    const rest = models.filter((m) => m.id !== id);
    setModels(rest);
    if (active === id) setActive(rest.length ? rest[rest.length - 1]!.id : null);
    api.close(id).catch((e: Error) => setError(e.message));
  };
```
<!-- context:end -->

## Connections
- [[App()]] - `contains` [EXTRACTED]
- [[forget()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252