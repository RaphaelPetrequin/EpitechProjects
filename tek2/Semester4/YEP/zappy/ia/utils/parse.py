def handle_broadcast(raw_msg: str) -> tuple:
    print(f"Broadcast message: {raw_msg.strip()}")
    parts = raw_msg.split(",", 1)
    if len(parts) != 2:
        return None, None

    direction_str, message = parts
    try:
        direction = int(direction_str.strip().split()[1])
    except (IndexError, ValueError):
        return None, None

    message = message.strip().strip('"')

    if message.startswith("NEED_PLAYERS"):
        try:
            level = int(message.split("|")[-1])
            return "NEED_PLAYERS", (direction, level)
        except ValueError:
            pass
    elif message.startswith("INCANTATION/OK"):
        return "incantation_ok", direction
    elif message.startswith("ALL_FORKED_IAS_COME_DROP"):
        return "all_forked_ias_come_drop", direction

    return None, None

def parse_output_line(line: str) -> tuple:
    """
    Interprets a single line of output received from the server.

    Returns:
        - A tuple: (command_type, parsed_data)
        - Supported commands:
            - "inventory": parsed inventory dict
            - "look": parsed list of visible tiles
            - "levelup": new level number
            - "help_request": cooperative broadcast
        - Returns (None, None) for unrecognized or unimportant lines
    """
    line = line.strip()

    if line in ["ok", "ko"]:
        return line, None

    if line == "Elevation underway":
        return None, None
    if line.startswith("Current level"):
        return "levelup", int(line.split(":")[1].strip())

    if line.startswith("message"):
        return handle_broadcast(line)

    # Ensure it's a list-like structure
    if not line.startswith('[') or not line.endswith(']'):
        print(f"Unknown line format: {line}")
        return None, None

    inner = line[1:-1].strip()
    # Empty list --> so just a value
    if not inner:
        return "connect_nbr", int(line.strip())

    # Try inventory: all elements are "item count"
    if all(part.strip().split()[-1].isdigit() for part in inner.split(",") if part.strip()):
        return "inventory", parse_inventory(line)
    # Try look: items like "player", "food", "linemate"
    return "look", parse_look(line)


def parse_inventory(inv_str: str) -> dict:
    """
    Parses the inventory string from the server into a dictionary.

    Example input: "[ food 3, linemate 1 ]"
    Returns: { "food": 3, "linemate": 1 }
    """
    inv_str = inv_str.strip()[1:-1]
    parts = inv_str.split(",")
    inv = {}
    for part in parts:
        part = part.strip()
        if not part:
            continue
        resource_count = part.split()
        if len(resource_count) == 2:
            resource, count = resource_count
            inv[resource] = int(count)
    # print(f"Inventory: {inv}")
    return inv


def parse_look(look_str: str) -> list:
    """
    Parses the look output into a list of tiles.

    Each tile contains a list of items seen on that tile.
    Example input: "[ player, food linemate, , food ]"
    Returns: [ ["player"], ["food", "linemate"], [], ["food"] ]
    """
    look_str = look_str.strip()[1:-1]
    tiles = [tile.strip() for tile in look_str.split(",")]
    parsed_tiles = []
    for tile in tiles:
        if tile == "":
            parsed_tiles.append([])
        else:
            parsed_tiles.append(tile.split())
    # print(f"Look: {parsed_tiles}")
    return parsed_tiles
