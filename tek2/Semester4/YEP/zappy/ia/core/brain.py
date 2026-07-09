from utils.state import State
from utils.parse import parse_inventory, parse_look, handle_broadcast
import asyncio
import time
import subprocess
import sys

#region Variables
LEVEL_REQUIREMENTS = {
    1: {"players": 1, "linemate": 1, "deraumere": 0, "sibur": 0, "mendiane": 0, "phiras": 0, "thystame": 0},
    2: {"players": 2, "linemate": 1, "deraumere": 1, "sibur": 1, "mendiane": 0, "phiras": 0, "thystame": 0},
    3: {"players": 2, "linemate": 2, "deraumere": 0, "sibur": 1, "mendiane": 0, "phiras": 2, "thystame": 0},
    4: {"players": 4, "linemate": 1, "deraumere": 1, "sibur": 2, "mendiane": 0, "phiras": 1, "thystame": 0},
    5: {"players": 4, "linemate": 1, "deraumere": 2, "sibur": 1, "mendiane": 3, "phiras": 0, "thystame": 0},
    6: {"players": 6, "linemate": 1, "deraumere": 2, "sibur": 3, "mendiane": 0, "phiras": 1, "thystame": 0},
    7: {"players": 6, "linemate": 2, "deraumere": 2, "sibur": 2, "mendiane": 2, "phiras": 2, "thystame": 1},
    8: {"players": 0, "linemate": 0, "deraumere": 0, "sibur": 0, "mendiane": 0, "phiras": 0, "thystame": 0}
}

VISION = [
    (0, 0),        # row 0: tile 0 (center)
    (1, 3),        # row 1: tiles 1, 2, 3
    (4, 8),        # row 2: tiles 4, 5, 6, 7, 8
    (9, 15),       # row 3: tiles 9, 10, 11, 12, 13, 14, 15
    (16, 24),      # row 4: tiles 16, 17, 18, 19, 20, 21, 22, 23, 24
    (25, 35),      # row 5: tiles 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35
    (36, 48),      # row 6: tiles 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48
    (49, 63),      # row 7: tiles 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63
    (64, 80)       # row 8: tiles 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80
]
#endregion

#region Ally Class
class ZappyAlly:
    def __init__(self, id, level):
        self.id = id
        self.level = level
        self.stable = True
        self.last_seen = time.time()

class ZappyAllyManager:
    def __init__(self):
        self.allies = {}

    def add_ally(self, id, level):
        if id not in self.allies:
            self.allies[id] = ZappyAlly(id, level)
        else:
            self.allies[id].level = level
            self.allies[id].last_seen = time.time()

    def update_stability(self):
        current_time = time.time()
        for ally in self.allies.values():
            if current_time - ally.last_seen > 30 and ally.stable:
                ally.stable = False
                print(f"Ally {ally.id} at level {ally.level} is unstable due to inactivity.")

    def saw_ally(self, id, level):
        if id not in self.allies:
            self.add_ally(id, level)
        else:
            self.allies[id].level = level
            self.allies[id].last_seen = time.time()

    def get_same_lvl_valid_allies(self, level):
        return [ally for ally in self.allies.values() if ally.level == level and ally.stable]

    def get_same_lvl_valid_allies_nb(self, level):
        return len(self.get_same_lvl_valid_allies(level))

    def get_under_lvl_valid_allies(self, level):
        return [ally for ally in self.allies.values() if ally.level <= level and ally.stable]

    def get_under_lvl_valid_allies_nb(self, level):
        return len(self.get_under_lvl_valid_allies(level))

    # def get_waiting_players_id(self, level):
    #     return [ally.id for ally in self.allies.values() if ally.level == level and ally.waiting and ally.stable]

    # def has_waiting_players(self, level):
    #     return any(ally for ally in self.allies.values() if ally.level == level and ally.waiting and ally.stable)

    # def set_waiting(self, id, level, waiting=True):
    #     if id not in self.allies:
    #         self.allies[id] = ZappyAlly(id, level)
    #     self.allies[id].waiting = waiting
    #     self.allies[id].last_seen = time.time()
    #     self.allies[id].level = level
    #     if waiting:
    #         print(f"Ally {id} at level {level} is waiting for incantation.")
    #     else:
    #         print(f"Ally {id} at level {level} is no longer waiting.")

    def get_nb_players(self):
        return len(self.allies)

    def set_stable(self, id, level, stable=False):
        if id not in self.allies:
            self.allies[id] = ZappyAlly(id, level)
        self.allies[id].stable = False
        self.allies[id].last_seen = time.time()
        print(f"Ally {id} at level {level} is starving and unstable.")

#region Class & Run
class ZappyAI:
    def __init__(self, protocol, slots, executable_path="main.py"):
        self.protocol = protocol
        self.id = time.time()
        self.state = State.GATHERING
        self.level = 1
        self.inventory = {}
        self.slots = slots
        self.look = []
        self.tick_speed = 0
        self.executable_path = executable_path
        self.destination = -1
        self.waiting_count = 0
        self.same_tile_level_players = 1
        self.ally_manager = ZappyAllyManager()
        self.stable = True
        self.last_help_call = time.time()
        self.incantation_leader = None
        self.waiting_start_time = 0
        self.last_alive = time.time()

    async def run(self):
        asyncio.create_task(self.protocol.client.listen_for_messages())
        await self.update_inventory()
        await self.protocol.broadcast(f"I_EXIST|{self.id}|{self.level}")

        # 1. get the Requirement of the next level up
        self.tick_speed = await self.protocol.get_tick_speed()
        requirements = self.next_level_requirements(self.level)

        while True:
            self.ally_manager.update_stability()
            if self.inventory.get("food", 0) > 5:
                if not self.stable:
                    await self.protocol.broadcast(f"I_HEALTHY|{self.id}|{self.level}")
                self.stable = True
                if time.time() - self.last_alive > 10:
                    self.last_alive = time.time()
                    await self.protocol.broadcast(f"ALIVE|{self.id}|{self.level}")
                await self.answer_broadcasts()
            if self.inventory.get("food", 0) < 5:
                if self.stable:
                    await self.protocol.broadcast(f"I_DYING|{self.id}|{self.level}")
                self.stable = False
            if self.inventory.get("food", 0) < 10:
                print("Starving! Gathering food...")
                self.state = State.STARVING

            if self.state == State.STARVING:
                if not await self.collect_food():
                    await self.move_random()
                if self.inventory.get("food", 0) >= 15:
                    print("Food collected, resuming gathering.")
                    self.state = State.GATHERING

            # if self.state != State.STARVING:
            #     if self.destination > 0:
            #         self.state = State.MOVING_TO_INCANTATION

            if self.state == State.GATHERING:
                await self.gather_all_resources(requirements)
                if self.level < 8 and self.has_all_resources(requirements):
                    print(f"Gathered all resources for level {self.level}.")
                    self.same_tile_level_players = 1
                    self.state = State.WAITING

            if self.state == State.WAITING:
                required_players = LEVEL_REQUIREMENTS[self.level]["players"]
                await self.spawn_required_players(required_players)
                if self.waiting_start_time == 0:
                    self.waiting_start_time = time.time()
                if time.time() - self.waiting_start_time > 20:  # 20-second timeout
                    print("Waiting timeout, resuming gathering")
                    self.state = State.GATHERING
                    self.waiting_start_time = 0
                    continue
                await self.answer_broadcasts()
                # Elect leader if none exists (lowest ID becomes leader)
                if self.incantation_leader is None:
                    all_ids = [self.id] + [a.id for a in self.ally_manager.get_same_lvl_valid_allies(self.level)]
                    self.incantation_leader = min(all_ids)
                    print(f"Incantation leader elected: {self.incantation_leader} for level {self.level}")
                if self.id == self.incantation_leader:
                    self.waiting_count += 1
                    if self.waiting_count > 5:
                        await self.protocol.broadcast(f"GATHER_HERE|{self.id}|{self.level}")
                        self.waiting_count = 0
                    if await self.count_players_on_tile() >= required_players:
                        print("All players gathered, starting incantation")
                        self.state = State.INCANTING

            # if self.state == State.MOVING_TO_INCANTATION:
            #     print(f"Moving to tile {self.destination} for incantation.")
            #     await self.move_to_sound(self.destination)

            if self.state == State.INCANTING:
                print(f"Ready to level up to {self.level + 1}!")
                result = await self.perform_level_up()
                if result:
                    print(f"Level up to {self.level} successful!")
                    await self.protocol.broadcast(f"I_EXIST_OK|{self.id}|{self.level}")
                    requirements = self.next_level_requirements(self.level)
                    if self.level < 7:
                        print(f"Level {self.level} reached, preparing for next incantation.")
                    else:
                        print("Max level reached! I will just survive now.")
                else:
                    print("Level up failed, gathering resources again.")
                self.incantation_leader = None
                self.state = State.GATHERING
#endregion

#region Inventory Management
    async def update_inventory(self):
        inventory_line = await self.protocol.inventory()
        look_line = await self.protocol.look()

        self.inventory = parse_inventory(inventory_line)
        self.look = parse_look(look_line)
#endregion

#region Resource Management
    def total_resource_requirements(self):
        total = {"food": 50}
        for lvl in range(1, 8):
            reqs = LEVEL_REQUIREMENTS[lvl]
            for res, amt in reqs.items():
                if res == "players":
                    continue
                total[res] = total.get(res, 0) + amt
        return total

    def next_level_requirements(self, level):
        total = {"food": 25}
        reqs = LEVEL_REQUIREMENTS[level]
        for res, amt in reqs.items():
            if res == "players":
                continue
            total[res] = total.get(res, 0) + amt
        return total

    def has_all_resources(self, requirements):
        for k, v in requirements.items():
            if self.inventory.get(k, 0) < v:
                return False
        return True


    async def gather_all_resources(self, requirements):
        needed = {k: v - self.inventory.get(k, 0) for k, v in requirements.items() if v - self.inventory.get(k, 0) > 0}
        if not needed:
            return
        idx = self.find_best_tile(needed)
        if idx is not None:
            for resource in needed:
                if resource in self.look[idx]:
                    await self.move_to_tile(idx)
                    await self.protocol.take(resource)
                    await self.update_inventory()
        else:
            await self.move_random()
            await self.update_inventory()

    async def gather_resources(self):
        if not await self.collect_food():
            if not await self.collect_needed_resources():
                await self.move_random()

    async def collect_food(self):
        needed = {"food": max(0, 15 - self.inventory.get("food", 0))}
        idx = self.find_best_tile(needed)
        if idx is not None and needed["food"] > 0:
            await self.move_to_tile(idx)
            await self.protocol.take("food")
            await self.update_inventory()
            return True
        return False

    async def collect_needed_resources(self):
        reqs = LEVEL_REQUIREMENTS.get(self.level, {})
        needed = {}
        for resource, amount in reqs.items():
            if resource in ("food", "players"):
                continue
            needed[resource] = max(0, amount - self.inventory.get(resource, 0))
        idx = self.find_best_tile(needed)
        if idx is not None:
            # Find which needed resource is present on this tile
            for resource in needed:
                if needed[resource] > 0 and resource in self.look[idx]:
                    await self.move_to_tile(idx)
                    await self.protocol.take(resource)
                    await self.update_inventory()
                    return True
        return False
#nendregion

#region Movement
    async def move_random(self):
        import random
        if random.choice([True, False]):
            await self.protocol.turn_right()
        else:
            await self.protocol.move_forward()
        await self.update_inventory()

    async def move_to_sound(self, sound_direction):
        if sound_direction == 0 or not (1 <= sound_direction <= 8):
            return

        direction_map = {
            1: ["move_forward"],
            2: ["turn_left", "move_forward"],
            3: ["turn_left", "move_forward"],
            4: ["turn_left", "move_forward"],
            5: ["turn_left"],
            6: ["turn_right", "move_forward"],
            7: ["turn_right", "move_forward"],
            8: ["turn_right", "move_forward"]
        }

        actions = direction_map[sound_direction]
        for action in actions:
            method = getattr(self.protocol, action)
            await method()
        self.protocol.client.clear_gather_broadcast()

    async def move_to_tile(self, case):
        if case < 1:
            return
        # Find dest_y (row) and dest_x (column offset)
        dest_x = 0
        dest_y = 0
        for i, (min_idx, max_idx) in enumerate(VISION):
            if min_idx <= case <= max_idx:
                dest_y = i
                dest_x = case - (max_idx - (max_idx - min_idx) // 2)
                break

        # Turn toward the target column
        if dest_x < 0:
            await self.protocol.turn_left()
        elif dest_x > 0:
            await self.protocol.turn_right()

        # Move forward to align with the column
        for _ in range(abs(dest_x)):
            await self.protocol.move_forward()

        # Re-align to face forward
        if dest_x < 0:
            await self.protocol.turn_right()
        elif dest_x > 0:
            await self.protocol.turn_left()

        # **Now use dest_y to move forward to the correct row**
        for _ in range(dest_y):
            await self.protocol.move_forward()

    def score_tile(self, tile, needed):
        score = 0
        for resource, amount_needed in needed.items():
            if resource == "players" or amount_needed <= 0:
                continue
            amount_on_tile = tile.count(resource)
            score += min(amount_needed, amount_on_tile)
        return score

    def find_best_tile(self, needed):
        best_score = 0
        best_idx = None
        for idx, tile in enumerate(self.look):
            score = self.score_tile(tile, needed)
            if score > best_score:
                best_score = score
                best_idx = idx
        return best_idx
#endregion

#region Level Up
    async def perform_level_up(self):
        target_level = self.level + 1
        print(f"Performing level up to {target_level}...")
        await self.drop_all_resources_except_food()
        await self.start_incantation()
        await self.update_inventory()
        return True

    async def meets_requirements(self, level):
        reqs = LEVEL_REQUIREMENTS.get(level, {})
        for resource, amount in reqs.items():
            if resource == "players":
                continue
            elif self.inventory.get(resource, 0) < amount:
                print(f"Not enough {resource}: needed {amount}, have {self.inventory.get(resource, 0)}")
                return False
        return True


    async def drop_all_resources_except_food(self):
        for resource in list(self.inventory.keys()):
            if resource != "food":
                while self.inventory.get(resource, 0) > 0:
                    await self.protocol.set(resource)
                    self.inventory[resource] -= 1
                    print(f"Dropped 1 {resource}, remaining: {self.inventory.get(resource, 0)}")

    async def start_incantation(self):
        st, res = await self.protocol.incantation()
        if st == "Elevation underway":
            if (res[-1].isdigit()):
                self.level = int(res[-1])
            else:
                print(f"Unexpected response from incantation: {res}")

#endregion

#region Player Counting
    async def count_players_on_tile(self):
        """
        Envoie une demande aux autres joueurs
        Et récupère le nombre de joueurs du même niveau.
        sur la même tile.
        """
        await self.answer_broadcasts()
        return self.same_tile_level_players

    async def count_same_level_players(self) -> int:
        """
        Envoie une demande aux autres joueurs du même niveau
        et récupère le nombre d'alliés sur le niveau.
        """
        await self.answer_broadcasts()
        return self.ally_manager.get_same_lvl_valid_allies_nb(self.level)

    async def count_players_on_map(self):
        """
        Envoie une demande aux autres joueurs pour connaître le nombre de joueurs
        présents sur la carte et le nombre de joueurs existants avec un niveau inférieur ou égal au niveau actuel.
        """
        await self.answer_broadcasts()
        return self.ally_manager.get_under_lvl_valid_allies_nb(self.level)
#endregion

#region Broadcasting
    async def answer_broadcasts(self):
        """
        Répond aux broadcasts des autres joueurs.
        """
        messages = self.protocol.client.get_broadcast()
        for msg in messages:
            if (msg == "dead"):
                print("Received dead in queue, exiting...")
                return
            print(f"Received broadcast: {msg}")
            content = msg.split(",")[-1].strip()
            parts = content.split("|")
            if (len(parts) != 3):
                continue
            try:
                sound_direction = msg.split(",")[0].split(" ")[-1]
                if not sound_direction.isdigit():
                    print(f"Invalid sound_direction in broadcast: {msg}")
                    continue
                direction = int(sound_direction)
                cmd = parts[0]
                p_id = float(parts[1])
                p_level = int(parts[2])
                self.ally_manager.saw_ally(p_id, p_level)
            except ValueError:
                print(f"Invalid broadcast format: {msg}")
                continue
            match cmd:
                case "I_EXIST":
                    print(f"Ally {p_id} at level {p_level} exists.")
                    await self.protocol.broadcast(f"I_EXIST_OK|{self.id}|{self.level}")
                    self.ally_manager.add_ally(p_id, p_level)
                case "I_EXIST_OK":
                    print(f"Ally {p_id} at level {p_level} acknowledged existence.")
                case "I_HEALTHY":
                    print(f"Ally {p_id} at level {p_level} is healthy.")
                    self.ally_manager.set_stable(p_id, p_level, True)
                case "I_DYING":
                    print(f"Ally {p_id} at level {p_level} is dying.")
                    self.ally_manager.set_stable(p_id, p_level, False)
                case "READY":
                    print(f"Ally {p_id} at level {p_level} is ready.")
                    if p_level == self.level:
                        self.same_tile_level_players += 1
                        print(f"Same tile level players: {self.same_tile_level_players}")
                case "GATHER_HERE":
                    if p_level == self.level:
                        print(f"Leader {p_id} requests gathering")
                        if self.id != p_id:
                            if direction != 0 and self.inventory.get("food", 0) > 10:
                                await self.move_to_sound(direction)
                            else:
                                await self.protocol.broadcast(f"READY|{self.id}|{self.level}")
                                self.state = State.IDLE
#endregion

#region Fork
    async def spawn_required_players(self, required_nb):
        if required_nb <= 1:
            print("No additional players needed for this level.")
            return
        if required_nb != 1:
            same_level = await self.count_same_level_players()
        if same_level >= required_nb:
            print(f"Enough players at level {self.level} ({same_level}), moving on!")
            return

        available_players = await self.count_players_on_map() + 1
        if available_players >= required_nb:
            print(f"Enough players on map ({available_players}), moving on!")

        print(f"Available players: {available_players}, Required players: {required_nb}")
        for _ in range(required_nb - available_players):
            await self.protocol.fork()
            subprocess.Popen([
                sys.executable, self.executable_path,
                "-p", str(self.protocol.client.port),
                "-n", self.protocol.client.team_name,
                "-h", self.protocol.client.host
            ])
            await asyncio.sleep(self.tick_speed * 32)
        await self.update_inventory()
#endregion