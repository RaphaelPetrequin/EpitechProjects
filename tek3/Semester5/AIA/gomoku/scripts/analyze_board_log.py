#!/usr/bin/env python3
"""
Summarize timing data from a Gobang board log.

The script reads the player paths found in config.ini to label each player,
parses move timings from the board log, and prints the longest move along with
per-player averages.
"""

from __future__ import annotations

import argparse
import configparser
import os
import re
import sys
from pathlib import Path
from typing import Dict, List, Optional, Tuple


def default_paths() -> Tuple[Path, Path]:
    """Return default config and log paths relative to this script."""

    script_root = Path(__file__).resolve().parent.parent
    config_path = script_root / "liskvork" / "config.ini"
    log_path = script_root / "liskvork" / "logs" / "board.log"
    return config_path, log_path


def parse_args() -> argparse.Namespace:
    default_config, default_log = default_paths()
    parser = argparse.ArgumentParser(
        description="Analyse board.log to report timing statistics per player."
    )
    parser.add_argument(
        "-c",
        "--config",
        type=Path,
        default=default_config,
        help=f"Path to config.ini (default: {default_config})",
    )
    parser.add_argument(
        "-l",
        "--log",
        type=Path,
        default=default_log,
        help=f"Path to board log (default: {default_log})",
    )
    return parser.parse_args()


def load_player_labels(config_path: Path) -> Dict[str, str]:
    """Extract human-friendly labels for each player from config.ini."""

    parser = configparser.ConfigParser()
    read_files = parser.read(config_path, encoding="utf-8")

    if not read_files:
        raise FileNotFoundError(f"Impossible de lire le fichier de configuration: {config_path}")

    def label_for(section: str) -> str:
        if section not in parser:
            return section
        raw_path = parser[section].get("path", "").strip()
        if not raw_path:
            return section
        normalized = raw_path.rstrip(os.sep)
        base = os.path.basename(normalized)
        return base or normalized or section

    return {
        "Player1": label_for("player1"),
        "Player2": label_for("player2"),
    }


def parse_board_log(log_path: Path) -> Tuple[Dict[str, List[float]], Optional[Dict[str, object]]]:
    """Parse timings from the board log."""

    move_pattern = re.compile(r"^Move\s+(\d+):", re.IGNORECASE)
    player_pattern = re.compile(r"^(Player[12])\s*:\s*(\d+)\s*,\s*(\d+)", re.IGNORECASE)
    time_pattern = re.compile(r"^Time\s*:\s*([0-9]+(?:\.[0-9]+)?)\s*ms", re.IGNORECASE)

    stats: Dict[str, List[float]] = {"Player1": [], "Player2": []}
    longest: Optional[Dict[str, object]] = None

    current_move: Optional[int] = None
    current_player: Optional[str] = None
    current_coords: Optional[Tuple[int, int]] = None

    with log_path.open("r", encoding="utf-8", errors="ignore") as handle:
        for raw_line in handle:
            line = raw_line.strip()

            if not line:
                continue

            move_match = move_pattern.match(line)
            if move_match:
                current_move = int(move_match.group(1))
                current_player = None
                current_coords = None
                continue

            player_match = player_pattern.match(line)
            if player_match:
                current_player = player_match.group(1).title()
                x = int(player_match.group(2))
                y = int(player_match.group(3))
                current_coords = (x, y)
                continue

            time_match = time_pattern.match(line)
            if time_match and current_player:
                elapsed = float(time_match.group(1))
                stats.setdefault(current_player, []).append(elapsed)

                if longest is None or elapsed > longest["time"]:
                    longest = {
                        "player": current_player,
                        "time": elapsed,
                        "move": current_move,
                        "coords": current_coords,
                    }

    return stats, longest


def format_player_stats(player_key: str, label: str, times: List[float]) -> str:
    if not times:
        return f"- {label} ({player_key}) : aucun coup enregistré."

    average = sum(times) / len(times)
    longest = max(times)
    return (
        f"- {label} ({player_key}) : {len(times)} coups, "
        f"moyenne {average:.3f} ms, maximum {longest:.3f} ms."
    )


def main() -> None:
    args = parse_args()
    config_path: Path = args.config
    log_path: Path = args.log

    if not log_path.is_file():
        raise SystemExit(f"Fichier board introuvable: {log_path}")

    player_labels = load_player_labels(config_path)
    stats, longest = parse_board_log(log_path)

    print(f"Analyse du fichier {log_path}")
    print(f"Configuration: {config_path}\n")

    for player in ("Player1", "Player2"):
        label = player_labels.get(player, player)
        print(format_player_stats(player, label, stats.get(player, [])))

    print()
    if longest:
        label = player_labels.get(longest["player"], longest["player"])
        move_desc = f"coup {longest.get('move')}" if longest.get("move") is not None else "coup inconnu"
        coords = longest.get("coords")
        coord_text = f" @ ({coords[0]},{coords[1]})" if isinstance(coords, tuple) else ""
        print(
            f"Coup le plus long : {longest['time']:.3f} ms par {label} "
            f"({move_desc}{coord_text})."
        )
    else:
        print("Aucun coup trouvé dans le journal.")


if __name__ == "__main__":
    try:
        main()
    except FileNotFoundError as exc:
        raise SystemExit(str(exc))
