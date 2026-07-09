##
## EPITECH PROJECT, 2025
## zappy
## File description:
##

import asyncio

class AsyncZappyClient:
    def __init__(self, host, port, team_name):
        self.host = host
        self.port = port
        self.team_name = team_name
        self.reader = None
        self.writer = None
        self.messages_queue = asyncio.Queue()
        self.broadcast_queue = asyncio.Queue()

    async def connect(self):
        self.reader, self.writer = await asyncio.open_connection(self.host, self.port)

    def get_broadcast(self):
        broadcast = []
        while not self.broadcast_queue.empty():
            broadcast.append(self.broadcast_queue.get_nowait())
        return broadcast

    def clear_gather_broadcast(self):
        valid_broadcast = []
        while not self.broadcast_queue.empty():
            message = self.broadcast_queue.get_nowait()
            if "GATHER" not in message:
                valid_broadcast.append(message)
        self.broadcast_queue = asyncio.Queue()
        for message in valid_broadcast:
            self.broadcast_queue.put_nowait(message)

    async def send(self, command):
        if not command.endswith('\n'):
            command += '\n'
        print(f"Sent: {command.strip()}")
        self.writer.write(command.encode())
        await self.writer.drain()


    async def receive(self):
        return await self.messages_queue.get()

    async def listen_for_messages(self):
        while True:
            try:
                line = await self.reader.readline()
                if not line:
                    continue
                decoded = line.decode().strip()
                print(f"Received: {decoded}")
                if decoded.startswith("message"):
                    await self.broadcast_queue.put(decoded)
                elif decoded == "dead":
                    print("I died... :(")
                    await self.broadcast_queue.put("dead")
                    return
                else:
                    await self.messages_queue.put(decoded)
            except Exception as e:
                print(f"[ERROR] Receiving failed: {e}")
                break

    async def close(self):
        self.writer.close()
        await self.writer.wait_closed()
