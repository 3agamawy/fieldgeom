---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L360"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# act()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:360](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:360)

```text
  // ----------------------------------------------------------------------------- the document
  // A step of the document changes the model in place: the page takes its new outline and its
  // new list, and draws it again. What was measured before stays on the screen, marked.
  const act = (what: string, run: () => Promise<Step>) => {
    setStepping(true);
    const took = (s: number) => (s < 0.1 ? `${(1000 * s).toFixed(1)} ms` : `${s.toFixed(2)} s`);
    run().then(async (step: Step) => {
      const [v, d] = await Promise.all([api.view(model), api.document(model)]);
      if (!port.current) return;
      port.current.setOutline(v.outline.parts, v.outline.instances);
      setView(v);
      setDoc(d);
      setState(step.state);
      setLast(`${what}: ${took(step.seconds)} in the engine, in place`);
    }).catch(wrong).finally(() => setStepping(false));
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[took()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252