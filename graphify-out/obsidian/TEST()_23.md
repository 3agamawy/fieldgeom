---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L425"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:425](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:425)

graphify keeps one node for all the test cases of a file. They are:

- [`SeamFree.APrimitiveAnswersTheSameWhereverItIsPut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:425): Mark 75, the reference. 200 motions for each primitive: 100 that put it elsewhere, and 100 that turn it onto itself.
- [`SeamFree.TheGpuAnswersTheSameWhereverAPrimitiveIsPut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:473): Mark 75, the GPU: each primitive put elsewhere twice and turned onto itself twice, against the reference of the primitive at home.
- [`SeamFree.OneDescriptionForOnePointSet`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:539): Mark 76. One set of points has one code and one equation, however its shapes are written and wherever it is put.
- [`SeamFree.ADesignAnswersTheSameHoweverItsShapesAreWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:587): Marks 75 and 76 together: the three ways of writing the design give the answers of the first at the same points, on the processor and on the GPU.
- [`SeamFree.WhereAFileWritesItsSeamsDoesNotMatter`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:660): Mark 77. A solid from a file, with every seam elsewhere and in another frame: the same code, and the same answers at the same points of the solid. The equation of a solid from a file lists the file's own edges, seam edges among them. So it is the same text when the solid is only moved, and it follows the file where a seam is written: that is counted, and it is no fault.
- [`SeamFree.TwoFilesForOneSolidGiveTheSameAnswers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:712): Mark 77, two files for one solid: with a seam edge and without one.
<!-- context:end -->

## Connections
- [[ADesignAnswersTheSameHoweverItsShapesAreWritten]] - `references` [EXTRACTED]
- [[APrimitiveAnswersTheSameWhereverItIsPut]] - `references` [EXTRACTED]
- [[OneDescriptionForOnePointSet]] - `references` [EXTRACTED]
- [[SeamFree]] - `references` [EXTRACTED]
- [[TheGpuAnswersTheSameWhereverAPrimitiveIsPut]] - `references` [EXTRACTED]
- [[TwoFilesForOneSolidGiveTheSameAnswers]] - `references` [EXTRACTED]
- [[WhereAFileWritesItsSeamsDoesNotMatter]] - `references` [EXTRACTED]
- [[any_place()_3]] - `calls` [EXTRACTED]
- [[built()]] - `calls` [EXTRACTED]
- [[compare()_1]] - `calls` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[expect_none()]] - `calls` [EXTRACTED]
- [[fingerprint()]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[in_box()_1]] - `calls` [EXTRACTED]
- [[in_frame()]] - `calls` [INFERRED]
- [[leaf()]] - `calls` [EXTRACTED]
- [[loaded()_2]] - `calls` [EXTRACTED]
- [[model_of()_1]] - `calls` [EXTRACTED]
- [[onto_itself()]] - `calls` [EXTRACTED]
- [[placed()_2]] - `calls` [EXTRACTED]
- [[points_at()]] - `calls` [EXTRACTED]
- [[primitives()]] - `calls` [EXTRACTED]
- [[same_face()]] - `calls` [EXTRACTED]
- [[same_face_or_as_near()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[seams_elsewhere()]] - `calls` [EXTRACTED]
- [[to_world()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_279