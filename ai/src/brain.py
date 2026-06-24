##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Brain — finite state machine driving the player
##

import random
from enum import Enum, auto

from navigation import navigate_to_tile, find_resource

FOOD_CRITICAL = 5
FOOD_SAFE = 20
LOOK_INTERVAL = 8
BROADCAST_INTERVAL = 15
LEAD_TIMEOUT = 300
FOLLOW_TIMEOUT = 120
LEAD_LOOK_INTERVAL = 10
FORK_FOOD_THRESHOLD = 30
FORK_INTERVAL = 50

TOWARD_DIRECTION = {
    0: [],
    1: ["Forward"],
    2: ["Forward"],
    3: ["Left", "Forward"],
    4: ["Left", "Left", "Forward"],
    5: ["Right", "Right", "Forward"],
    6: ["Right", "Right", "Forward"],
    7: ["Right", "Forward"],
    8: ["Forward"],
}


class State(Enum):
    SURVIVE = auto()
    EXPLORE = auto()
    COLLECT = auto()
    ELEVATE = auto()
    LEAD = auto()
    FOLLOW = auto()


def _parse_zappy(text):
    parts = text.split(":")
    if len(parts) < 3 or parts[0] != "ZAPPY":
        return None, None
    level = int(parts[2]) if parts[2].isdigit() else None
    return parts[1], level


class Brain:
    def __init__(self, player):
        self.player = player
        self.state = State.EXPLORE
        self._action_queue = []
        self._steps_since_look = LOOK_INTERVAL - 1
        self._look_ready = False
        self._incanting = False
        self._follow_direction = None
        self._follow_ticks = 0
        self._lead_ticks = 0
        self._broadcast_ticks = 0
        self._lead_look_ticks = 0
        self._fork_ticks = 0

    def on_look(self):
        self._look_ready = True

    def on_incantation_failed(self):
        self._incanting = False
        self.state = State.COLLECT

    def on_incantation_success(self):
        self._incanting = False

    def on_broadcast(self, direction, text):
        msg_type, level = _parse_zappy(text)
        if msg_type is None or level != self.player.level:
            return
        if msg_type == "LEAD" and self.state not in (State.LEAD, State.ELEVATE, State.SURVIVE):
            if self.state != State.FOLLOW or self._follow_direction != 0:
                self._follow_direction = direction
                self._follow_ticks = 0
                self._action_queue.clear()
                self.state = State.FOLLOW

    def tick(self, send_fn, pending):
        self._update_state()

        if self._action_queue:
            if pending < 3:
                send_fn(self._action_queue.pop(0))
            return

        if self.state == State.SURVIVE:
            self._survive(send_fn, pending)
            return

        if self.state not in (State.ELEVATE, State.LEAD, State.FOLLOW):
            if self._try_fork(send_fn, pending):
                return

        if self.state == State.EXPLORE:
            self._explore(send_fn, pending)
        elif self.state == State.COLLECT:
            self._collect(send_fn, pending)
        elif self.state == State.ELEVATE:
            self._elevate(pending)
        elif self.state == State.LEAD:
            self._lead(send_fn, pending)
        elif self.state == State.FOLLOW:
            self._follow(send_fn, pending)

    def _update_state(self):
        if self._incanting:
            return

        food = self.player.inventory.get("food", 0)
        if food <= FOOD_CRITICAL:
            self.state = State.SURVIVE
            return

        if self.state == State.SURVIVE:
            if food >= FOOD_SAFE:
                self.state = State.EXPLORE
            return

        if self.state in (State.LEAD, State.FOLLOW):
            return

        missing = self.player.missing_for_elevation()

        if self.state == State.ELEVATE:
            if missing:
                self.state = State.COLLECT
                return
            req = self.player.elevation_requirements()
            if req.get("players", 1) > 1 and not self._incanting:
                self._lead_ticks = 0
                self._broadcast_ticks = 0
                self.state = State.LEAD
            return

        if not missing:
            if self.player.can_elevate():
                self.state = State.ELEVATE
            return

        if self.state == State.EXPLORE and self._look_ready:
            for resource in missing:
                if find_resource(self.player.last_look, resource) >= 0:
                    self.state = State.COLLECT
                    return

        if self.state == State.COLLECT and self._look_ready:
            visible = any(
                find_resource(self.player.last_look, r) >= 0
                for r in missing
            )
            if not visible:
                self.state = State.EXPLORE

    def _survive(self, send_fn, pending):
        if self._look_ready:
            self._look_ready = False
            idx = find_resource(self.player.last_look, "food")
            if idx == 0:
                self._action_queue.extend(["Take food", "Inventory"])
                return
            if idx > 0:
                self._action_queue.extend(navigate_to_tile(idx))
                self._action_queue.extend(["Take food", "Inventory"])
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
            for resource in missing:
                idx = find_resource(self.player.last_look, resource)
                if idx == 0:
                    self._action_queue.extend([f"Take {resource}", "Inventory"])
                    return
                if idx > 0:
                    self._action_queue.extend(navigate_to_tile(idx))
                    self._action_queue.extend([f"Take {resource}", "Inventory"])
                    return
        self._scan_or_wander(send_fn, pending)

    def _elevate(self, pending):
        if self._incanting or pending > 0:
            return
        req = self.player.elevation_requirements()
        for resource, count in req.items():
            if resource == "players":
                continue
            for _ in range(count):
                self._action_queue.append(f"Set {resource}")
        self._action_queue.append("Incantation")
        self._incanting = True
        self.player.consume_resources(req)

    def _lead(self, send_fn, pending):
        self._lead_ticks += 1
        self._broadcast_ticks += 1

        if self._lead_ticks >= LEAD_TIMEOUT:
            self._lead_ticks = 0
            self.state = State.COLLECT
            return

        if self._broadcast_ticks >= BROADCAST_INTERVAL:
            self._broadcast_ticks = 0
            send_fn(f"Broadcast ZAPPY:LEAD:{self.player.level}")

        if self._look_ready:
            self._look_ready = False
            self._lead_look_ticks = 0
            req = self.player.elevation_requirements()
            needed = req.get("players", 1)
            tile0 = self.player.last_look[0] if self.player.last_look else ""
            players_on_tile = tile0.split().count("player")
            if players_on_tile >= needed:
                for resource, count in req.items():
                    if resource == "players":
                        continue
                    for _ in range(count):
                        self._action_queue.append(f"Set {resource}")
                self._action_queue.append("Incantation")
                self._incanting = True
                self.player.consume_resources(req)
                self.state = State.ELEVATE
                return

        self._lead_look_ticks += 1
        if self._lead_look_ticks >= LEAD_LOOK_INTERVAL and pending == 0:
            self._lead_look_ticks = 0
            send_fn("Look")

    def _follow(self, send_fn, pending):
        self._follow_ticks += 1
        if self._follow_ticks >= FOLLOW_TIMEOUT:
            self._follow_ticks = 0
            self._follow_direction = None
            self.state = State.EXPLORE
            return
        if self._follow_direction in (0, None) or pending > 0:
            return
        moves = TOWARD_DIRECTION.get(self._follow_direction, ["Forward"])
        self._action_queue.extend(moves)
        self._follow_direction = None

    def _try_fork(self, send_fn, pending):
        self._fork_ticks += 1
        if (self._fork_ticks >= FORK_INTERVAL
                and self.player.inventory.get("food", 0) > FORK_FOOD_THRESHOLD
                and pending == 0):
            self._fork_ticks = 0
            send_fn("Fork")
            return True
        return False

    def _scan_or_wander(self, send_fn, pending):
        if pending == 0:
            self._steps_since_look = 0
            send_fn("Look")
        elif pending < 2:
            send_fn(random.choice(["Forward", "Forward", "Left", "Right"]))
