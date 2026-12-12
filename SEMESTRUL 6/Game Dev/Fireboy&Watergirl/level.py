import pygame
from constants import *
from player import Player
from sprites import Tile, Hazard, Door, Diamond

class Level:
    def __init__(self, surface):
        self.display_surface = surface
        self.score_fire = 0
        self.score_water = 0
        self.setup_level(LEVEL_1)
        
    def setup_level(self, layout):
        self.walls = pygame.sprite.Group()
        self.hazards = pygame.sprite.Group()
        self.doors = pygame.sprite.Group()
        self.diamonds = pygame.sprite.Group()
        self.players = pygame.sprite.Group()
        
        self.fireboy = None
        self.watergirl = None
        
        for row_index, row in enumerate(layout):
            for col_index, cell in enumerate(row):
                x = col_index * TILE_SIZE
                y = row_index * TILE_SIZE
                
                if cell == 'X':
                    wall = Tile(x, y, TILE_SIZE)
                    self.walls.add(wall)
                elif cell == '1':
                    self.fireboy = Player(x, y, "Fire")
                    self.players.add(self.fireboy)
                elif cell == '2':
                    self.watergirl = Player(x, y, "Water")
                    self.players.add(self.watergirl)
                elif cell == 'E':
                    door = Door(x, y, TILE_SIZE, "Fire")
                    self.doors.add(door)
                elif cell == 'W':
                    door = Door(x, y, TILE_SIZE, "Water")
                    self.doors.add(door)
                elif cell == 'R':
                    diamond = Diamond(x, y, TILE_SIZE, "Fire")
                    self.diamonds.add(diamond)
                elif cell == 'B':
                    diamond = Diamond(x, y, TILE_SIZE, "Water")
                    self.diamonds.add(diamond)
                elif cell == 'L':
                    hazard = Hazard(x, y + TILE_SIZE//2, TILE_SIZE, TILE_SIZE//2, "LAVA")
                    self.hazards.add(hazard)
                elif cell == 'O':
                    hazard = Hazard(x, y + TILE_SIZE//2, TILE_SIZE, TILE_SIZE//2, "WATER")
                    self.hazards.add(hazard)
                elif cell == 'G':
                    hazard = Hazard(x, y + TILE_SIZE//2, TILE_SIZE, TILE_SIZE//2, "GOO")
                    self.hazards.add(hazard)

    def run(self):
        for player in self.players:
            player.update(self.walls.sprites(), self.hazards.sprites())
            
        for player in self.players:
            hits = pygame.sprite.spritecollide(player, self.diamonds, False)
            for hit in hits:
                if hit.d_type == player.p_type:
                    hit.kill()
                    if player.p_type == "Fire":
                        self.score_fire += 1
                    else:
                        self.score_water += 1
                        
        fb_finished = False
        wg_finished = False
        for door in self.doors:
            if self.fireboy and door.d_type == "Fire" and self.fireboy.rect.colliderect(door.rect):
                door.open = True
                fb_finished = True
            elif door.d_type == "Fire":
                door.open = False
                
            if self.watergirl and door.d_type == "Water" and self.watergirl.rect.colliderect(door.rect):
                door.open = True
                wg_finished = True
            elif door.d_type == "Water":
                door.open = False
                
        self.walls.draw(self.display_surface)
        self.hazards.draw(self.display_surface)
        self.doors.draw(self.display_surface)
        for door in self.doors:
            door.update()
        self.diamonds.draw(self.display_surface)
        self.players.draw(self.display_surface)
        
        font = pygame.font.SysFont(None, 36)
        fb_text = font.render(f"Red Diamonds: {self.score_fire}", True, COLORS['DIAMOND_R'])
        wg_text = font.render(f"Blue Diamonds: {self.score_water}", True, COLORS['DIAMOND_B'])
        self.display_surface.blit(fb_text, (20, 20))
        self.display_surface.blit(wg_text, (550, 20))

        if (self.fireboy and self.fireboy.dead) or (self.watergirl and self.watergirl.dead):
            return "LOSE"
        elif fb_finished and wg_finished:
            return "WIN"
            
        return "PLAY"
