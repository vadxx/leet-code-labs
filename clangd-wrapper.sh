#!/bin/bash
set -e

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENV_FILE="$ROOT/.env"

# Load defaults from .env if present.
if [ -f "$ENV_FILE" ]; then
  set -a
  # shellcheck disable=SC1090
  . "$ENV_FILE"
  set +a
fi

CONTAINER="${CONTAINER_NAME:-leet-dev}"
WORK_DIR="${WORK_DIR:-/home/user/work}"
SRC_DIR="${SRC_DIR:-$ROOT}"

# Sync host sources into the container so clangd sees the same tree.
if [ -d "$SRC_DIR" ]; then
  docker exec "$CONTAINER" mkdir -p "$WORK_DIR" >/dev/null 2>&1 || true
  docker cp "$SRC_DIR/." "$CONTAINER:$WORK_DIR/" >/dev/null 2>&1 || true
fi

# Forward the LSP stream over docker exec.
# MSYS_NO_PATHCONV prevents Git Bash from converting /home/user/work to C:/Program Files/Git/home/user/work
MSYS_NO_PATHCONV=1 exec docker exec -i -w "$WORK_DIR" "$CONTAINER" clangd --compile-commands-dir="$WORK_DIR/build" "$@"
