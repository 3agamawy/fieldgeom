---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.tsx]] · [apps/web/src/document.tsx:143](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx:143)

```text
  // The other open files: a second body for a clearance, or a fixture in a tool's way.
  const look = () => api.state().then((s) => setOthers(s.models.filter((m) => m.id !== model && m.state === 'succeeded')), () => undefined);
```
<!-- context:end -->

## Connections
- [[ChecksPanel()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74