##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## TCP client — connection, handshake, select loop, command queue
##

import sys
import socket
import select

from protocol import LineBuffer, parse_line, MessageType
from player import Player

MAX_PENDING_COMMANDS = 10
RECV_SIZE = 4096


class Client:
    def __init__(self, port, team, host="localhost"):
        self.port = port
        self.team = team
        self.host = host
        self.sock = None
        self.player = None
        self._buf = LineBuffer()
        self._pending = 0
        self._alive = True
        self._incanting = False
        self._line_queue = []

    # ------------------------------------------------------------------ #
    #  Connection & handshake                                              #
    # ------------------------------------------------------------------ #

    def connect(self):
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.sock.connect((self.host, self.port))

    def _recv_line_blocking(self):
        """Read bytes until a full line is available (used only during handshake).
        Handles the case where recv returns multiple lines at once."""
        if self._line_queue:
            return self._line_queue.pop(0)
        while True:
            data = self.sock.recv(RECV_SIZE).decode()
            lines = self._buf.feed(data)
            if lines:
                self._line_queue.extend(lines[1:])
                return lines[0]

    def handshake(self):
        welcome = self._recv_line_blocking()
        if welcome != "WELCOME":
            print(f"Expected WELCOME, got: {welcome}", file=sys.stderr)
            sys.exit(1)

        self._send_raw(self.team + "\n")

        slot_line = self._recv_line_blocking()
        world_line = self._recv_line_blocking()

        slot = int(slot_line.strip())
        width, height = map(int, world_line.strip().split())

        self.player = Player(self.team, width, height, slot)
        self.sock.setblocking(False)
        print(f"Connected — team={self.team} slot={slot} world={width}x{height}")

    # ------------------------------------------------------------------ #
    #  Send                                                                #
    # ------------------------------------------------------------------ #

    def _send_raw(self, data):
        self.sock.sendall(data.encode())

    def send_command(self, command):
        if self._pending >= MAX_PENDING_COMMANDS:
            return False
        self._send_raw(command + "\n")
        self._pending += 1
        return True

    # ------------------------------------------------------------------ #
    #  Receive & dispatch                                                  #
    # ------------------------------------------------------------------ #

    def _handle_message(self, msg):
        if msg.type == MessageType.DEAD:
            print("dead", file=sys.stderr)
            self._alive = False
            return

        if msg.type == MessageType.EJECT:
            return

        if msg.type == MessageType.BROADCAST:
            self.brain.on_broadcast(msg.data["direction"], msg.data["text"])
            return

        if msg.type == MessageType.ELEVATION_UNDERWAY:
            self._incanting = True
            return

        if msg.type == MessageType.BROADCAST:
            return

        # Every other message is a response to a queued command
        self._pending = max(0, self._pending - 1)

        if msg.type == MessageType.KO and self._incanting:
            self._incanting = False
            self.brain.on_incantation_failed()
            self.send_command("Inventory")
            return

        if msg.type == MessageType.CURRENT_LEVEL:
            self._incanting = False
            self.player.level = msg.data["level"]
            self.brain.on_incantation_success()
            print(f"Level up! Now level {self.player.level}")
        elif msg.type == MessageType.LOOK:
            self.player.update_look(msg.data["tiles"])

        elif msg.type == MessageType.INVENTORY:
            self.player.update_inventory(msg.data["tiles"])

        elif msg.type == MessageType.CURRENT_LEVEL:
            self.player.level = msg.data["level"]
            print(f"Level up! Now level {self.player.level}")

    # ------------------------------------------------------------------ #
    #  Main loop                                                           #
    # ------------------------------------------------------------------ #

    def _flush_handshake_buffer(self):
        """Process any lines that arrived during the handshake but were
        buffered and not yet dispatched."""
        while self._line_queue:
            line = self._line_queue.pop(0)
            self._handle_message(parse_line(line))

    def run(self):
        self.connect()
        self.handshake()

        while self._alive:
            self._flush_handshake_buffer()

            readable, _, _ = select.select([self.sock], [], [], 0.05)

            if readable:
                try:
                    data = self.sock.recv(RECV_SIZE).decode()
                except ConnectionResetError:
                    break
                if not data:
                    break
                for line in self._buf.feed(data):
                    msg = parse_line(line)
                    self._handle_message(msg)

            self._think()

        self.sock.close()

    def _think(self):
        """Placeholder — brain will be wired here in later steps."""
        if self._pending == 0:
            self.send_command("Inventory")
