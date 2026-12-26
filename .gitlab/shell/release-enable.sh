#!/usr/bin/env bash
set -euo pipefail

git config user.name "Mira Pharos [Bot]"
git config user.email "mira@phiarc.org"

git fetch origin --prune
git switch --detach origin/main

git tag ${VERSION}
git push origin ${VERSION}
