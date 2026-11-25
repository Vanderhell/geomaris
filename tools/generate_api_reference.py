"""Generate the Geomaris API index from installed headers and enabled test sources."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
HEADERS = ROOT / "include" / "geomaris"
TESTS = ROOT / "tests"
SOURCES = ROOT / "src"

def main() -> None:
    entries = []
    seen = set()
    for header in sorted(HEADERS.glob("*.h")):
        text = header.read_text(encoding="utf-8", errors="replace")
        for match in re.finditer(r"\b(geomaris_[A-Za-z0-9_]+)\s*\([^;{}]*\)\s*;", text, re.S):
            symbol = match.group(1)
            if symbol in seen:
                continue
            seen.add(symbol)
            declaration_start = text.rfind("\n", 0, match.start()) + 1
            end = text.find(";", match.start())
            declaration = " ".join(text[declaration_start:end + 1].strip().split())
            previous = text[:declaration_start]
            comment_end = previous.rfind("*/")
            comment_start = previous.rfind("/*", 0, comment_end)
            description = ""
            if comment_start >= 0 and comment_end >= 0:
                comment = previous[comment_start + 2:comment_end]
                comment = re.sub(r"^\s*\* ?", "", comment, flags=re.M).strip()
                if not re.search(r"provisional|generated from candidate|research|imported", comment, re.I):
                    description = " ".join(comment.split())
            entries.append((symbol, header, declaration, description))

    test_files = list(TESTS.rglob("*.c"))
    lines = [
        "# Geomaris API reference",
        "",
        f"This reference lists **{len(entries)} callable declarations** in `include/geomaris/`. Representation headers define public types and are not counted as callable APIs. A direct-test entry means a registered CTest source invokes the public symbol; it is not proof of exhaustive semantic coverage.",
        "",
    ]
    for symbol, header, declaration, description in entries:
        implementations = []
        for source in SOURCES.glob("*.c"):
            body = source.read_text(encoding="utf-8", errors="replace")
            if re.search(r"\b" + re.escape(symbol) + r"\s*\([^;{}]*\)\s*\{", body, re.S):
                implementations.append(source.relative_to(ROOT).as_posix())
        test_hits = []
        for test in test_files:
            body = test.read_text(encoding="utf-8", errors="ignore")
            if re.search(r"\b" + re.escape(symbol) + r"\s*\(", body):
                test_hits.append(test.relative_to(ROOT).as_posix())
        lines.extend([
            f"## `{symbol}`",
            "",
            f"- Header: `{header.relative_to(ROOT).as_posix()}`",
            f"- Declaration: `{declaration}`",
            (f"- Header contract: {description}" if description else "- Header contract: No complete adjacent contract is stated; ranges, rounding, aliasing, and failure details must not be inferred from the symbol name."),
            ("- Implementation: " + ", ".join(f"`{path}`" for path in implementations) if implementations else "- Implementation: Not located in `src/`; ownership requires review."),
            ("- Direct CTest call sites: " + ", ".join(f"`{path}`" for path in test_hits) if test_hits else "- Direct CTest call sites: None located."),
            "- Current revision hardware test: `HW NOT VERIFIED`.",
            "",
        ])
    (ROOT / "docs" / "API_REFERENCE.md").write_text("\n".join(lines), encoding="utf-8")
    print(f"Generated API reference for {len(entries)} callable declarations")

if __name__ == "__main__":
    main()
