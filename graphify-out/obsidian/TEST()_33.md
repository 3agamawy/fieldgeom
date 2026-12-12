---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 342"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:196](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:196)

graphify keeps one node for all the test cases of a file. They are:

- [`Mesh.TheDrawnSurfaceIsWithinItsToleranceOfTheTrueOneAndNothingIsMissing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:196): Criterion 39, on the two shapes it names and on the smallest one.
- [`Mesh.TheDemoBlockEnclosesItsVolume`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:226): Sizes that can be worked out by hand: 60 x 40 x 20, two holes of 8, a pocket 30 x 16 x 4.
- [`Mesh.NormalsPointOutOfTheMaterial`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:234): Normals point out of the material: a short step along one is outside, against it inside.
- [`Mesh.ATriangleCarriesTheFaceItLiesOn`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:249): Where one face runs smoothly into the next there is no edge for the triangles to follow. They are cut there, so that a face has its own colour up to its end and not beyond.
- [`Mesh.TheSameWhateverTheNumberOfThreads`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:280)
- [`Mesh.AHopelessShapeEndsAndClaimsNothingWrong`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:290): A shape 123 km long with a ball of 1.3 mm in it: what cannot be resolved must not hang, and must not be claimed.
- [`Mesh.AShapeWithoutAnEndHasNoSurfaceAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:297)
- [`Mesh.TheBarNeverGoesBackAndPicturesChangeNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:319)
- [`Mesh.TheBarMovesWherePointsThatTakeLongLieTogether`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:387)
<!-- context:end -->

## Connections
- [[AHopelessShapeEndsAndClaimsNothingWrong]] - `references` [EXTRACTED]
- [[AShapeWithoutAnEndHasNoSurfaceAndSaysWhy]] - `references` [EXTRACTED]
- [[ATriangleCarriesTheFaceItLiesOn]] - `references` [EXTRACTED]
- [[Mesh_3]] - `references` [EXTRACTED]
- [[NormalsPointOutOfTheMaterial]] - `references` [EXTRACTED]
- [[TheBarMovesWherePointsThatTakeLongLieTogether]] - `references` [EXTRACTED]
- [[TheBarNeverGoesBackAndPicturesChangeNothing]] - `references` [EXTRACTED]
- [[TheDemoBlockEnclosesItsVolume]] - `references` [EXTRACTED]
- [[TheDrawnSurfaceIsWithinItsToleranceOfTheTrueOneAndNothingIsMissing]] - `references` [EXTRACTED]
- [[TheSameWhateverTheNumberOfThreads]] - `references` [EXTRACTED]
- [[draw()_2]] - `calls` [EXTRACTED]
- [[farthest_drawn_point()]] - `calls` [EXTRACTED]
- [[farthest_true_point()]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[open_sides()_1]] - `calls` [EXTRACTED]
- [[scene_34]] - `calls` [EXTRACTED]
- [[shape()_2]] - `calls` [EXTRACTED]
- [[triangle()_1]] - `calls` [EXTRACTED]
- [[volume()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342