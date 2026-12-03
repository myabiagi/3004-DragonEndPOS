#!/usr/bin/env bash
# rebuild the pre-populated database files from schema.sql and seed.sql.
#
#   default/dragonend_default.db  clean copy built into the program; the app
#                                 copies it when dragonend.db is missing
#   dragonend.db                  the live database the app reads and writes
#
# run this after changing schema.sql or seed.sql. it replaces dragonend.db,
# so any orders or edits saved in it are lost. needs the sqlite3 command.
set -euo pipefail

cd "$(dirname "$0")"

if ! command -v sqlite3 >/dev/null 2>&1; then
  echo "sqlite3 is not installed" >&2
  exit 1
fi

mkdir -p default
temp="$(mktemp "${TMPDIR:-/tmp}/dragonend.XXXXXX")"
trap 'rm -f "$temp"' EXIT

# build into a temporary file so a failed script never leaves a half-made database
sqlite3 -bail "$temp" <<SQL
PRAGMA foreign_keys = ON;
.read schema.sql
.read seed.sql
PRAGMA foreign_key_check;
PRAGMA integrity_check;
SQL

cp "$temp" default/dragonend_default.db
cp "$temp" dragonend.db
chmod 644 default/dragonend_default.db dragonend.db

echo "built default/dragonend_default.db and dragonend.db (schema version $(sqlite3 dragonend.db 'PRAGMA user_version'))"
