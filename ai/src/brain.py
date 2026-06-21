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


class State(Enum):
    SURVIVE = auto()
    EXPLORE = auto()
    COLLECT = auto()
    ELEVATE = auto()


class Brain:
    def __init__(self, player):
        self.player = player
        self.state = State.EXPLORE
        self._action_queue = []
        self._steps_since_look = 0
        self._look_ready = False
        self._incanting = False

    def on_look(self):
        self._look_ready = True

    def on_incantation_failed(self):
        self._incanting = False
        self.state = State.COLLECT

    def on_incantation_success(self):
        self._incanting = False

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

        missing = self.player.missing_for_elevation()

        if self.state == State.ELEVATE:
            if missing:
                self.state = State.COLLECT
            return

        if not missing:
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
                self._action_queue.append("Take food")
                return
            if idx > 0:
                self._action_queue.extend(navigate_to_tile(idx))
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
            for resource in missing:
                idx = find_resource(self.player.last_look, resource)
                if idx == 0:
                    self._action_queue.append(f"Take {resource}")
                    return
                if idx > 0:
                    self._action_queue.extend(navigate_to_tile(idx))
                    self._action_queue.append(f"Take {resource}")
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

    def _scan_or_wander(self, send_fn, pending):
        if pending == 0:
            self._steps_since_look = 0
            send_fn("Look")
            return
        send_fn(random.choice(["Forward", "Forward", "Left", "Right"]))
