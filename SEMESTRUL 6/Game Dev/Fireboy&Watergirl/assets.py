import pygame
from constants import COLORS

def create_sprite(ascii_art, scale=3):
    height = len(ascii_art)
    width = len(ascii_art[0])
    surf = pygame.Surface((width * scale, height * scale), pygame.SRCALPHA)
    
    cmap = {
        'R': (255, 0, 0),
        'r': (255, 100, 100),
        'B': (0, 0, 255),
        'b': (100, 100, 255),
        'W': (255, 255, 255),
        'k': (0, 0, 0),
        'C': (0, 255, 255),
        '.': (0, 0, 0, 0)
    }
    
    for row_idx, row in enumerate(ascii_art):
        for col_idx, char in enumerate(row):
            if char in cmap and char != '.':
                pygame.draw.rect(
                    surf, 
                    cmap[char], 
                    (col_idx * scale, row_idx * scale, scale, scale)
                )
    return surf

FIRE_IDLE = [
    "....rr....",
    "...rrrr...",
    "..rkWkr...",
    "...rrrr...",
    "....rr....",
    "....rr....",
    "...r..r...",
    "...R..R...",
    "...R..R...",
    "..RR..RR.."
]

FIRE_RUN1 = [
    "....rr....",
    "...rrrr...",
    "..rkWkr...",
    "...rrrr...",
    "....rr....",
    "....rr....",
    "...r......",
    "...R..R...",
    "..RR...R..",
    ".......RR."
]

FIRE_RUN2 = [
    "....rr....",
    "...rrrr...",
    "..rkWkr...",
    "...rrrr...",
    "....rr....",
    "....rr....",
    "......r...",
    "...R..R...",
    "..R...RR..",
    ".RR......."
]

WATER_IDLE = [
    "....bb....",
    "...bbbb...",
    "...kCkb...",
    "...bbbb...",
    "....bb....",
    "....bb....",
    "...b..b...",
    "...B..B...",
    "...B..B...",
    "..BB..BB.."
]

WATER_RUN1 = [
    "....bb....",
    "...bbbb...",
    "...kCkb...",
    "...bbbb...",
    "....bb....",
    "....bb....",
    "...b......",
    "...B..B...",
    "..BB...B..",
    ".......BB."
]

WATER_RUN2 = [
    "....bb....",
    "...bbbb...",
    "...kCkb...",
    "...bbbb...",
    "....bb....",
    "....bb....",
    "......b...",
    "...B..B...",
    "..B...BB..",
    ".BB......."
]
