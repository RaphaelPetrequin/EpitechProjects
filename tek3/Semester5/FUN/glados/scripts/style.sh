#!/usr/bin/env bash
set -euo pipefail
trap 'print "Style failed!" "$RED"' ERR

RED="\e[31m"
GREEN="\e[32m"
YELLOW="\e[33m"
GREY="\e[90m"
RESET="\e[0m"

VERBOSE=false

export FOURMOLU_CONFIG=".style/.fourmolu.yaml"
export STYLISH_HASKELL_CONFIG=".style/.stylish-haskell.yaml"

# Parse optional --verbose flag
if [[ "${1:-}" == "--verbose" ]]; then
  VERBOSE=true
fi

# print "msg" "color"
print() {
  local msg="$1"
  local color="${2:-$RESET}"
  echo -e "${color}${msg}${RESET}"
}

# print_debug "msg"
print_debug() {
  if $VERBOSE; then
    print "$1" "$GREY"
  fi
}

cd "$(dirname "$0")/.."

print "--------------------------------------" "$YELLOW"
print " Running style" "$YELLOW"
print "--------------------------------------" "$YELLOW"

HS_FILES=$(find . -type f -name "*.hs" -not -path "./.stack-work/*")

print "Gathering Haskell files..." "$YELLOW"
if [ -z "$HS_FILES" ]; then
  print "No Haskell files found!" "$RED"
  exit 0
fi
print "Done." "$GREEN"

print "Exec fourmolu style..." "$YELLOW"
for f in $HS_FILES; do
  print_debug "fourmolu -i $f"
  stack exec -- fourmolu -i "$f"
done
print "Done." "$GREEN"

print "Exec stylish-haskell style..." "$YELLOW"
for f in $HS_FILES; do
  print_debug "stylish-haskell -i $f"
  stack exec -- stylish-haskell -i "$f"
done
print "Done." "$GREEN"

print "--------------------------------------" "$YELLOW"
print " GLaDOS is now styled as fuck." "$YELLOW"
print "--------------------------------------" "$YELLOW"
