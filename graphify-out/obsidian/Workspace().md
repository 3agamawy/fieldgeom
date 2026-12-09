---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 4"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# Workspace()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:106](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:106)

```text
export function Workspace({ model, addMap, fail }: {
  model: number; addMap: RefObject<((file: File) => void) | null>; fail: (why: string) => void;
}) {
  const canvas = useRef<HTMLCanvasElement>(null);
  const cross = useRef<HTMLDivElement>(null);
  const port = useRef<Viewport>(null);
  const [view, setView] = useState<View | null>(null);
  const [patches, setPatches] = useState<(Patch | null)[]>([null]);  // by number. 0 is none
  const [solid, setSolid] = useState<Unpacked | null>(null);
  const [drawing, setDrawing] = useState<Progress | null>(null);
  const [times, setTimes] = useState(() => timings.get(model));
  const [chosen, setChosen] = useState<Omit<Chosen, 'patches'> & { patch?: number; node?: number }>({});
  const [spot, setSpot] = useState<Spot | null>(null);
  const [busy, setBusy] = useState(false);
  const [was] = useState(() => kept.get(model));  // as the tab was left
  const [byFace, setByFace] = useState(was?.byFace ?? true);
  const [showSolid, setShowSolid] = useState(was?.showSolid ?? true);
  const [showEdges, setShowEdges] = useState(was?.showEdges ?? true);
  const [axis, setAxis] = useState<number | null>(was?.axis ?? null);
  const [share, setShare] = useState(was?.share ?? 0.5);  // where the cut is, from 0 to 1 along its axis
  const [flip, setFlip] = useState(was?.flip ?? 1);
  const [layer, setLayer] = useState<Layer | 'none'>(was?.layer ?? 'distance');
  const [outside, setOutside] = useState(was?.outside ?? false);
  const now = useRef<Kept>(null);
  now.current = { axis, share, flip, layer, outside, byFace, showSolid, showEdges };
  const [cutting, setCutting] = useState(false);
  const [map, setMap] = useState<Unpacked | null>(null);
  const [mapping, setMapping] = useState<Progress | null>(null);
  const [range, setRange] = useState(0.1);
  const [typed, setTyped] = useState('');
  const stopMap = useRef<AbortController>(null);
  const known = useRef(1);  // faces asked for so far, and one

  const box = view?.field.box ?? (view?.report.summary.box_mm ? [view.report.summary.box_mm.min, view.report.summary.box_mm.max] as [Vec, Vec] : null);

  // Names for the faces that a new result numbers.
  const learn = async (): Promise<void> => {
    const from = known.current;
    const more = await api.patches(model, from);
    if (from !== known.current) return learn();  // another result was quicker
    known.current += more.length;
    if (more.length) setPatches((list) => [...list, ...more]);
  };
  const wrong = (e: unknown) => fail((e as Error).message);

  const draw = async () => {
    const d = drawingOf(model);
    d.watch = setDrawing;
    if (!d.done) setDrawing(d.progress);
    try {
      const r = await d.solid;
      if (r && port.current) {
        port.current.setSolid(r);
        setSolid(r);
        setTimes(timings.mark(model, 'solid', d.done!));
        await learn();
      }
    } catch (e) {
      if (port.current && !d.stop.signal.aborted) wrong(e);
    } finally {
      if (port.current) setDrawing(null);
    }
  };

  useEffect(() => {
    let gone = false;
    let framed = false;
    try {
      port.current = new Viewport(canvas.current!, cross.current!);
    } catch (e) {
      fail('This browser cannot draw in 3D (WebGL 2): ' + (e as Error).message);
      return;
    }
    api.view(model).then((v) => {
      if (gone) return;
      const b = v.field.box ?? (v.report.summary.box_mm ? [v.report.summary.box_mm.min, v.report.summary.box_mm.max] as [Vec, Vec] : null);
      if (b) port.current!.setBox(b);
      if (was?.camera) port.current!.setCamera(was.camera);
      framed = true;
      port.current!.setOutline(v.outline.parts, v.outline.instances);
```
*… 242 more lines: [apps/web/src/workspace.tsx:106-427](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:106)*
<!-- context:end -->

## Connections
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setRange()]] - `calls` [EXTRACTED]
- [[App()]] - `calls` [EXTRACTED]
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[Report()]] - `calls` [EXTRACTED]
- [[Scale()]] - `calls` [EXTRACTED]
- [[Swatch()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[Viewport]] - `calls` [EXTRACTED]
- [[app.tsx]] - `imports` [EXTRACTED]
- [[click()_1]] - `contains` [EXTRACTED]
- [[css()]] - `calls` [EXTRACTED]
- [[draw()_1]] - `contains` [EXTRACTED]
- [[dropMap()]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[gpuLine()]] - `calls` [EXTRACTED]
- [[learn()]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[niceStep()]] - `calls` [EXTRACTED]
- [[plane()]] - `calls` [EXTRACTED]
- [[point()_2]] - `calls` [EXTRACTED]
- [[readPoint()]] - `calls` [EXTRACTED]
- [[say()]] - `contains` [EXTRACTED]
- [[seconds()]] - `contains` [EXTRACTED]
- [[turnCut()]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]
- [[wrong()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4