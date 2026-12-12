import pygame
from constants import *
import assets

class Player(pygame.sprite.Sprite):
    def __init__(self, x, y, p_type):
        super().__init__()
        self.p_type = p_type
        self.scale = 3
        
        if p_type == "Fire":
            self.idle_frame = assets.create_sprite(assets.FIRE_IDLE, self.scale)
            self.run_frames = [assets.create_sprite(assets.FIRE_RUN1, self.scale),
                               assets.create_sprite(assets.FIRE_RUN2, self.scale)]
        else:
            self.idle_frame = assets.create_sprite(assets.WATER_IDLE, self.scale)
            self.run_frames = [assets.create_sprite(assets.WATER_RUN1, self.scale),
                               assets.create_sprite(assets.WATER_RUN2, self.scale)]
            
        self.image = self.idle_frame
        self.rect = self.image.get_rect(topleft=(x, y))
        
        self.vel_x = 0
        self.vel_y = 0
        self.on_ground = False
        self.facing_right = True
        
        self.animation_timer = 0
        self.frame_index = 0
        self.state = "idle"
        
        self.dead = False
        self.finished = False

    def get_input(self):
        keys = pygame.key.get_pressed()
        self.vel_x = 0
        
        if self.p_type == "Fire":
            if keys[pygame.K_LEFT]:
                self.vel_x = -MOVE_SPEED
                self.facing_right = False
            if keys[pygame.K_RIGHT]:
                self.vel_x = MOVE_SPEED
                self.facing_right = True
            if keys[pygame.K_UP] and self.on_ground:
                self.vel_y = JUMP_FORCE
                self.on_ground = False
        else:
            if keys[pygame.K_a]:
                self.vel_x = -MOVE_SPEED
                self.facing_right = False
            if keys[pygame.K_d]:
                self.vel_x = MOVE_SPEED
                self.facing_right = True
            if keys[pygame.K_w] and self.on_ground:
                self.vel_y = JUMP_FORCE
                self.on_ground = False
                
    def apply_gravity(self):
        self.vel_y += GRAVITY
        if self.vel_y > MAX_FALL_SPEED:
            self.vel_y = MAX_FALL_SPEED
            
    def animate(self):
        if self.vel_x == 0:
            self.state = "idle"
        else:
            self.state = "run"
            
        if self.state == "idle":
            self.image = self.idle_frame
        else:
            self.animation_timer += 1
            if self.animation_timer >= 10:
                self.frame_index = (self.frame_index + 1) % len(self.run_frames)
                self.animation_timer = 0
            self.image = self.run_frames[self.frame_index]
            
        if not self.facing_right:
            self.image = pygame.transform.flip(self.image, True, False)

    def update(self, walls, hazards):
        if self.dead or self.finished:
            return
            
        self.get_input()
        self.animate()
        
        self.rect.x += self.vel_x
        for wall in walls:
            if self.rect.colliderect(wall.rect):
                if self.vel_x > 0:
                    self.rect.right = wall.rect.left
                elif self.vel_x < 0:
                    self.rect.left = wall.rect.right
                    
        self.apply_gravity()
        self.rect.y += self.vel_y
        self.on_ground = False
        for wall in walls:
            if self.rect.colliderect(wall.rect):
                if self.vel_y > 0:
                    self.rect.bottom = wall.rect.top
                    self.vel_y = 0
                    self.on_ground = True
                elif self.vel_y < 0:
                    self.rect.top = wall.rect.bottom
                    self.vel_y = 0
                    
        for h in hazards:
            if self.rect.colliderect(h.rect):
                if h.h_type == "GOO":
                    self.dead = True
                elif h.h_type == "LAVA" and self.p_type == "Water":
                    self.dead = True
                elif h.h_type == "WATER" and self.p_type == "Fire":
                    self.dead = True
