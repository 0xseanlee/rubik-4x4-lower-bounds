#!/bin/sh
set -eu
cd "$(dirname "$0")"
export LEAN_PATH=.
lean --version
lean -o Blocks.olean Blocks.lean
lean Axis.lean
lean -o Bound.olean Bound.lean
lean -o Action.olean Action.lean
lean Inputs.lean
