---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L330"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# click()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:330](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:330)

```text
  const click = async (ray: { origin: Vec; direction: Vec }, onMap: Vec | null) => {
    if (!view?.field.solid) return;
    setBusy(true);
    try {
      if (onMap) {
        say({ sample: await api.probe(model, onMap), what: 'On the STL', certain: true });
        return;
      }
      if (map) return;
      const p: Pick = await api.pick(model, cut ? { ...ray, keep: cut } : ray);
      if (!p.hit) {
        setSpot(null);
        setChosen({});
        port.current?.setMark(null);
        if (!p.certain) fail('Nothing certain is known along this line.');
        return;
      }
      await learn();
      const s = p.sample!;
      setChosen({ part: s.part_index, face: s.face?.index, patch: p.patch });
      say({ sample: s, what: p.cut ? 'On the cut, inside the material' : 'On the surface', certain: p.certain, within: p.within });
      // The numbers of a face of the file, when they come, while this spot is still shown.
      if (!p.cut && s.face && p.patch) {
        const numbers = await api.face(model, p.patch);
        setSpot((now) => (now?.sample === s ? { ...now, numbers } : now));
      }
    } catch (e) {
      wrong(e);
    } finally {
      setBusy(false);
    }
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]
- [[say()]] - `calls` [EXTRACTED]
- [[wrong()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252