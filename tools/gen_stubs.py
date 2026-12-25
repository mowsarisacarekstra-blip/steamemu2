import re, pathlib, sys

root = pathlib.Path(__file__).resolve().parent.parent
src = root / "third_party/steamworks/steam/steam_api_flat.h"
if not src.exists():
    sys.exit("SDK header yok: " + str(src))

text = src.read_text(errors="ignore")
all_names = []
for m in re.finditer(r"S_API\s+.+?\b(SteamAPI_\w+)\s*\(", text):
    if m.group(1) not in all_names:
        all_names.append(m.group(1))

impl = set()
for f in (root / "src").glob("*.cpp"):
    impl.update(re.findall(r"(SteamAPI_\w+)\s*\(", f.read_text(errors="ignore")))

stubs = [n for n in all_names if n not in impl]
print("toplam", len(all_names), "stub", len(stubs))

lines = ['extern "C" {']
for n in stubs:
    lines.append("void* %s() { return nullptr; }" % n)
lines.append("}")
(root / "src/generated_stubs.cpp").write_text("\n".join(lines) + "\n")

defblock = ["LIBRARY steam_api", "EXPORTS"] + ["  " + n for n in all_names]
(root / "exports.def").write_text("\n".join(defblock) + "\n")
