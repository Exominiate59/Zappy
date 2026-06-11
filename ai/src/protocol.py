##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Server response parser
##

from enum import Enum, auto


class MessageType(Enum):
    OK = auto()
    KO = auto()
    DEAD = auto()
    LOOK = auto()
    INVENTORY = auto()
    BROADCAST = auto()
    EJECT = auto()
    ELEVATION_UNDERWAY = auto()
    CURRENT_LEVEL = auto()
    CONNECT_NBR = auto()
    WELCOME = auto()
    UNKNOWN = auto()


class ServerMessage:
    def __init__(self, msg_type, raw, data=None):
        self.type = msg_type
        self.raw = raw
        self.data = data


def parse_line(line):
    line = line.strip()

    if line == "WELCOME":
        return ServerMessage(MessageType.WELCOME, line)

    if line == "ok":
        return ServerMessage(MessageType.OK, line)

    if line == "ko":
        return ServerMessage(MessageType.KO, line)

    if line == "dead":
        return ServerMessage(MessageType.DEAD, line)

    if line == "Elevation underway":
        return ServerMessage(MessageType.ELEVATION_UNDERWAY, line)

    if line.startswith("Current level:"):
        level = int(line.split(":")[1].strip())
        return ServerMessage(MessageType.CURRENT_LEVEL, line, {"level": level})

    if line.startswith("message "):
        # message K, text
        rest = line[len("message "):]
        comma = rest.index(",")
        direction = int(rest[:comma].strip())
        text = rest[comma + 1:].strip()
        return ServerMessage(MessageType.BROADCAST, line,
                             {"direction": direction, "text": text})

    if line.startswith("eject:"):
        direction = int(line.split(":")[1].strip())
        return ServerMessage(MessageType.EJECT, line, {"direction": direction})

    if line.startswith("[") and line.endswith("]"):
        content = line[1:-1]
        tiles = [t.strip() for t in content.split(",")]
        # Inventory entries look like "food 345", Look tile 0 always has "player"
        first = tiles[0] if tiles else ""
        parts = first.split()
        is_inventory = len(parts) == 2 and parts[1].isdigit()
        if is_inventory:
            return ServerMessage(MessageType.INVENTORY, line, {"tiles": tiles})
        return ServerMessage(MessageType.LOOK, line, {"tiles": tiles})

    if line.lstrip("-").isdigit():
        return ServerMessage(MessageType.CONNECT_NBR, line,
                             {"value": int(line)})

    return ServerMessage(MessageType.UNKNOWN, line)


class LineBuffer:
    """Accumulates raw socket data and yields complete lines."""

    def __init__(self):
        self._buf = ""

    def feed(self, data):
        self._buf += data
        lines = []
        while "\n" in self._buf:
            line, self._buf = self._buf.split("\n", 1)
            lines.append(line)
        return lines
