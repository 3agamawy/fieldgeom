---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# data.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/data.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts) · 225 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `3f84a12b6` · Tabs keep their view, and finished solids survive a reload (viewer fixes, item 7)
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// What the service answers (apps/service/service.h) and how it is asked.
```

> [!abstract]- Full source (225 lines)
> ```text
> // What the service answers (apps/service/service.h) and how it is asked.
> import type { MemoryUse } from './gpu.ts';
>
> export type Vec = [number, number, number];
>
> export interface Progress {
>   state: 'queued' | 'running' | 'succeeded' | 'failed' | 'cancelled';
>   stage: string;
>   fraction: number;
>   failure: string;
> }
> export interface ModelState extends Progress { id: number; name: string; bytes: number }
> // `pictures`: of a drawing, how many it has shown so far while it goes on.
> export interface JobStatus extends Progress { id: number; model: number; kind: string; pictures?: number }
> // `memory`: what the bricks of the open files take of what they may (gpu.ts).
> export interface State { models: ModelState[]; jobs: JobStatus[]; memory?: MemoryUse }
>
> export interface Issue {
>   severity: 'info' | 'warning' | 'error' | 'fatal';
>   code: string;
>   id?: number;
>   message: string;
>   effect: string;
> }
> export interface Fingerprint { code: string; complete: boolean; missing: string; equation: string }
> export interface OutlineEdge {
>   id: number;
>   curve: string;
>   faces: number[];
>   drawn: boolean;
>   points: number[];
> }
> export interface OutlinePart {
>   name: string;
>   fingerprints: Fingerprint[];
>   faces: [number, string][];  // entity number in the file, kind of surface
>   edges: OutlineEdge[];
> }
> export interface Instance { part: number; path: string; matrix: number[] }
> export interface View {
>   report: {
>     file: { name: string; format: string; application_protocol?: string; complete: boolean };
>     summary: {
>       parts: number; solids: number; solids_closed: number; faces: number; edges: number;
>       faces_not_exact: number; errors: number; warnings: number; infos: number;
>       faces_by_kind: Record<string, number>;
>       box_mm: { min: Vec; max: Vec; size: Vec } | null;
>     };
>     parts: {
>       name: string; measured_tolerance_mm: number; stated_tolerance_mm: number | null;
>       units: { length: string; length_to_mm: number; stated: boolean };
>     }[];
>     census: { type: string; count: number; treatment: string; kind?: string; reported: number }[];
>     diagnostics: { items: Issue[] };
>   };
>   outline: { parts: OutlinePart[]; instances: Instance[]; instances_complete: boolean };
>   field: {
>     solid: boolean; design: boolean; box?: [Vec, Vec]; fingerprint?: Fingerprint;
>     // The loosest seams of the file, loosest first: the edge and its faces as the file numbers
>     // them, and the gap in mm.
>     seams?: Seam[];
>     diagnostics: Issue[];
>   };
> }
>
> export interface Seam { part: number; edge: number; faces: number[]; gap: number }
>
> // A face as results number it: of an imported part, or of a node of a design.
> export interface Patch {
>   part?: string; part_index?: number; path: string; face?: number; id?: number; surface?: string;
>   node?: number; kind?: string; name?: string; side?: string;
> }
> export interface Sample {
>   point: Vec;
>   value: number | null;
>   error_bound: number | null;  // null: there is none
>   status: 'certified' | 'bound-only' | 'unknown';
>   side: string;
>   gradient: (number | null)[];
>   part?: string;
>   part_index?: number;
>   occurrence?: string;
>   face?: { index: number; entity: number; type: string; surface: string; name: string };
>   node?: { id: number; kind: string; name: string; face: number };
>   feature?: { name: string; kind: string; role: string };
>   closest?: Vec;
> }
> export interface Pick {
>   hit: boolean; certain: boolean; cut: boolean; within?: number; patch?: number; sample?: Sample;
> }
> // The numbers of a face, in the model's frame and mm (apps/service/face.h): of a face of a file,
> // or of a face of a basic shape of a design. The second has `shape`, and no `id`.
> export interface FaceNumbers {
>   id?: number; name: string; part?: string; path?: string; placed: boolean;
>   // A face of a design: the shape that made it, with its sizes as the design states them.
>   node?: number; kind?: string; side?: string;
>   shape?: { kind: string; scale?: number; sizes: { what: string; value?: number; param?: string }[] };
>   feature?: { name: string; kind: string; role: string; number: number; note: string };
>   // The provenance record of the face (include/fieldgeom/core/patch_id.h): 16 hexadecimal digits.
>   provenance?: { id: string; role: string; op_id: number; parent_a: number; parent_b: number };
>   surface?: {
>     kind: string; point?: Vec; normal?: Vec; axis?: { point: Vec; direction: Vec }; radius?: number;
>     diameter?: number; half_angle?: number; half_angle_degrees?: number; radius_at_axis_point?: number;
>     apex?: Vec; radii_at_ends?: number[]; centre?: Vec; major_radius?: number; minor_radius?: number;
>     degrees?: number[]; counts?: number[]; rational?: boolean; direction?: Vec; curve?: string;
>   };
>   edges?: { id: number; kind: string; length?: number; radius?: number; diameter?: number; radii?: number[]; measured_within?: number }[];
>   // A face of a file is named by its number there, a face of a design by its shape and side.
>   neighbours?: { id?: number; surface: string; node?: number; name?: string; kind?: string; side?: string }[];
> }
>
> // ---------------------------------------------------------------------------- binary results
> type Numbers = Float64Array | Float32Array | Uint32Array | Uint8Array | Int8Array;
> const TYPES = { f64: Float64Array, f32: Float32Array, u32: Uint32Array, u8: Uint8Array, i8: Int8Array };
> export interface Unpacked { meta: Record<string, unknown>; arrays: Record<string, Numbers> }
>
> // A pack of the service (apps/service/pack.h), without copying its numbers.
> export function unpack(bytes: ArrayBuffer): Unpacked {
>   const head = new Uint8Array(bytes, 0, 8);
>   if (String.fromCharCode(...head.subarray(0, 4)) !== 'FGB1') throw new Error('not a result of the engine');
>   const length = new DataView(bytes).getUint32(4, true);
>   const header = JSON.parse(new TextDecoder().decode(new Uint8Array(bytes, 8, length))) as {
>     meta: Record<string, unknown>;
>     arrays: Record<string, { type: keyof typeof TYPES; offset: number; count: number }>;
>   };
>   const arrays: Record<string, Numbers> = {};
>   for (const [name, a] of Object.entries(header.arrays)) {
>     arrays[name] = new TYPES[a.type](bytes, 8 + length + a.offset, a.count);
>   }
>   return { meta: header.meta, arrays };
> }
>
> // ---------------------------------------------------------------------------- requests
> async function ask(path: string, init?: RequestInit): Promise<Response> {
>   let answer: Response;
>   try {
>     answer = await fetch('/api/v1/' + path, init);
>   } catch (e) {
>     if (init?.signal?.aborted) throw e;
>     throw new Error('The viewer’s program does not answer. Start it again.');
>   }
>   if (answer.ok) return answer;
>   let why = answer.status === 413 ? 'the file is too large' : 'status ' + answer.status;
>   try {
>     why = ((await answer.json()) as { error: string }).error;
>   } catch { /* the status has to do */ }
>   throw new Error(why);
> }
> const json = async <T>(path: string, init?: RequestInit) => (await (await ask(path, init)).json()) as T;
> const post = <T>(path: string, body: BodyInit | object) =>
>   json<T>(path, { method: 'POST', body: body instanceof Blob ? body : JSON.stringify(body) });
>
> export const api = {
>   state: () => json<State>('state'),
>   open: (file: File) => post<{ id: number }>('models?name=' + encodeURIComponent(file.name), file),
>   close: (model: number) => ask('models/' + model, { method: 'DELETE' }),
>   view: (model: number) => json<View>(`models/${model}/view`),
>   patches: async (model: number, from: number) =>
>     (await json<{ patches: (Patch | null)[] }>(`models/${model}/patches?from=${from}`)).patches,
>   probe: async (model: number, point: Vec) =>
>     (await post<{ points: Sample[] }>(`models/${model}/probe`, { points: [point] })).points[0]!,
>   pick: (model: number, ray: { origin: Vec; direction: Vec; keep?: { point: Vec; normal: Vec } }) =>
>     post<Pick>(`models/${model}/pick`, ray),
>   // A face by its number in the results.
>   face: (model: number, patch: number) => json<FaceNumbers>(`models/${model}/face?patch=${patch}`),
>   surface: (model: number) => post<{ id: number }>(`models/${model}/surface`, {}),
>   slice: (model: number, s: SliceRequest) => post<{ id: number }>(`models/${model}/slice`, s),
>   deviation: (model: number, file: File) =>
>     post<{ id: number }>(`models/${model}/deviation?name=${encodeURIComponent(file.name)}`, file),
>   drop: (job: number) => ask('jobs/' + job, { method: 'DELETE' }),
>   // The latest picture of a drawing that goes on.
>   picture: async (job: number) => unpack(await (await ask(`jobs/${job}/picture`)).arrayBuffer()),
> };
>
> export interface SliceRequest {
>   origin: Vec; u: Vec; v: Vec; width: number; height: number; nx: number; ny: number;
> }
>
> const pause = (ms: number) => new Promise((done) => setTimeout(done, ms));
>
> // Follows a model while it loads. False: it was closed.
> export async function loaded(model: number, report: (p: Progress) => void): Promise<boolean> {
>   for (;;) {
>     const m = (await api.state()).models.find((x) => x.id === model);
>     if (!m) return false;
>     report(m);
>     if (m.state === 'succeeded') return true;
>     if (m.state === 'failed' || m.state === 'cancelled') throw new Error(m.failure || 'cancelled');
>     await pause(60);
>   }
> }
>
> // The reason to stop a job whose model is being closed: the service forgets the job with the model,
> // and asking it to forget the job again would only be refused.
> export const CLOSED = 'its file was closed';
>
> // Follows a job, takes its result, and has the service forget it. Null: it was cancelled, here by
> // `signal` or with its model. With `keep` a finished job stays with the service until its model is
> // closed, so that a reload of the page finds its result.
> export async function finished(started: Promise<{ id: number }>, signal: AbortSignal,
>                                report?: (p: Progress) => void, keep = false): Promise<Unpacked | null> {
>   const { id } = await started;
>   let done = false;
>   let gone = false;
>   try {
>     for (let wait = 15; !signal.aborted; wait = Math.min(150, wait * 1.5)) {
>       const job = (await api.state()).jobs.find((x) => x.id === id);
>       gone = !job;
>       if (!job || job.state === 'cancelled') return null;
>       if (job.state === 'failed') throw new Error(job.failure);
>       if (job.state === 'succeeded') {
>         const bytes = await (await ask(`jobs/${id}/result`)).arrayBuffer();
>         done = !signal.aborted;
>         return signal.aborted ? null : unpack(bytes);
>       }
>       report?.(job);
>       await pause(wait);
>     }
>     return null;
>   } finally {
>     gone ||= signal.aborted && signal.reason === CLOSED;
>     // It may still be gone already, with its model closed in another tab.
>     if (!(keep && done) && !gone) api.drop(id).catch(() => undefined);
>   }
> }
> ```
<!-- context:end -->

## Connections
- [[CLOSED_2]] - `contains` [EXTRACTED]
- [[FaceNumbers]] - `contains` [EXTRACTED]
- [[Fingerprint_2]] - `contains` [EXTRACTED]
- [[Instance_1]] - `contains` [EXTRACTED]
- [[Issue]] - `contains` [EXTRACTED]
- [[JobStatus]] - `contains` [EXTRACTED]
- [[MemoryUse_1]] - `imports` [EXTRACTED]
- [[ModelState]] - `contains` [EXTRACTED]
- [[Numbers]] - `contains` [EXTRACTED]
- [[OutlineEdge]] - `contains` [EXTRACTED]
- [[OutlinePart]] - `contains` [EXTRACTED]
- [[Patch_1]] - `contains` [EXTRACTED]
- [[Pick]] - `contains` [EXTRACTED]
- [[Progress]] - `contains` [EXTRACTED]
- [[Sample_3]] - `contains` [EXTRACTED]
- [[Seam_1]] - `contains` [EXTRACTED]
- [[SliceRequest_1]] - `contains` [EXTRACTED]
- [[State_5]] - `contains` [EXTRACTED]
- [[TYPES_1]] - `contains` [EXTRACTED]
- [[Unpacked_1]] - `contains` [EXTRACTED]
- [[Vec]] - `contains` [EXTRACTED]
- [[View_3]] - `contains` [EXTRACTED]
- [[api]] - `contains` [EXTRACTED]
- [[app.tsx]] - `imports_from` [EXTRACTED]
- [[ask()_1]] - `contains` [EXTRACTED]
- [[finished()]] - `contains` [EXTRACTED]
- [[gpu.ts]] - `imports_from` [EXTRACTED]
- [[json()]] - `contains` [EXTRACTED]
- [[loaded()_1]] - `contains` [EXTRACTED]
- [[look.test.ts]] - `imports_from` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[panels.tsx]] - `imports_from` [EXTRACTED]
- [[pause()_1]] - `contains` [EXTRACTED]
- [[post()]] - `contains` [EXTRACTED]
- [[unpack()]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports_from` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248