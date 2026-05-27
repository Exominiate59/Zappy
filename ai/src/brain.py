##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Brain — finite state machine driving the player
##

import random
from enum import Enum, auto

FOOD_CRITICAL = 5
FOOD_SAFE = 20
LOOK_INTERVAL = 8


class State(Enum):
    SURVIVE = auto()
    EXPLORE = auto()
    COLLECT = auto()


def _look_tile_count(level):
    """Total number of tiles visible at a given level."""
    total = 1
    for i in range(1, level + 1):
        total += 2 * i + 1
    return total


def _navigate_to_tile(tile_index, level):
    """Return the sequence of moves to reach a tile from Look result.

    Tiles are numbered left-to-right, row-by-row:
      - tile 0: current tile
      - row 1: tiles 1 .. 3  (3 tiles wide at level 1)
      - row 2: tiles 4 .. 8  (5 tiles wide at level 2)
      - row N: (2N+1) tiles wide

    Returns a list of commands (Forward / Left / Right).
    """
    if tile_index == 0:
        return []

    # Find which row and column the tile belongs to
    idx = tile_index
    row = 0
    while idx > 0:
        row += 1
        row_width = 2 * row + 1
        if idx <= row_width:
            col = idx - 1  # 0-indexed column within the row
            break
        idx -= row_width

    center = row  # center column index within the row
    offset = col - center  # negative = left, positive = right, 0 = straight

    moves = []
    if offset < 0:
        moves.append("Left")
        for _ in range(abs(offset)):
            moves.append("Forward")
    elif offset > 0:
        moves.append("Right")
        for _ in range(offset):
            moves.append("Forward")
    else:
        for _ in range(row):
            moves.append("Forward")
    return moves


def _find_resource_in_tiles(tiles, resource):
    """Return the index of the first tile containing the resource, or -1."""
    for i, tile in enumerate(tiles):
        items = tile.split()
        if resource in items:
            return i
    return -1


class Brain:
    def __init__(self, player):
        self.player = player
        self.state = State.EXPLORE
        self._action_queue = []
        self._steps_since_look = 0
        self._look_ready = False

    # ------------------------------------------------------------------ #
    #  Called by client when a server message arrives                      #
    # ------------------------------------------------------------------ #

    def on_look(self):
        self._look_ready = True

    # ------------------------------------------------------------------ #
    #  Main tick — called every loop iteration                             #
    # ------------------------------------------------------------------ #

    def tick(self, send_fn, pending):
        self._update_state()

        if self._action_queue:
            if pending < 3:
                cmd = self._action_queue.pop(0)
                send_fn(cmd)
            return

        if self.state == State.SURVIVE:
            self._survive(send_fn, pending)
        elif self.state == State.EXPLORE:
            self._explore(send_fn, pending)
        elif self.state == State.COLLECT:
            self._collect(send_fn, pending)

    # ------------------------------------------------------------------ #
    #  State transitions                                                   #
    # ------------------------------------------------------------------ #

    def _update_state(self):
        food = self.player.inventory.get("food", 0)
        if food <= FOOD_CRITICAL:
            self.state = State.SURVIVE
        elif self.state == State.SURVIVE and food >= FOOD_SAFE:
            self.state = State.EXPLORE

    # ------------------------------------------------------------------ #
    #  SURVIVE — find food, eat it                                         #
    # ------------------------------------------------------------------ #

    def _survive(self, send_fn, pending):
        if self._look_ready:
            self._look_ready = False
            food_idx = _find_resource_in_tiles(self.player.last_look, "food")
            if food_idx == 0:
                self._action_queue.append("Take food")
                return
            if food_idx > 0:
                moves = _navigate_to_tile(food_idx, self.player.level)
                self._action_queue.extend(moves)
                self._action_queue.append("Take food")
                return

        self._request_look_or_wander(send_fn, pending)

    # ------------------------------------------------------------------ #
    #  EXPLORE — wander, scan regularly                                    #
    # ------------------------------------------------------------------ #

    def _explore(self, send_fn, pending):
        if pending > 0:
            return

        self._steps_since_look += 1
        if self._steps_since_look >= LOOK_INTERVAL:
            self._steps_since_look = 0
            send_fn("Look")
            send_fn("Inventory")
            return

        move = random.choice(["Forward", "Forward", "Forward", "Left", "Right"])
        send_fn(move)

    # ------------------------------------------------------------------ #
    #  COLLECT — gather resources for next elevation                       #
    # ------------------------------------------------------------------ #

    def _collect(self, send_fn, pending):
        if self._look_ready:
            self._look_ready = False
            missing = self.player.missing_for_elevation()
            if not missing:
                self.state = State.EXPLORE
                return
            for resource in missing:
                idx = _find_resource_in_tiles(self.player.last_look, resource)
                if idx == 0:
                    self._action_queue.append(f"Take {resource}")
                    return
                if idx > 0:
                    moves = _navigate_to_tile(idx, self.player.level)
                    self._action_queue.extend(moves)
                    self._action_queue.append(f"Take {resource}")
                    return

        self._request_look_or_wander(send_fn, pending)

    # ------------------------------------------------------------------ #
    #  Helpers                                                             #
    # ------------------------------------------------------------------ #

    def _request_look_or_wander(self, send_fn, pending):
        if pending == 0:
            self._steps_since_look = 0
            send_fn("Look")
            return
        move = random.choice(["Forward", "Forward", "Left", "Right"])
        send_fn(move)
