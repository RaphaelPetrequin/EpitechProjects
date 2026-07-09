##
## EPITECH PROJECT, 2025
## zappy
## File description:
## Wraps raw client socket operations into Zappy-specific commands.
##

from network.client import AsyncZappyClient
import time

class AsyncZappyProtocol:
    def __init__(self, client: AsyncZappyClient):
        self.client = client

    async def handshake(self, team_name: str):
        # Wait for welcome
        welcome = await self.client.reader.readline()
        welcome = welcome.decode().strip()
        print(f"<<< {welcome}")
        if "WELCOME" not in welcome:
            raise ConnectionError("Invalid welcome message.")

        # Send team name
        self.client.writer.write(f"{team_name}\n".encode())
        await self.client.writer.drain()

        # Read slot info and map info
        slot_info = (await self.client.reader.readline()).decode().strip()
        map_info = (await self.client.reader.readline()).decode().strip()
        print(f"<<< {slot_info}")
        print(f"<<< {map_info}")
        return slot_info, map_info

    async def send_command(self, command: str):
        await self.client.send(command)
        decoded = await self.client.receive()
        return decoded

    async def get_tick_speed(self):
        await self.client.send("Inventory")
        start = time.perf_counter()
        await self.client.receive()
        end = time.perf_counter()
        elapsed_time = end - start
        return elapsed_time

    async def look(self):
        return await self.send_command("Look")

    async def inventory(self):
        return await self.send_command("Inventory")

    async def move_forward(self):
        return await self.send_command("Forward")

    async def move_backward(self):
        await self.send_command("Left")
        await self.send_command("Left")
        await self.send_command("Forward")

    async def turn_right(self):
        return await self.send_command("Right")

    async def turn_left(self):
        return await self.send_command("Left")

    async def broadcast(self, message: str):
        return await self.send_command(f"Broadcast {message}")

    async def take(self, item: str):
        return await self.send_command(f"Take {item}")

    async def set(self, item: str):
        return await self.send_command(f"Set {item}")

    async def incantation(self) -> tuple:
        """
        Sends an incantation command and waits for the response.
        Returns:
            tuple: (awaiting, cur_level) where awaiting is the incantation started line
                   waiting for the incantation and cur_level is the current level.
        """
        await self.client.send("Incantation")
        awaiting = await self.client.receive()
        print (f"Incantation awaiting: {awaiting}")
        cur_level = None
        if (awaiting == "Elevation underway"):
            cur_level = await self.client.receive()
        return (awaiting, cur_level)

    async def eject(self):
        return await self.send_command("Eject")

    async def connect_nbr(self):
        return await self.send_command("Connect_nbr")

    async def fork(self):
        return await self.send_command("Fork")
