#!/usr/bin/env bash
# Misst die Zeilenabdeckung über libs/core/ und schlägt unter dem Mindestwert fehl.
# Aufruf: tools/coverage.sh <Build-Ordner> [Mindestwert in Prozent, Standard 80]
# Voraussetzung: Der Build-Ordner wurde mit -DBIB_ENABLE_COVERAGE=ON gebaut.
set -euo pipefail

build_dir="${1:?Aufruf: tools/coverage.sh <Build-Ordner> [Mindestwert]}"
min_percent="${2:-80}"
cd "$(dirname "$0")/.."
build_dir="$(cd "$build_dir" && pwd)"

# Unter macOS liegen die LLVM-Werkzeuge in Xcode und werden über xcrun gefunden.
llvm() {
  if [[ "$(uname -s)" == Darwin ]]; then xcrun "$@"; else "$@"; fi
}

profile_dir="$build_dir/coverage"
rm -rf "$profile_dir"
mkdir -p "$profile_dir"

# Jeder Testprozess schreibt eine eigene Profildatei (%p = Prozess-ID).
LLVM_PROFILE_FILE="$profile_dir/%p.profraw" \
  ctest --test-dir "$build_dir" -L '^(unit|integration|e2e)$' --no-tests=error --output-on-failure

llvm llvm-profdata merge -sparse "$profile_dir"/*.profraw -o "$profile_dir/all.profdata"

# Die Bibliothek selbst ist das Messobjekt: So zählen auch Dateien, die kein Test einbindet.
report="$(llvm llvm-cov report "$build_dir/libs/core/libbib_core.a" \
  -instr-profile="$profile_dir/all.profdata")"
echo "$report"

# Spalten der TOTAL-Zeile: je Anzahl, verfehlt, Prozent für Regions, Functions, Lines.
line_cover_column=10
percent="$(awk -v column="$line_cover_column" '$1 == "TOTAL" { sub("%", "", $column); print $column }' <<< "$report")"
if [[ ! "$percent" =~ ^[0-9]+(\.[0-9]+)?$ ]]; then
  echo "Fehler: keine Abdeckung für libs/core/ gemessen." >&2
  exit 1
fi

echo "Zeilenabdeckung libs/core/: ${percent} % (mindestens ${min_percent} %)"
awk -v p="$percent" -v m="$min_percent" 'BEGIN { exit !(p >= m) }' || {
  echo "Fehler: Abdeckung zu niedrig." >&2
  exit 1
}
