# constants.py
SCREEN_WIDTH = 800
SCREEN_HEIGHT = 600
FPS = 60

TILE_SIZE = 40
GRAVITY = 0.5
MAX_FALL_SPEED = 10
JUMP_FORCE = -10
MOVE_SPEED = 4

# Map Symbols
# . = Empty
# X = Wall
# 1 = Fireboy Start
# 2 = Watergirl Start
# E = Fire Door
# W = Water Door
# R = Red Diamond
# B = Blue Diamond
# L = Lava (Deadly to Watergirl)
# O = Water (Deadly to Fireboy)
# G = Green Goo (Deadly to both)

LEVEL_1 = [
    "XXXXXXXXXXXXXXXXXXXX",
    "X E              W X",
    "XXXX            XXXX",
    "X         R        X",
    "X   XXXXXXXXXXXX   X",
    "X O              L X",
    "XXXX            XXXX",
    "X         B        X",
    "X   XXXXXXXXXXXX   X",
    "X R              B X",
    "XXXX            XXXX",
    "X                  X",
    "X   XXXXXXXXXXXX   X",
    "X 1              2 X",
    "XXXXXXXXXXXXXXXXXXXX"
]

COLORS = {
    'BG': (30, 30, 30),
    'WALL': (100, 100, 100),
    'LAVA': (255, 60, 0),
    'WATER': (0, 100, 255),
    'GOO': (0, 255, 0),
    'DOOR_FIRE_C': (150, 0, 0),
    'DOOR_WATER_C': (0, 0, 150),
    'DOOR_FIRE_O': (255, 80, 80),
    'DOOR_WATER_O': (80, 80, 255),
    'FIREBOY': (255, 50, 50),
    'WATERGIRL': (50, 150, 255),
    'DIAMOND_R': (255, 0, 0),
    'DIAMOND_B': (0, 0, 255),
    'TEXT': (255, 255, 255)
}
