---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Prints()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:88](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:88)

```text
// The loosest seams of the file (shown only when SHOWN.seams says so) and the fingerprint. They
// stand below the parts and the checks.
export function Prints({ view }: { view: View }) {
  const prints = printsOf(view);
  const seams = SHOWN.seams && (view.field.seams?.length ?? 0) > 0;
  if (!seams && prints.length === 0) return null;
  return (
    <section id="prints">
      {seams && <><h2>Loosest seams</h2>
        <div id="seams">
          <p className="dim">Where the file's edges and faces miss each other most. A distance is trusted to twice the gap of the seams near it.</p>
          {view.field.seams!.map((seam, i) => <div key={i} className="mono seam">
            {seamLine(seam, view.outline.parts.length > 1 ? view.outline.parts[seam.part]?.name || `part ${seam.part + 1}` : undefined)}</div>)}
        </div></>}
      {prints.length > 0 && <><h2>Fingerprint</h2>
        {prints.slice(0, 3).map((p, i) => <Print key={i} {...p} />)}
        {prints.length > 3 && <Fold title={`${prints.length - 3} more`}>{() => prints.slice(3).map((p, i) => <Print key={i} {...p} />)}</Fold>}</>}
    </section>
  );
}
```
<!-- context:end -->

## Connections
- [[Fold()]] - `calls` [EXTRACTED]
- [[Print()]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[printsOf()]] - `calls` [EXTRACTED]
- [[seamLine()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107