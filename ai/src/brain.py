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
    ELEVATE = auto()


def _navigate_to_tile(tile_index, level):
    # Tiles are numbered left-to-right, row-by-row.
    # Row N has (2N+1) tiles; center of row N is at offset 0.
    if tile_index == 0:
        return []

    idx = tile_index
    row = 0
    col = 0
    while idx > 0:
        row += 1
        row_width = 2 * row + 1
        if idx <= row_width:
            col = idx - 1
            break
        idx -= row_width

    offset = col - row  # negative = left, 0 = straight, positive = right

    moves = []
    if offset < 0:
        moves.append("Left")
        moves.extend(["Forward"] * abs(offset))
    elif offset > 0:
        moves.append("Right")
        moves.extend(["Forward"] * offset)
    else:
        moves.extend(["Forward"] * row)
    return moves


def _find_resource(tiles, resource):
    for i, tile in enumerate(tiles):
        if resource in tile.split():
            return i
    return -1


class Brain:
    def __init__(self, player):
        self.player = player
        self.state = State.EXPLORE
        self._action_queue = []
        self._steps_since_look = 0
        self._look_ready = False

    def on_look(self):
        self._look_ready = True

    def tick(self, send_fn, pending):
        self._update_state()

        if self._action_queue:
            if pending < 3:
                send_fn(self._action_queue.pop(0))
            return

        if self.state == State.SURVIVE:
            self._survive(send_fn, pending)
        elif self.state == State.EXPLORE:
            self._explore(send_fn, pending)
        elif self.state == State.COLLECT:
            self._collect(send_fn, pending)
        elif self.state == State.ELEVATE:
            self._elevate(pending)

    def _update_state(self):
        food = self.player.inventory.get("food", 0)
        if food <= FOOD_CRITICAL:
            self.state = State.SURVIVE
        elif self.state == State.SURVIVE and food >= FOOD_SAFE:
            self.state = State.EXPLORE
        elif self.state == State.EXPLORE:
            if not self.player.missing_for_elevation():
                self.state = State.ELEVATE
            elif self._look_ready:
                missing = self.player.missing_for_elevation()
                for resource in missing:
                    if _find_resource(self.player.last_look, resource) >= 0:
                        self.state = State.COLLECT
                        break

    def _survive(self, send_fn, pending):
        if self._look_ready:
            self._look_ready = False
            idx = _find_resource(self.player.last_look, "food")
            if idx == 0:
                self._action_queue.append("Take food")
                return
            if idx > 0:
                self._action_queue.extend(_navigate_to_tile(idx, self.player.level))
                self._action_queue.append("Take food")
                return
        self._scan_or_wander(send_fn, pending)

    def _explore(self, send_fn, pending):
        if pending > 0:
            return
        self._steps_since_look += 1
        if self._steps_since_look >= LOOK_INTERVAL:
            self._steps_since_look = 0
            send_fn("Look")
            send_fn("Inventory")
            return
        send_fn(random.choice(["Forward", "Forward", "Forward", "Left", "Right"]))

    def _collect(self, send_fn, pending):
        if self._look_ready:
            self._look_ready = False
            missing = self.player.missing_for_elevation()
            if not missing:
                self.state = State.ELEVATE
                return
            for resource in missing:
                idx = _find_resource(self.player.last_look, resource)
                if idx == 0:
                    self._action_queue.append(f"Take {resource}")
                    return
                if idx > 0:
                    self._action_queue.extend(_navigate_to_tile(idx, self.player.level))
                    self._action_queue.append(f"Take {resource}")
                    return
            self.state = State.EXPLORE
        self._scan_or_wander(send_fn, pending)

    def _elevate(self, pending):
        if self.player.missing_for_elevation():
            self.state = State.COLLECT
            return
        if pending == 0:
            # Drop resources needed on current tile, then incant
            req = self.player.elevation_requirements()
            for resource, count in req.items():
                if resource == "players":
                    continue
                for _ in range(count):
                    self._action_queue.append(f"Set {resource}")
            self._action_queue.append("Incantation")

    def _scan_or_wander(self, send_fn, pending):
        if pending == 0:
            self._steps_since_look = 0
            send_fn("Look")
            return
        send_fn(random.choice(["Forward", "Forward", "Left", "Right"]))
