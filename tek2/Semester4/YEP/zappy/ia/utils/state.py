from enum import Enum, auto

class State(Enum):
    IDLE = auto()
    GATHERING = auto()
    WAITING = auto()
    STARVING = auto()
    INCANTING = auto()
    TERMINATED = auto()
    # MOVING_TO_INCANTATION = auto()
