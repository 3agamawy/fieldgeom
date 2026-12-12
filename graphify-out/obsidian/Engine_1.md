---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 212"
location: "L313"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine` · in [[engine.h]] · [include/fieldgeom/api/engine.h:313](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:313)

```cpp
class Engine {
 public:
  // An engine with the importers that are built in: STEP.
  static std::unique_ptr<Engine> create(const EngineConfig& config = {});

  ApiVersion version() const noexcept { return {}; }
  ImporterRegistry& importers() noexcept { return importers_; }

  // Starts reading a model and returns at once. The source is read on the job's own thread.
  std::unique_ptr<ImportJob> import(std::unique_ptr<io::ByteSource> source,
                                    const io::ImportOptions& options = {});
  std::unique_ptr<ImportJob> import_file(const std::string& path,
                                         const io::ImportOptions& options = {});

  // The same, and then the model's field: its solids prepared and its graph compiled.
  std::unique_ptr<LoadJob> load(std::unique_ptr<io::ByteSource> source,
                                const io::ImportOptions& options = {});
  std::unique_ptr<LoadJob> load_file(const std::string& path,
                                     const io::ImportOptions& options = {});

  // Starts evaluating the points on the scene's field and returns at once. The answers are those
  // of the reference evaluator, whatever the number of threads, unless options.within_mm allows
  // the graphics card.
  std::unique_ptr<EvalJob> evaluate(std::shared_ptr<const Scene> scene, std::vector<Vec3> points,
                                    const eval::EvalOptions& options = {});

  // Starts drawing the scene's surface and returns at once. The triangles do not depend on the
  // number of threads. With the graphics card they can differ, within the same tolerance.
  std::unique_ptr<SurfaceJob> surface(std::shared_ptr<const Scene> scene,
                                      const mesh::SurfaceOptions& options = {});

  // The other two ways to a picture (SurfacePath). Each starts and returns at once, and asks the
  // same field as surface() does, on the GPU when options.within_mm allows it.
  std::unique_ptr<DirectJob> view_direct(std::shared_ptr<const Scene> scene, DirectRequest request);
  std::unique_ptr<WitnessJob> witnesses(std::shared_ptr<const Scene> scene,
                                        WitnessRequest request = {});

  // The checks of fieldgeom/api/checks.h as jobs. Each starts and returns at once.
  std::unique_ptr<ScanJob> scan(std::shared_ptr<const Scene> scene, ScanRequest request);
  std::unique_ptr<DfmJob> dfm(std::shared_ptr<const Scene> scene, DfmRequest request);

  // Starts scoring simulated motions and returns at once. Jobs of one engine take turns, and what
  // stands around the part stays ready from one to the next. Processor and graphics card give the
  // same scores.
  std::unique_ptr<SimulateJob> simulate(Simulation simulation);

  // The memory for bricks, and what the scenes' bricks take of it now.
  MemoryUse memory() const;
  // The scene will not be asked about again: its bricks leave the card, and their memory is free
  // for others once the jobs that still use them have ended.
  void forget(const std::shared_ptr<const Scene>& scene);

 private:
  explicit Engine(const EngineConfig& config);
  EngineConfig config_;
  std::shared_ptr<GpuKeeper> keeper_;  // null: no graphics card
  std::shared_ptr<Simulator> simulator_;
  ImporterRegistry importers_;
};
```
<!-- context:end -->

## Connections
- [[dot-create()]] - `method` [EXTRACTED]
- [[dot-dfm()]] - `method` [EXTRACTED]
- [[dot-evaluate()]] - `method` [EXTRACTED]
- [[dot-forget()]] - `method` [EXTRACTED]
- [[dot-import()]] - `method` [EXTRACTED]
- [[dot-import_file()]] - `method` [EXTRACTED]
- [[dot-importers()]] - `method` [EXTRACTED]
- [[dot-load()]] - `method` [EXTRACTED]
- [[dot-load_file()]] - `method` [EXTRACTED]
- [[dot-memory()]] - `method` [EXTRACTED]
- [[dot-scan()]] - `method` [EXTRACTED]
- [[dot-simulate()]] - `method` [EXTRACTED]
- [[dot-surface()]] - `method` [EXTRACTED]
- [[dot-version()]] - `method` [EXTRACTED]
- [[dot-view_direct()]] - `method` [EXTRACTED]
- [[dot-witnesses()]] - `method` [EXTRACTED]
- [[Enginecreate()]] - `method` [EXTRACTED]
- [[Enginedfm()]] - `method` [EXTRACTED]
- [[Engineevaluate()]] - `method` [EXTRACTED]
- [[Engineforget()]] - `method` [EXTRACTED]
- [[Engineimport()]] - `method` [EXTRACTED]
- [[Engineimport_file()]] - `method` [EXTRACTED]
- [[Engineload()]] - `method` [EXTRACTED]
- [[Engineload_file()]] - `method` [EXTRACTED]
- [[Enginememory()]] - `method` [EXTRACTED]
- [[Enginescan()]] - `method` [EXTRACTED]
- [[Enginesimulate()]] - `method` [EXTRACTED]
- [[Enginesurface()]] - `method` [EXTRACTED]
- [[Engineview_direct()]] - `method` [EXTRACTED]
- [[Enginewitnesses()]] - `method` [EXTRACTED]
- [[EngineConfig]] - `references` [EXTRACTED]
- [[GpuKeeper_1]] - `references` [EXTRACTED]
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - `implements` [INFERRED]
- [[ImporterRegistry]] - `references` [EXTRACTED]
- [[P1.10 engine facade, importer registry, import as a job]] - `implements` [INFERRED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `rationale_for` [INFERRED]
- [[Simulator_1]] - `references` [EXTRACTED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `implements` [EXTRACTED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `references` [INFERRED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[compare()_3]] - `references` [INFERRED]
- [[config_]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[evaluate_slices()]] - `references` [INFERRED]
- [[keeper_]] - `defines` [EXTRACTED]
- [[load_model()]] - `references` [INFERRED]
- [[loaded()_3]] - `references` [INFERRED]
- [[loaded()]] - `references` [INFERRED]
- [[loaded()_2]] - `references` [INFERRED]
- [[shared_ptr_23]] - `references` [EXTRACTED]
- [[simulator_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212