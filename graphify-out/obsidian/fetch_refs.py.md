---
source_file: "tools/fetch_refs.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# fetch_refs.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/fetch_refs.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_refs.py) · 92 lines

Recent commits:

- 2026-12-03 · `5b00f69` · Add reference download and text-extraction helpers

Opening comment:

```python
"""Download the reference papers listed in docs/refs/sources.tsv into docs/refs/.

The PDFs are for private reading and are ignored by git. This script exists so the local
collection can be rebuilt on another machine.

Usage (from the repository root):
    python -I tools/fetch_refs.py [--only NAME_SUBSTRING]

Rules it follows:
  * a file that already exists is never downloaded again;
  * only the URL in the manifest is used, with ordinary redirects;
  * a response that is not a PDF is discarded and reported, never saved.
"""
```

> [!abstract]- Full source (92 lines)
> ```python
> """Download the reference papers listed in docs/refs/sources.tsv into docs/refs/.
>
> The PDFs are for private reading and are ignored by git. This script exists so the local
> collection can be rebuilt on another machine.
>
> Usage (from the repository root):
>     python -I tools/fetch_refs.py [--only NAME_SUBSTRING]
>
> Rules it follows:
>   * a file that already exists is never downloaded again;
>   * only the URL in the manifest is used, with ordinary redirects;
>   * a response that is not a PDF is discarded and reported, never saved.
> """
>
> from __future__ import annotations
>
> import argparse
> import pathlib
> import sys
> import time
> import urllib.error
> import urllib.parse
> import urllib.request
>
> ROOT = pathlib.Path(__file__).resolve().parent.parent
> REFS = ROOT / "docs" / "refs"
> MANIFEST = REFS / "sources.tsv"
> USER_AGENT = "Mozilla/5.0 (compatible; ref-fetch/1.0)"
> PER_HOST_DELAY_S = 4.0
> TIMEOUT_S = 90
>
>
> def read_manifest() -> list[tuple[str, str]]:
>     rows = []
>     for line in MANIFEST.read_text(encoding="utf-8").splitlines():
>         line = line.strip()
>         if not line or line.startswith("#"):
>             continue
>         name, url = line.split("\t")[:2]
>         rows.append((name.strip(), url.strip()))
>     return rows
>
>
> def fetch(url: str) -> tuple[bytes, str, str]:
>     req = urllib.request.Request(url, headers={"User-Agent": USER_AGENT, "Accept": "application/pdf,*/*"})
>     with urllib.request.urlopen(req, timeout=TIMEOUT_S) as resp:
>         return resp.read(), resp.headers.get("Content-Type", ""), resp.geturl()
>
>
> def main() -> int:
>     ap = argparse.ArgumentParser()
>     ap.add_argument("--only", default="", help="only fetch entries whose file name contains this text")
>     args = ap.parse_args()
>
>     last_hit: dict[str, float] = {}
>     results = []
>     for name, url in read_manifest():
>         if args.only and args.only.lower() not in name.lower():
>             continue
>         dest = REFS / name
>         if dest.exists():
>             results.append((name, "present", f"{dest.stat().st_size} bytes"))
>             continue
>         host = urllib.parse.urlsplit(url).netloc
>         wait = PER_HOST_DELAY_S - (time.monotonic() - last_hit.get(host, -1e9))
>         if wait > 0:
>             time.sleep(wait)
>         try:
>             data, ctype, final_url = fetch(url)
>         except urllib.error.HTTPError as e:
>             results.append((name, "FAILED", f"HTTP {e.code} {e.reason}"))
>             continue
>         except Exception as e:  # noqa: BLE001 - report every failure, keep going
>             results.append((name, "FAILED", f"{type(e).__name__}: {e}"))
>             continue
>         finally:
>             last_hit[host] = time.monotonic()
>         if data[:5] != b"%PDF-":
>             head = data[:60].decode("latin-1", "replace").replace("\n", " ")
>             results.append((name, "FAILED", f"not a PDF (type {ctype!r}, final URL {final_url}, starts {head!r})"))
>             continue
>         dest.write_bytes(data)
>         results.append((name, "downloaded", f"{len(data)} bytes"))
>
>     width = max((len(r[0]) for r in results), default=10)
>     for name, status, note in results:
>         print(f"{name:<{width}}  {status:<10}  {note}")
>     return 0
>
>
> if __name__ == "__main__":
>     sys.exit(main())
> ```
<!-- context:end -->

## Connections
- [[Download the reference papers listed in docsrefssources.tsv into docsrefs.…]] - `rationale_for` [EXTRACTED]
- [[argparse]] - `imports` [EXTRACTED]
- [[fetch()]] - `contains` [EXTRACTED]
- [[main()_4]] - `contains` [EXTRACTED]
- [[pathlib]] - `imports` [EXTRACTED]
- [[read_manifest()]] - `contains` [EXTRACTED]
- [[referencesREADME]] - `references` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[time]] - `imports` [EXTRACTED]
- [[urllib_error]] - `imports` [EXTRACTED]
- [[urllib_parse]] - `imports` [EXTRACTED]
- [[urllib_request]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures