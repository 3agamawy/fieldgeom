---
source_file: "apps/web/src/app.tsx"
type: "code"
community: "Community 287"
location: "L9"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# App()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[app.tsx]] · [apps/web/src/app.tsx:9](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/app.tsx:9)

```text
function App() {
  const [models, setModels] = useState<ModelState[]>([]);
  const [active, setActive] = useState<number | null>(null);
  const [error, setError] = useState('');
  const [over, setOver] = useState(false);
  const input = useRef<HTMLInputElement>(null);
  const addMap = useRef<(file: File) => void>(null);

  const follow = useCallback(async (id: number) => {
    const update = (m: Partial<ModelState>) =>
      setModels((list) => list.map((x) => (x.id === id ? { ...x, ...m } : x)));
    try {
      if (!(await loaded(id, update))) setModels((list) => list.filter((x) => x.id !== id));
    } catch (e) {
      update({ state: 'failed', failure: (e as Error).message });
    }
  }, []);

  // After a reload the service still has its models.
  useEffect(() => {
    api.state().then(({ models: there }) => {
      setModels(there);
      if (there.length) setActive(there[there.length - 1]!.id);
      there.forEach((m) => void follow(m.id));
    }, (e: Error) => setError(e.message));
  }, [follow]);

  const take = useCallback(async (files: Iterable<File>) => {
    setError('');
    for (const file of files) {
      if (/\.stl$/i.test(file.name)) {
        if (addMap.current) addMap.current(file);
        else setError('An STL is compared with a part: open the STEP file first.');
        continue;
      }
      const at = performance.now();
      try {
        const { id } = await api.open(file);
        opened(id, at);
        setModels((list) => [...list, { id, name: file.name, bytes: file.size, state: 'running', stage: '', fraction: 0, failure: '' }]);
        setActive(id);
        void follow(id);
      } catch (e) {
        setError(`${file.name}: ${(e as Error).message}`);
      }
    }
  }, [follow]);

  const close = (id: number) => {
    forget(id);
    const rest = models.filter((m) => m.id !== id);
    setModels(rest);
    if (active === id) setActive(rest.length ? rest[rest.length - 1]!.id : null);
    api.close(id).catch((e: Error) => setError(e.message));
  };

  const shown = models.find((m) => m.id === active);
  return (
    <div id="app" className={over ? 'over' : ''}
         onDragOver={(e) => { e.preventDefault(); setOver(true); }}
         onDragLeave={(e) => { if (e.currentTarget === e.target || !e.relatedTarget) setOver(false); }}
         onDrop={(e) => { e.preventDefault(); setOver(false); void take([...e.dataTransfer.files]); }}>
      <header>
        <b>fieldgeom</b>
        <button className="main" onClick={() => input.current!.click()}>Open a file</button>
        <input ref={input} id="file" type="file" hidden multiple accept=".stp,.step,.p21,.json,.stl"
               onChange={(e) => { void take([...e.target.files!]); e.target.value = ''; }} />
        <nav>
          {models.map((m) => (
            <span key={m.id} className={m.id === active ? 'tab on' : 'tab'}>
              <button onClick={() => setActive(m.id)} title={m.name}>{m.name}</button>
              <button onClick={() => close(m.id)} aria-label={`Close ${m.name}`} title="Close: the program forgets the file">×</button>
            </span>
          ))}
        </nav>
        <a href="licenses.txt" target="_blank" className="dim">Licences</a>
      </header>
      {error && <div className="error" role="alert">{error}<button onClick={() => setError('')}>OK</button></div>}
      {!shown && (
        <div className="empty">
```
*… 19 more lines: [apps/web/src/app.tsx:9-107](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/app.tsx:9)*
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[app.tsx]] - `contains` [EXTRACTED]
- [[close()]] - `contains` [EXTRACTED]
- [[loaded()]] - `calls` [EXTRACTED]
- [[opened()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287