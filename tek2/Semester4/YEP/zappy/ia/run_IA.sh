#!/bin/bash

LOG_DIR="./logs"
PIDS=()

mkdir -p "$LOG_DIR"

print_help() {
  echo "Usage: $0 HOST PORT TEAM1 COUNT1 [TEAM2 COUNT2 ...]"
  echo
  echo "Example:"
  echo "  $0 localhost 5000 caca 10 zizi 10 pipi 5"
  exit 1
}

cleanup() {
  echo "🛑 Stopping all AI processes..."
  for pid in "${PIDS[@]}"; do
    kill "$pid" 2>/dev/null
  done
  wait
  echo "✅ All processes terminated."
  exit 0
}

trap cleanup SIGINT SIGTERM

start_ai() {
  local HOST=$1
  local PORT=$2
  local TEAM=$3
  local INDEX=$4
  local LOGFILE="$LOG_DIR/${TEAM}_${INDEX}.log"

  echo "🚀 Launching $TEAM AI #$INDEX (log: $LOGFILE)"
  python3 main.py -p "$PORT" -n "$TEAM" -h "$HOST" > "$LOGFILE" 2>&1 &
  PIDS+=($!)
}

if [[ $# -lt 4 || $(( ($# - 2) % 2 )) -ne 0 ]]; then
  echo "❌ Invalid arguments."
  print_help
fi

HOST=$1
PORT=$2
shift 2

if ! [[ "$PORT" =~ ^[0-9]+$ ]]; then
  echo "❌ Port must be a number."
  print_help
fi

echo "🔌 All AIs will connect to $HOST:$PORT"

while [[ $# -gt 0 ]]; do
  TEAM=$1
  COUNT=$2
  shift 2

  if ! [[ "$COUNT" =~ ^[0-9]+$ ]]; then
    echo "❌ '$COUNT' is not a valid number for team '$TEAM'."
    print_help
  fi

  echo "🔧 Launching $COUNT AIs for team '$TEAM'..."
  for ((i = 1; i <= COUNT; i++)); do
    start_ai "$HOST" "$PORT" "$TEAM" "$i"
  done
done

echo "🎉 All AIs launched. Press Ctrl+C to stop."
wait
