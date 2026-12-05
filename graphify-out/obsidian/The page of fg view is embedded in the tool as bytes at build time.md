---
source_file: "apps/CMakeLists.txt"
type: "concept"
community: "View Page Builder"
location: "L4"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# The page of fg view is embedded in the tool as bytes at build time

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[appsCMakeLists.txt|apps/CMakeLists.txt]] · [apps/CMakeLists.txt:4-13](vscode://file/C:/Users/3agamawy/fieldgeom/apps/CMakeLists.txt:4)

```cmake
# The page of `fg view`, carried inside the tool as bytes.
set(FG_VIEW_PAGE ${CMAKE_CURRENT_SOURCE_DIR}/fg/view_page.html)
set(FG_VIEW_INC ${CMAKE_CURRENT_BINARY_DIR}/generated/view_page.inc)
add_custom_command(
  OUTPUT ${FG_VIEW_INC}
  COMMAND ${CMAKE_COMMAND} -DINPUT=${FG_VIEW_PAGE} -DOUTPUT=${FG_VIEW_INC} -P
          ${PROJECT_SOURCE_DIR}/tools/embed_file.cmake
  DEPENDS ${FG_VIEW_PAGE} ${PROJECT_SOURCE_DIR}/tools/embed_file.cmake
  COMMENT "Embedding the page of fg view"
  VERBATIM)
```
<!-- context:end -->

## Connections
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `references` [INFERRED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `references` [INFERRED]
- [[appsCMakeLists.txt]] - `references` [EXTRACTED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_Builder