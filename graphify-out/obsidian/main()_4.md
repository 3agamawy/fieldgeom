---
source_file: "tools/fetch_refs.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_refs.py]] · [tools/fetch_refs.py:50](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_refs.py:50)

```python
def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default="", help="only fetch entries whose file name contains this text")
    args = ap.parse_args()

    last_hit: dict[str, float] = {}
    results = []
    for name, url in read_manifest():
        if args.only and args.only.lower() not in name.lower():
            continue
        dest = REFS / name
        if dest.exists():
            results.append((name, "present", f"{dest.stat().st_size} bytes"))
            continue
        host = urllib.parse.urlsplit(url).netloc
        wait = PER_HOST_DELAY_S - (time.monotonic() - last_hit.get(host, -1e9))
        if wait > 0:
            time.sleep(wait)
        try:
            data, ctype, final_url = fetch(url)
        except urllib.error.HTTPError as e:
            results.append((name, "FAILED", f"HTTP {e.code} {e.reason}"))
            continue
        except Exception as e:  # noqa: BLE001 - report every failure, keep going
            results.append((name, "FAILED", f"{type(e).__name__}: {e}"))
            continue
        finally:
            last_hit[host] = time.monotonic()
        if data[:5] != b"%PDF-":
            head = data[:60].decode("latin-1", "replace").replace("\n", " ")
            results.append((name, "FAILED", f"not a PDF (type {ctype!r}, final URL {final_url}, starts {head!r})"))
            continue
        dest.write_bytes(data)
        results.append((name, "downloaded", f"{len(data)} bytes"))

    width = max((len(r[0]) for r in results), default=10)
    for name, status, note in results:
        print(f"{name:<{width}}  {status:<10}  {note}")
    return 0
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `indirect_call` [INFERRED]
- [[argparse]] - `calls` [EXTRACTED]
- [[fetch()]] - `calls` [EXTRACTED]
- [[fetch_refs.py]] - `contains` [EXTRACTED]
- [[read_manifest()]] - `calls` [EXTRACTED]
- [[time]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures