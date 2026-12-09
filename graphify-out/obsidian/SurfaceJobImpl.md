---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L317"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# SurfaceJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:317](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:317)

```cpp
// ------------------------------------------------------------------------------ surface
struct SurfaceJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  mesh::SurfaceOptions options;
  unsigned threads = 1;
  mesh::Surface surface;
  std::shared_ptr<GpuKeeper> keeper;
  GpuUse use;

  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to draw" : "the scene has no field to draw";
      return JobState::Failed;
    }
    if (scene->faces == nullptr || simple(*scene->program)) {
      draw(Way::Formula, *scene->program);
      const bool good = surface.suspect == 0 && surface.open == 0 && !surface.triangles.empty();
      if (cancelled() || good || scene->field() == scene->program) return end();
    }
    draw(Way::Faces, *scene->field());
    return end();
  }

 private:
  // Pieces that run into each other, like the walls and corners of a rounded pocket, have seams
  // that the faces do not have, and the picture from the formula is slow there.
  static bool simple(const compile::Program& design) {
    compile::Formula formula;
    std::string why;
    return design.leaves.size() <= kMostSimple && compile::make_formula(design, formula, why) &&
           formula.plates.empty();
  }
  void draw(Way way, const compile::Program& program) {
    const Chosen chosen(keeper.get(), kNoCard, scene, way, threads, use);
    surface = mesh::extract(program, *chosen.evaluator, options, *this);
    chosen.report(use);
  }
  JobState end() {
    if (!cancelled()) return JobState::Succeeded;
    surface = {};
    return JobState::Cancelled;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-draw()]] - `method` [EXTRACTED]
- [[dot-end()]] - `method` [EXTRACTED]
- [[dot-run()_11]] - `method` [EXTRACTED]
- [[dot-simple()]] - `method` [EXTRACTED]
- [[Core_2]] - `inherits` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_2]] - `references` [EXTRACTED]
- [[Scene_26]] - `references` [EXTRACTED]
- [[Surface_3]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_1]] - `defines` [EXTRACTED]
- [[options_2]] - `defines` [EXTRACTED]
- [[scene_4]] - `defines` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]
- [[surface_4]] - `defines` [EXTRACTED]
- [[threads_1]] - `defines` [EXTRACTED]
- [[use_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109