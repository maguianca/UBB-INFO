import pygame
from constants import COLORS

class Tile(pygame.sprite.Sprite):
    def __init__(self, x, y, size):
        super().__init__()
        self.image = pygame.Surface((size, size))
        self.image.fill(COLORS['WALL'])
        pygame.draw.rect(self.image, (80, 80, 80), self.image.get_rect(), 2)
        self.rect = self.image.get_rect(topleft=(x, y))

class Hazard(pygame.sprite.Sprite):
    def __init__(self, x, y, width, height, h_type):
        super().__init__()
        self.h_type = h_type
        self.image = pygame.Surface((width, height))
        self.image.fill(COLORS[h_type])
        self.rect = self.image.get_rect(topleft=(x, y))
        
class Door(pygame.sprite.Sprite):
    def __init__(self, x, y, size, d_type):
        super().__init__()
        self.d_type = d_type
        self.open = False
        
        self.image_closed = pygame.Surface((size, size))
        self.image_open = pygame.Surface((size, size))
        
        if d_type == "Fire":
            self.image_closed.fill(COLORS['DOOR_FIRE_C'])
            self.image_open.fill(COLORS['DOOR_FIRE_O'])
        else:
            self.image_closed.fill(COLORS['DOOR_WATER_C'])
            self.image_open.fill(COLORS['DOOR_WATER_O'])
            
        pygame.draw.rect(self.image_closed, (0,0,0), self.image_closed.get_rect(), 3)
        pygame.draw.rect(self.image_open, (255,255,255), self.image_open.get_rect(), 3)
            
        self.image = self.image_closed
        self.rect = self.image.get_rect(topleft=(x, y))
        
    def update(self):
        if self.open:
            self.image = self.image_open
        else:
            self.image = self.image_closed
            
class Diamond(pygame.sprite.Sprite):
    def __init__(self, x, y, size, d_type):
        super().__init__()
        self.d_type = d_type
        self.image = pygame.Surface((size, size), pygame.SRCALPHA)
        color = COLORS['DIAMOND_R'] if d_type == "Fire" else COLORS['DIAMOND_B']
        
        mid_x, mid_y = size//2, size//2
        points = [(mid_x, 5), (size-5, mid_y), (mid_x, size-5), (5, mid_y)]
        pygame.draw.polygon(self.image, color, points)
        pygame.draw.polygon(self.image, (255,255,255), points, 2)
        
        self.rect = self.image.get_rect(topleft=(x, y))
