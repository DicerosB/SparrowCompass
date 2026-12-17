#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"

index_file="package_Petzelectronics_index.json"
if [[ ! -f "$index_file" ]]; then
  printf 'Error: %s not found in %s\n' "$index_file" "$script_dir" >&2
  exit 1
fi

port="${1:-8000}"
if command -v python3 >/dev/null 2>&1; then
  python_command="python3"
elif command -v python >/dev/null 2>&1; then
  python_command="python"
else
  printf 'Error: Python is required to serve the board index.\n' >&2
  exit 127
fi

printf 'Serving %s at http://127.0.0.1:%s/%s\n' "$script_dir" "$port" "$index_file"
printf 'Press Ctrl-C to stop the server.\n'
exec "$python_command" -m http.server --bind 127.0.0.1 "$port"