#!/bin/bash
set -e

rsync -a --delete "$SRC_DIR/" "$WORK_DIR/" --exclude=build --exclude=.git
