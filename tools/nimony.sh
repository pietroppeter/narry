#!/bin/sh
# Puts the Nimony of reference/PIN in $NIMONY_HOME (default ~/.local/nimony), and does nothing when it is there already.
# It is a shell script because it runs before there is anything to run.
#
#   sh tools/nimony.sh            the finished download of that commit, or a build when there is none for this machine
#   sh tools/nimony.sh --build    a build from the source, about ten minutes; needs Nim 2
#   sh tools/nimony.sh --which    the commit that is there now
#
# Since 6.0.0 the Nimony project publishes finished compilers: NIMONY_RELEASE in the pin is the tag of one, on
# https://github.com/nim-lang/nimony-website/releases. It says which commit it is, and that must be the pin's. A pin
# without that line is built from the source.
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
home="${NIMONY_HOME:-$HOME/.local/nimony}"
pinned() { sed -n "s/^$1=//p" "$here/reference/PIN"; }
there() {  # a download says its commit in a file, a build in git
  sed -n 's/^nimony-commit: *//p' "$home/NIGHTLY.txt" 2>/dev/null | grep . || { [ -d "$home/.git" ] && git -C "$home" rev-parse HEAD 2>/dev/null; } || true
}
[ "${1:-}" = "--which" ] && { there; exit 0; }
commit=$(pinned NIMONY); release=$(pinned NIMONY_RELEASE)
short=$(echo "$commit" | cut -c1-7)
if [ "$(there)" = "$commit" ] && [ -x "$home/bin/nimony" ]; then exit 0; fi

case "$(uname -s)-$(uname -m)" in
  Linux-x86_64) system=linux_amd64 ;;
  Linux-aarch64) system=linux_arm64 ;;
  Darwin-arm64) system=macos_arm64 ;;
  *) system="" ;;
esac
if [ "${1:-}" != "--build" ] && [ -n "$release" ] && [ -n "$system" ]; then
  new=$(mktemp -d)
  trap 'rm -rf "$new"' EXIT
  address="https://github.com/nim-lang/nimony-website/releases/download/$release/nimony-${release#nightly-}-$system.tar.xz"
  if curl -sSfL --retry 4 --retry-delay 5 --retry-all-errors -o "$new/nimony.tar.xz" "$address" && tar -xf "$new/nimony.tar.xz" -C "$new" &&
     grep -q "^nimony-commit: *$commit" "$new/nimony/NIGHTLY.txt"; then
    rm -rf "$home"; mkdir -p "$(dirname "$home")"; mv "$new/nimony" "$home"
    echo "[nimony] $short, downloaded"; exit 0
  fi
  echo "[nimony] the download $release is not there, or is not $short: building from the source"
fi

echo "[nimony] building $short in $home (about ten minutes)"
rm -rf "$home"; mkdir -p "$home"; git init -q "$home"
git -C "$home" remote add origin https://github.com/nim-lang/nimony
git -C "$home" fetch -q --depth 1 origin "$commit"
git -C "$home" -c advice.detachedHead=false checkout -q FETCH_HEAD
(cd "$home" && nim c --hints:off -r src/hastur/hastur build all >"$home/build.log" 2>&1) ||
  { tail -20 "$home/build.log"; echo "ERROR the build of Nimony failed: see $home/build.log"; exit 1; }
