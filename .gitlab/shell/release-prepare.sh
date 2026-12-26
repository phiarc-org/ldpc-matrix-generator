#!/usr/bin/env bash
set -euo pipefail

git config user.name "Mira Pharos [Bot]"
git config user.email "mira@phiarc.org"

git fetch origin --prune
git switch --detach origin/main

git switch -c "release/${RELEASE_FLAG}"

git merge --no-ff --no-commit "origin/dev"

printf '%s\n' "${RELEASE_FLAG}" > LATEST
git add LATEST

git commit -m "chore(release): merge dev for ${RELEASE_FLAG}"

git push origin "release/${RELEASE_FLAG}"

curl --fail --silent --show-error \
    --request POST \
    --header "PRIVATE-TOKEN: ${MR_TOKEN}" \
    --data-urlencode "source_branch=release/${RELEASE_FLAG}" \
    --data-urlencode "target_branch=main" \
    --data-urlencode "title=merge dev to main" \
    --data-urlencode "remove_source_branch=false" \
    "${CI_API_V4_URL}/projects/${CI_PROJECT_ID}/merge_requests"
