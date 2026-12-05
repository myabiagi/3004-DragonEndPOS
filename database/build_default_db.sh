#!/usr/bin/env bash
# rebuild the pre-populated source database from schema.sql and seed.sql.
# the runtime database in the build directory is not touched.
set -euo pipefail

cd "$(dirname "$0")"

if ! command -v sqlite3 >/dev/null 2>&1; then
  echo "sqlite3 is not installed" >&2
  exit 1
fi

temp="$(mktemp "${TMPDIR:-/tmp}/dragonend.XXXXXX")"
trap 'rm -f "$temp"' EXIT

sqlite3 -bail "$temp" <<SQL
PRAGMA foreign_keys = ON;
.read schema.sql
.read seed.sql
SQL

if [ "$(sqlite3 "$temp" 'PRAGMA integrity_check')" != "ok" ] ||
   [ -n "$(sqlite3 "$temp" 'PRAGMA foreign_key_check')" ]; then
  echo "database integrity checks failed" >&2
  exit 1
fi

cp "$temp" ../dragonEndPOS.sqlite3
chmod 644 ../dragonEndPOS.sqlite3

echo "built dragonEndPOS.sqlite3 (schema version $(sqlite3 ../dragonEndPOS.sqlite3 'PRAGMA user_version'))"
