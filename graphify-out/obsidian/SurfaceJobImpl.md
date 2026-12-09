---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 196"
location: "L340"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# SurfaceJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:340](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:340)

```cpp
// ------------------------------------------------------------------------------ surface
struct SurfaceJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  mesh::SurfaceOptions options;
  unsigned threads = 1;
  mesh::Surface surface;
  std::shared_ptr<GpuKeeper> keeper;
  GpuUse use;
  mutable std::mutex picture_mutex;
  std::shared_ptr<const mesh::Surface> picture;
  std::uint64_t pictures = 0;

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
    mesh::SurfaceOptions asked = options;
    asked.on_round = [this](mesh::Surface s) {
      auto shown = std::make_shared<const mesh::Surface>(std::move(s));
      const std::lock_guard<std::mutex> lock(picture_mutex);
      picture = std::move(shown);
      ++pictures;
    };
    surface = mesh::extract(program, *chosen.evaluator, asked, *this);
    {
      // The solid is there: a picture of it on the way is not needed any more.
      const std::lock_guard<std::mutex> lock(picture_mutex);
      picture.reset();
    }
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
- [[Core_1]] - `inherits` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[Scene_18]] - `references` [EXTRACTED]
- [[Surface_16]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_1]] - `defines` [EXTRACTED]
- [[mutex_4]] - `references` [EXTRACTED]
- [[options_2]] - `defines` [EXTRACTED]
- [[picture]] - `defines` [EXTRACTED]
- [[picture_mutex]] - `defines` [EXTRACTED]
- [[pictures]] - `defines` [EXTRACTED]
- [[scene_13]] - `defines` [EXTRACTED]
- [[shared_ptr_24]] - `references` [EXTRACTED]
- [[surface_12]] - `defines` [EXTRACTED]
- [[threads_1]] - `defines` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]
- [[use_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196