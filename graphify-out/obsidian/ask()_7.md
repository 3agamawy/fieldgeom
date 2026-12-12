---
source_file: "apps/web/src/document.tsx"
type: "code"
community: "Community 74"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.tsx]] · [apps/web/src/document.tsx:145](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/document.tsx:145)

```text
  const ask = () => {
    const n = readNumber(typed);
    const size = n !== null && n > 0;
    setWhy('');
    if (kind === 'walls') return size ? run({ check: kind, under: n }) : setWhy('Type a thickness in mm, above 0.');
    if (kind === 'corners') return size ? run({ check: kind, tool_radius: n, way: WAYS[way]!.way }) : setWhy('Type the radius of the tool in mm, above 0.');
    if (kind === 'reach') return run(other ? { check: kind, way: WAYS[way]!.way, other } : { check: kind, way: WAYS[way]!.way });
    return other ? run({ check: kind, other }) : setWhy('Open the other body as a second file, and choose it here.');
  };
```
<!-- context:end -->

## Connections
- [[ChecksPanel()]] - `contains` [EXTRACTED]
- [[readNumber()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74