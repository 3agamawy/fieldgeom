---
source_file: "tests/core_test.cpp"
type: "code"
community: "Core Unit Tests"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Unit_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[core_test.cpp]] · [tests/core_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:34)

graphify keeps one node for all the test cases of a file. They are:

- [`Vec3.Arithmetic`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:34)
- [`Vec3.CrossIsRightHanded`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:47)
- [`IVec3.CrossEnclosesTheCrossOfEveryPairOfPoints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:53)
- [`Vec3.IsFinite`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:81)
- [`Frame3.DefaultIsIdentity`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:87)
- [`Frame3.MakeFrameIsOrthonormalAndKeepsTheAxis`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:95)
- [`Frame3.MakeFrameKeepsAnExactlyPerpendicularReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:118)
- [`Frame3.MakeFrameRejectsBadInput`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:128)
- [`Frame3.ComposeAndInverse`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:143)
- [`Frame3.AnyPerpendicular`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:170)
- [`Diagnostics.KeepsOrderCountsAndCaps`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:189)
- [`Diagnostics.SeverityNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:223)
- [`JobContext.NullContextNeverCancels`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:229)
- [`ByteSource.MemorySource`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:235)
- [`ByteSource.FileSource`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:251)
- [`ByteSource.BaseName`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:287)
- [`BrepModel.KindNamesAndExactness`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:294)
<!-- context:end -->

## Connections
- [[AnyPerpendicular]] - `references` [EXTRACTED]
- [[Arithmetic]] - `references` [EXTRACTED]
- [[BaseName]] - `references` [EXTRACTED]
- [[BrepModel]] - `references` [EXTRACTED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[ComposeAndInverse]] - `references` [EXTRACTED]
- [[CrossEnclosesTheCrossOfEveryPairOfPoints]] - `references` [EXTRACTED]
- [[CrossIsRightHanded]] - `references` [EXTRACTED]
- [[DefaultIsIdentity]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FileSource]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[IsFinite]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[KeepsOrderCountsAndCaps]] - `references` [EXTRACTED]
- [[KindNamesAndExactness]] - `references` [EXTRACTED]
- [[MakeFrameIsOrthonormalAndKeepsTheAxis]] - `references` [EXTRACTED]
- [[MakeFrameKeepsAnExactlyPerpendicularReference]] - `references` [EXTRACTED]
- [[MakeFrameRejectsBadInput]] - `references` [EXTRACTED]
- [[MemorySource]] - `references` [EXTRACTED]
- [[NullContextNeverCancels]] - `references` [EXTRACTED]
- [[SeverityNames]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[core_test.cpp]] - `contains` [EXTRACTED]
- [[random_vec()]] - `calls` [EXTRACTED]
- [[uniform()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Unit_Tests