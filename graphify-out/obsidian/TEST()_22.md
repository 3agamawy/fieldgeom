---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:194](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:194)

graphify keeps one node for all the test cases of a file. They are:

- [`Mesh.TheDrawnSurfaceIsWithinItsToleranceOfTheTrueOneAndNothingIsMissing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:194): Criterion 39, on the two shapes it names and on the smallest one.
- [`Mesh.TheDemoBlockEnclosesItsVolume`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:224): Sizes that can be worked out by hand: 60 x 40 x 20, two holes of 8, a pocket 30 x 16 x 4.
- [`Mesh.NormalsPointOutOfTheMaterial`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:232): Normals point out of the material: a short step along one is outside, against it inside.
- [`Mesh.TheSameWhateverTheNumberOfThreads`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:245)
- [`Mesh.AHopelessShapeEndsAndClaimsNothingWrong`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:255): A shape 123 km long with a ball of 1.3 mm in it: what cannot be resolved must not hang, and must not be claimed.
- [`Mesh.AShapeWithoutAnEndHasNoSurfaceAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:262)
<!-- context:end -->

## Connections
- [[AHopelessShapeEndsAndClaimsNothingWrong]] - `references` [EXTRACTED]
- [[AShapeWithoutAnEndHasNoSurfaceAndSaysWhy]] - `references` [EXTRACTED]
- [[Graph]] - `references` [INFERRED]
- [[Mesh]] - `references` [EXTRACTED]
- [[NormalsPointOutOfTheMaterial]] - `references` [EXTRACTED]
- [[TheDemoBlockEnclosesItsVolume]] - `references` [EXTRACTED]
- [[TheDrawnSurfaceIsWithinItsToleranceOfTheTrueOneAndNothingIsMissing]] - `references` [EXTRACTED]
- [[TheSameWhateverTheNumberOfThreads]] - `references` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[farthest_drawn_point()]] - `calls` [EXTRACTED]
- [[farthest_true_point()]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[open_sides()]] - `calls` [EXTRACTED]
- [[shape()_2]] - `calls` [EXTRACTED]
- [[triangle()]] - `calls` [EXTRACTED]
- [[volume()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46