---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 252"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# api

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:143](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:143)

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
  surface: (model: number) => post<{ id: number }>(`models/${model}/surface`, {}),
  slice: (model: number, s: SliceRequest) => post<{ id: number }>(`models/${model}/slice`, s),
  deviation: (model: number, file: File) =>
    post<{ id: number }>(`models/${model}/deviation?name=${encodeURIComponent(file.name)}`, file),
  drop: (job: number) => ask('jobs/' + job, { method: 'DELETE' }),
  // The latest picture of a drawing that goes on.
  picture: async (job: number) => unpack(await (await ask(`jobs/${job}/picture`)).arrayBuffer()),
};
```
<!-- context:end -->

## Connections
- [[app.tsx]] - `imports` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252