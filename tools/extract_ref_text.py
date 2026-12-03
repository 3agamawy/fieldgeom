"""Extract plain text from the local reference PDFs into .cache/refs-text/ (ignored by git).

A reading aid only. The extracted text must never be copied into code or docs.

Usage (from the repository root, with the project .venv):
    .venv/Scripts/python -I tools/extract_ref_text.py [--only NAME_SUBSTRING]
"""

from __future__ import annotations

import argparse
import pathlib
import sys

from pypdf import PdfReader

ROOT = pathlib.Path(__file__).resolve().parent.parent
REFS = ROOT / "docs" / "refs"
OUT = ROOT / ".cache" / "refs-text"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default="")
    args = ap.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    for pdf in sorted(REFS.glob("*.pdf")):
        if args.only and args.only.lower() not in pdf.name.lower():
            continue
        dest = OUT / (pdf.stem + ".txt")
        if dest.exists() and dest.stat().st_mtime >= pdf.stat().st_mtime:
            continue
        try:
            reader = PdfReader(str(pdf))
            parts = []
            for i, page in enumerate(reader.pages, start=1):
                try:
                    text = page.extract_text() or ""
                except Exception as e:  # noqa: BLE001
                    text = f"[page {i}: extraction failed: {e}]"
                parts.append(f"\n===== page {i} =====\n{text}")
            body = "".join(parts)
            dest.write_text(body, encoding="utf-8", errors="replace")
            title = (reader.metadata.title if reader.metadata else None) or ""
            print(f"{pdf.name}: {len(reader.pages)} pages, {len(body)} chars, title={title!r}")
        except Exception as e:  # noqa: BLE001
            print(f"{pdf.name}: FAILED {type(e).__name__}: {e}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
