#!/bin/bash
# Takes the films, GIFs and pictures of the forum post out of the three newest commits of main, in a clone: bash rewrite.sh CLONE OLDTIP
# It makes the branch `rewritten`, with the same authors and dates, and a line in the message of the commit that brought the files. It pushes nothing.
set -eu; cd "$1"; old=$2; base=1826288
git branch -f rewritten $old
export FILTER_BRANCH_SQUELCH_WARNING=1
git filter-branch -f --env-filter 'export GIT_COMMITTER_NAME=Claude GIT_COMMITTER_EMAIL=noreply@anthropic.com' --index-filter "git rm -r -q --cached --ignore-unmatch 'docs/devlog/data/telling_the_forum/*.mp4' 'docs/devlog/data/telling_the_forum/*.gif' 'docs/devlog/data/telling_the_forum/*.png' 'docs/devlog/data/telling_the_forum/*.jpg'" --msg-filter 'cat; if [ "$GIT_COMMIT" = "'$(git rev-parse c5f8ac7)'" ]; then printf "\n\nThe films, GIFs and pictures of this commit were taken out of it on 30 December 2026: they are in\nhttps://github.com/pietroppeter/narry-media (decision 0135).\n"; fi' -- $base..rewritten
git log --format='%h %ad %an %s' --date=iso $base..rewritten
