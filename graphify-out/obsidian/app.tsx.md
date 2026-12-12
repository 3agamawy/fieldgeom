---
source_file: "apps/web/src/app.tsx"
type: "code"
community: "Community 248"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# app.tsx

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/app.tsx](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/app.tsx) · 121 lines

Recent commits:

- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// The viewer's page: the open files, and one workspace for the file that is shown.
```

> [!abstract]- Full source (121 lines)
> ```text
> // The viewer's page: the open files, and one workspace for the file that is shown.
> import { useCallback, useEffect, useRef, useState } from 'react';
> import { createRoot } from 'react-dom/client';
>
> import { api, loaded } from './data.ts';
> import type { ModelState } from './data.ts';
> import { memoryLine } from './gpu.ts';
> import type { MemoryUse } from './gpu.ts';
> import { Workspace, forget, opened } from './workspace.tsx';
>
> function App() {
>   const [models, setModels] = useState<ModelState[]>([]);
>   const [active, setActive] = useState<number | null>(null);
>   const [error, setError] = useState('');
>   const [over, setOver] = useState(false);
>   const [memory, setMemory] = useState<MemoryUse | undefined>(undefined);
>   const input = useRef<HTMLInputElement>(null);
>
>   // What the bricks of the open files take of the memory they may, every two seconds.
>   useEffect(() => {
>     const look = () => api.state().then((s) => setMemory(s.memory), () => undefined);
>     look();
>     const timer = setInterval(look, 2000);
>     return () => clearInterval(timer);
>   }, []);
>   const addMap = useRef<(file: File) => void>(null);
>
>   const follow = useCallback(async (id: number) => {
>     const update = (m: Partial<ModelState>) =>
>       setModels((list) => list.map((x) => (x.id === id ? { ...x, ...m } : x)));
>     try {
>       if (!(await loaded(id, update))) setModels((list) => list.filter((x) => x.id !== id));
>     } catch (e) {
>       update({ state: 'failed', failure: (e as Error).message });
>     }
>   }, []);
>
>   // After a reload the service still has its models.
>   useEffect(() => {
>     api.state().then(({ models: there }) => {
>       setModels(there);
>       if (there.length) setActive(there[there.length - 1]!.id);
>       there.forEach((m) => void follow(m.id));
>     }, (e: Error) => setError(e.message));
>   }, [follow]);
>
>   const take = useCallback(async (files: Iterable<File>) => {
>     setError('');
>     for (const file of files) {
>       if (/\.stl$/i.test(file.name)) {
>         if (addMap.current) addMap.current(file);
>         else setError('An STL is compared with a part: open the STEP file first.');
>         continue;
>       }
>       const at = performance.now();
>       try {
>         const { id } = await api.open(file);
>         opened(id, at);
>         setModels((list) => [...list, { id, name: file.name, bytes: file.size, state: 'running', stage: '', fraction: 0, failure: '' }]);
>         setActive(id);
>         void follow(id);
>       } catch (e) {
>         setError(`${file.name}: ${(e as Error).message}`);
>       }
>     }
>   }, [follow]);
>
>   const close = (id: number) => {
>     forget(id);
>     const rest = models.filter((m) => m.id !== id);
>     setModels(rest);
>     if (active === id) setActive(rest.length ? rest[rest.length - 1]!.id : null);
>     api.close(id).catch((e: Error) => setError(e.message));
>   };
>
>   const shown = models.find((m) => m.id === active);
>   return (
>     <div id="app" className={over ? 'over' : ''}
>          onDragOver={(e) => { e.preventDefault(); setOver(true); }}
>          onDragLeave={(e) => { if (e.currentTarget === e.target || !e.relatedTarget) setOver(false); }}
>          onDrop={(e) => { e.preventDefault(); setOver(false); void take([...e.dataTransfer.files]); }}>
>       <header>
>         <b>fieldgeom</b>
>         <button className="main" onClick={() => input.current!.click()}>Open a file</button>
>         <input ref={input} id="file" type="file" hidden multiple accept=".stp,.step,.p21,.json,.stl"
>                onChange={(e) => { void take([...e.target.files!]); e.target.value = ''; }} />
>         <nav>
>           {models.map((m) => (
>             <span key={m.id} className={m.id === active ? 'tab on' : 'tab'}>
>               <button onClick={() => setActive(m.id)} title={m.name}>{m.name}</button>
>               <button onClick={() => close(m.id)} aria-label={`Close ${m.name}`} title="Close: the program forgets the file">×</button>
>             </span>
>           ))}
>         </nav>
>         {memory && <span id="memory" className="dim" title={memory.from}>{memoryLine(memory)}</span>}
>         <a href="licenses.txt" target="_blank" className="dim">Licences</a>
>       </header>
>       {error && <div className="error" role="alert">{error}<button onClick={() => setError('')}>OK</button></div>}
>       {!shown && (
>         <div className="empty">
>           <h1>Drop a STEP file here</h1>
>           <p>or a shape file made with fieldgeom. Then an STL of the same part, to see where they differ.</p>
>           <p className="dim">Files stay on this computer, in memory, until you close them.</p>
>         </div>
>       )}
>       {shown && shown.state !== 'succeeded' && (
>         <div className="empty">
>           {shown.state === 'failed'
>             ? <><h1>This file could not be read</h1><p className="bad">{shown.failure}</p></>
>             : <><h1>{shown.name}</h1>
>                 <progress value={shown.fraction} max={1} />
>                 <p>{shown.stage || 'starting'}</p>
>                 <button onClick={() => close(shown.id)}>Cancel</button></>}
>         </div>
>       )}
>       {shown && shown.state === 'succeeded' && <Workspace key={shown.id} model={shown.id} addMap={addMap} fail={setError} />}
>     </div>
>   );
> }
>
> createRoot(document.getElementById('root')!).render(<App />);
> ```
<!-- context:end -->

## Connections
- [[App()]] - `contains` [EXTRACTED]
- [[MemoryUse_1]] - `imports` [EXTRACTED]
- [[ModelState]] - `imports` [EXTRACTED]
- [[Workspace()]] - `imports` [EXTRACTED]
- [[api]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[forget()]] - `imports` [EXTRACTED]
- [[gpu.ts]] - `imports_from` [EXTRACTED]
- [[loaded()_1]] - `imports` [EXTRACTED]
- [[memoryLine()]] - `imports` [EXTRACTED]
- [[opened()]] - `imports` [EXTRACTED]
- [[react]] - `imports_from` [EXTRACTED]
- [[react-dom]] - `imports_from` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248