---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 32"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# _find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:37](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:37)

```python
def _find() -> c.CDLL:
    name = "fieldgeom_native.dll" if sys.platform == "win32" else "libfieldgeom_native.so"
    path = Path(os.environ.get("FIELDGEOM_NATIVE", Path(__file__).with_name(name)))
    if not path.exists():
        raise ImportError(f"{path} is missing: build the target fieldgeom_native")
    lib = c.CDLL(str(path))
    if lib.fg_abi() != _ABI:
        raise ImportError(f"{path} is from another version of fieldgeom")
    p, s, i, u32, u64, d = c.c_void_p, c.c_char_p, c.c_int, c.c_uint32, c.c_uint64, c.c_double
    for function, result, arguments in (
        ("fg_engine", p, (c.c_uint, i, p, i)),
        ("fg_engine_free", None, (p,)),
        ("fg_load", p, (p, s, s, u64, p, i)),
        ("fg_scene_free", None, (p,)),
        ("fg_scene_about", i, (p, p, p, i)),
        ("fg_round_features", i, (p, p, i)),
        ("fg_changed", p, (p, s, p, p, i)),
        ("fg_distances", i, (p, p, p, u64, d, p, p, p, p, p, i)),
        ("fg_tool", i, (p, p, i, p)),
        ("fg_motions", p, (p, u32, p, p, u32, u32, p, i)),
        ("fg_motions_free", None, (p,)),
        ("fg_simulate", p, (p, p, p, p, u32, p, s, p, u64, d, i, p, i)),
        ("fg_result_free", None, (p,)),
        ("fg_result_about", None, (p, p, p, p, i)),
        ("fg_result_read", None, (p, p, p, p)),
        ("fg_result_patches", None, (p, p)),
        ("fg_result_problem", None, (p, u32, p, i)),
    ):
        getattr(lib, function).restype = result
        getattr(lib, function).argtypes = arguments
    return lib
```
<!-- context:end -->

## Connections
- [[CDLL]] - `references` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32