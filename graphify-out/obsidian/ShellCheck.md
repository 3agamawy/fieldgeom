---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "View Page Builder"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# ShellCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::ShellCheck` · in [[check.h]] · [include/fieldgeom/brep/check.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:25)

```cpp
struct ShellCheck {
  std::uint32_t vertices = 0;
  std::uint32_t edges = 0;
  std::uint32_t faces = 0;
  std::uint32_t loops = 0;
  std::uint32_t pieces = 0;             // groups of faces joined through shared edges
  std::uint32_t open_loops = 0;         // loops whose edges do not join end to start
  std::uint32_t boundary_edges = 0;     // used by one loop only: a hole in the shell
  std::uint32_t nonmanifold_edges = 0;  // used more than twice
  std::uint32_t misoriented_edges = 0;  // used twice in the same direction
  std::uint32_t incomplete_faces = 0;   // faces whose boundary could not be read in full
  bool closed = false;                  // none of the defects above
  // Number of handles (0 for a ball, 1 for a ring). -1: not defined, because the shell is not
  // closed or its counts do not describe a closed surface. Each face is taken to be a patch
  // without handles of its own, which holds whenever every closed surface carries a seam. The
  // one exception that is recognized is a whole torus without edges.
  std::int32_t genus = -1;
};
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `references` [EXTRACTED]
- [[boundary_edges]] - `defines` [EXTRACTED]
- [[check.h]] - `contains` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[closed_3]] - `defines` [EXTRACTED]
- [[edges_1]] - `defines` [EXTRACTED]
- [[faces_4]] - `defines` [EXTRACTED]
- [[genus_1]] - `defines` [EXTRACTED]
- [[incomplete_faces]] - `defines` [EXTRACTED]
- [[int32_t_2]] - `references` [EXTRACTED]
- [[loops_1]] - `defines` [EXTRACTED]
- [[misoriented_edges]] - `defines` [EXTRACTED]
- [[nonmanifold_edges]] - `defines` [EXTRACTED]
- [[open_loops_1]] - `defines` [EXTRACTED]
- [[pieces]] - `defines` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]
- [[vertices_1]] - `defines` [EXTRACTED]
- [[write_shell()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder