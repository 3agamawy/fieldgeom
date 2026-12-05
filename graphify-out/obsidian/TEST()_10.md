---
source_file: "tests/core_test.cpp"
type: "code"
community: "Core Unit Tests"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Unit_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[core_test.cpp]] · [tests/core_test.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:33)

graphify keeps one node for all the test cases of a file. They are:

- [`Vec3.Arithmetic`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:33)
- [`Vec3.CrossIsRightHanded`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:46)
- [`Vec3.IsFinite`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:52)
- [`Frame3.DefaultIsIdentity`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:58)
- [`Frame3.MakeFrameIsOrthonormalAndKeepsTheAxis`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:66)
- [`Frame3.MakeFrameKeepsAnExactlyPerpendicularReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:89)
- [`Frame3.MakeFrameRejectsBadInput`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:99)
- [`Frame3.ComposeAndInverse`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:114)
- [`Frame3.AnyPerpendicular`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:141)
- [`Diagnostics.KeepsOrderCountsAndCaps`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:160)
- [`Diagnostics.SeverityNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:194)
- [`JobContext.NullContextNeverCancels`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:200)
- [`ByteSource.MemorySource`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:206)
- [`ByteSource.FileSource`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:222)
- [`ByteSource.BaseName`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:258)
- [`BrepModel.KindNamesAndExactness`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:265)
<!-- context:end -->

## Connections
- [[AnyPerpendicular]] - `references` [EXTRACTED]
- [[Arithmetic]] - `references` [EXTRACTED]
- [[BaseName]] - `references` [EXTRACTED]
- [[BrepModel]] - `references` [EXTRACTED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[ComposeAndInverse]] - `references` [EXTRACTED]
- [[CrossIsRightHanded]] - `references` [EXTRACTED]
- [[DefaultIsIdentity]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FileSource]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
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

#graphify/code #graphify/EXTRACTED #community/Core_Unit_Tests