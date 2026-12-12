---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L179"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Workspace()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:179](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:179)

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
  const [off, setOff] = useState<Off>(was?.off ?? new Set());  // parts and faces that are hidden
  const [axis, setAxis] = useState<number | null>(was?.axis ?? null);
  const [share_, setShare] = useState(was?.share ?? 0.5);  // where the cut is, from 0 to 1 along its axis
  const [flip, setFlip] = useState(was?.flip ?? 1);
  const [layer, setLayer] = useState<Layer | 'none'>(was?.layer ?? 'distance');
  const [outside, setOutside] = useState(was?.outside ?? false);
  const now = useRef<Kept>(null);
  // The three ways to a picture (doc.ts), and what the other two have for the model.
  // A tab that was left keeps its way. A new one takes the way of the link, if the link names one.
  const [path, setPath] = useState<SurfacePath>(was?.path ?? pathOfAddress(location.hash) ?? FIRST_PATH);
  const [pointsOf, setPointsOf] = useState<Unpacked | null>(null);
  const [directOf, setDirectOf] = useState<Unpacked | null>(null);
  const [forming, setForming] = useState('');
  const [moves, setMoves] = useState(0);
  now.current = { axis, share: share_, flip, layer, outside, byFace, showSolid, showEdges, off, path };
  // The model as a document. `state` goes up with every step and never comes back: a result made
  // on another number is of the model as it was.
  const [doc, setDoc] = useState<Doc | null>(null);
  const [state, setState] = useState<number | undefined>(undefined);
  const [stepping, setStepping] = useState(false);
  const [last, setLast] = useState('');
  const [check, setCheck] = useState<Check | null>(null);
  const [checking, setChecking] = useState<Progress | null>(null);
  const stopCheck = useRef<AbortController>(null);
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

  const draw = async (on: number) => {
    const d = drawingOf(model, on);
    d.watch = setDrawing;
    // The triangles so far, while the drawing goes on.
    d.show = (r) => {
      if (!port.current) return;
      port.current.setSolid(r);
      setTimes(timings.mark(model, 'picture', performance.now()));
      void learn();
    };
    if (d.picture && d.done === undefined) d.show(d.picture);
    if (!d.done) setDrawing(d.progress);
    try {
      const r = await d.solid;
      if (r && port.current && drawings.get(model) === d) {
        port.current.setSolid(r);
        setSolid(r);
        setTimes(timings.mark(model, 'solid', d.done!));
```
*… 320 more lines: [apps/web/src/workspace.tsx:179-578](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:179)*
<!-- context:end -->

## Connections
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setPath()]] - `calls` [EXTRACTED]
- [[dot-setRange()]] - `calls` [EXTRACTED]
- [[App()]] - `calls` [EXTRACTED]
- [[ChecksPanel()]] - `calls` [EXTRACTED]
- [[DocumentPanel()]] - `calls` [EXTRACTED]
- [[Prints()]] - `calls` [EXTRACTED]
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[Report()]] - `calls` [EXTRACTED]
- [[Scale()]] - `calls` [EXTRACTED]
- [[Swatch()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[Viewport]] - `calls` [EXTRACTED]
- [[act()]] - `contains` [EXTRACTED]
- [[app.tsx]] - `imports` [EXTRACTED]
- [[click()_1]] - `contains` [EXTRACTED]
- [[css()]] - `calls` [EXTRACTED]
- [[directCut()]] - `calls` [EXTRACTED]
- [[directLine()]] - `calls` [EXTRACTED]
- [[draw()]] - `contains` [EXTRACTED]
- [[dropMap()]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[gpuLine()]] - `calls` [EXTRACTED]
- [[groupsOf()]] - `calls` [EXTRACTED]
- [[hidden()]] - `calls` [EXTRACTED]
- [[isStale()]] - `calls` [EXTRACTED]
- [[learn()]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[more()]] - `contains` [EXTRACTED]
- [[niceStep()]] - `calls` [EXTRACTED]
- [[pathOfAddress()]] - `calls` [EXTRACTED]
- [[plane()]] - `calls` [EXTRACTED]
- [[point()_2]] - `calls` [EXTRACTED]
- [[pointsLine()]] - `calls` [EXTRACTED]
- [[readOutLines()]] - `calls` [EXTRACTED]
- [[readPoint()]] - `calls` [EXTRACTED]
- [[reason()]] - `calls` [EXTRACTED]
- [[runCheck()]] - `contains` [EXTRACTED]
- [[say()]] - `contains` [EXTRACTED]
- [[seconds()]] - `contains` [EXTRACTED]
- [[share()]] - `calls` [EXTRACTED]
- [[show()]] - `contains` [EXTRACTED]
- [[switchGroup()]] - `calls` [EXTRACTED]
- [[switchMember()]] - `calls` [EXTRACTED]
- [[turnCut()]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]
- [[wrong()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252