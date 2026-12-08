---
source_file: "apps/CMakeLists.txt"
type: "document"
community: "Community 225"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_225
---

# apps/CMakeLists.txt

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/CMakeLists.txt](vscode://file/C:/Users/3agamawy/fieldgeom/apps/CMakeLists.txt) · 26 lines

Recent commits:

- 2026-12-08 · `68ff55b4a` · fg simulate: does a tool come too close to a part or its fixture?
- 2026-12-07 · `8a876e348` · fg fingerprint
- 2026-12-05 · `6e7df464a` · fg: the features command, --set, and the feature in probe's answer
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view
- 2026-12-05 · `bd4f6bebe` · fg probe: the signed distance to a model at a point, or at a file of points
- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cmake
# The command-line tool `fg`. Its commands are a library so that the tests can run them
# (tests/cli_test.cpp). Both are clients of the engine facade.
```

> [!abstract]- Full source (26 lines)
> ```cmake
> # The command-line tool `fg`. Its commands are a library so that the tests can run them
> # (tests/cli_test.cpp). Both are clients of the engine facade.
>
> # The page of `fg view`, carried inside the tool as bytes.
> set(FG_VIEW_PAGE ${CMAKE_CURRENT_SOURCE_DIR}/fg/view_page.html)
> set(FG_VIEW_INC ${CMAKE_CURRENT_BINARY_DIR}/generated/view_page.inc)
> add_custom_command(
>   OUTPUT ${FG_VIEW_INC}
>   COMMAND ${CMAKE_COMMAND} -DINPUT=${FG_VIEW_PAGE} -DOUTPUT=${FG_VIEW_INC} -P
>           ${PROJECT_SOURCE_DIR}/tools/embed_file.cmake
>   DEPENDS ${FG_VIEW_PAGE} ${PROJECT_SOURCE_DIR}/tools/embed_file.cmake
>   COMMENT "Embedding the page of fg view"
>   VERBATIM)
>
> add_library(fg_cli STATIC fg/cli.cpp fg/features.cpp fg/fingerprint.cpp fg/model.cpp fg/probe.cpp fg/simulate.cpp fg/view.cpp
>                           fg/view_slices.cpp ${FG_VIEW_INC})
> target_include_directories(
>   fg_cli
>   PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/fg
>   PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
> target_link_libraries(fg_cli PUBLIC fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_cli)
>
> add_executable(fg fg/main.cpp)
> target_link_libraries(fg PRIVATE fg_cli)
> fg_set_compiler_flags(fg)
> ```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [EXTRACTED]
- [[The executable fg, from main.cpp, linked to the command library]] - `references` [EXTRACTED]
- [[The page of fg view is embedded in the tool as bytes at build time]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_225