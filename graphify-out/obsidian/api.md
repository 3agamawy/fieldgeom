---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 240"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# api

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:234](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:234)

```text
export const api = {
  state: () => json<State>('state'),
  open: (file: File) => post<{ id: number }>('models?name=' + encodeURIComponent(file.name), file),
  close: (model: number) => ask('models/' + model, { method: 'DELETE' }),
  view: (model: number) => json<View>(`models/${model}/view`),
  patches: async (model: number, from: number) =>
    (await json<{ patches: (Patch | null)[] }>(`models/${model}/patches?from=${from}`)).patches,
  probe: async (model: number, point: Vec) =>
    (await post<{ points: Sample[] }>(`models/${model}/probe`, { points: [point] })).points[0]!,
  pick: (model: number, ray: { origin: Vec; direction: Vec; keep?: { point: Vec; normal: Vec } }) =>
    post<Pick>(`models/${model}/pick`, ray),
  // A face by its number in the results.
  face: (model: number, patch: number) => json<FaceNumbers>(`models/${model}/face?patch=${patch}`),
  // The three ways to a picture (docs/specs/PHASE_1_5.md, #8): triangles, one view straight from
  // the field, and points on the surface.
  surface: (model: number) => post<{ id: number }>(`models/${model}/surface`, {}),
  direct: (model: number, camera: DirectCamera, cut?: DirectCut) => post<{ id: number }>(`models/${model}/direct`, cut ? { camera, cut } : { camera }),
  witnesses: (model: number) => post<{ id: number }>(`models/${model}/witnesses`, {}),
  // The model as a document: what it is, and the steps that change it in place.
  document: (model: number) => json<Doc>(`models/${model}/document`),
  set: (model: number, sizes: Record<string, number>) => post<Step>(`models/${model}/set`, { sizes }),
  edit: (model: number, edit: RoundEdit) => post<Step>(`models/${model}/edit`, edit),
  undo: (model: number) => post<Step>(`models/${model}/undo`, {}),
  redo: (model: number) => post<Step>(`models/${model}/redo`, {}),
  record: (model: number, patch: number) => json<FaceRecord>(`models/${model}/record?patch=${patch}`),
  fingerprint: (model: number) => post<PrintCheck>(`models/${model}/fingerprint`, {}),
  curvature: (model: number, point: Vec) => post<Curvature>(`models/${model}/curvature`, { point }),
  dfm: (model: number, request: DfmRequest) => post<{ id: number }>(`models/${model}/dfm`, request),
  slice: (model: number, s: SliceRequest) => post<{ id: number }>(`models/${model}/slice`, s),
  deviation: (model: number, file: File) =>
    post<{ id: number }>(`models/${model}/deviation?name=${encodeURIComponent(file.name)}`, file),
  // Once only. A job can have two owners for a moment: the one that follows it, and the one that
  // clears away what an edit made stale. The second request would only be refused.
  drop: async (job: number): Promise<void> => {
    if (dropped.has(job)) return;
    dropped.add(job);
    await ask('jobs/' + job, { method: 'DELETE' });
  },
  // The latest picture of a drawing that goes on.
  picture: async (job: number) => unpack(await (await ask(`jobs/${job}/picture`)).arrayBuffer()),
};
```
<!-- context:end -->

## Connections
- [[app.tsx]] - `imports` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240