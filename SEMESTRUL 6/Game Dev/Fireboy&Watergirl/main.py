import pygame
import sys
from constants import *
from level import Level

def draw_text(surface, text, font, color, center):
    text_obj = font.render(text, True, color)
    text_rect = text_obj.get_rect(center=center)
    surface.blit(text_obj, text_rect)

def main():
    pygame.init()
    screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))
    pygame.display.set_caption("Fireboy & Watergirl")
    clock = pygame.time.Clock()
    
    state = "MENU" # MENU, GAME, WIN, LOSE
    level = None
    
    font_large = pygame.font.SysFont(None, 72)
    font_medium = pygame.font.SysFont(None, 48)
    font_small = pygame.font.SysFont(None, 36)
    
    while True:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                pygame.quit()
                sys.exit()
                
            if event.type == pygame.KEYDOWN:
                if state == "MENU" and event.key == pygame.K_SPACE:
                    state = "GAME"
                    level = Level(screen)
                elif state in ["WIN", "LOSE"] and event.key == pygame.K_SPACE:
                    state = "MENU"
        
        screen.fill(COLORS['BG'])
        
        if state == "MENU":
            draw_text(screen, "Fireboy & Watergirl", font_large, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT//3))
            draw_text(screen, "Press SPACE to Start", font_medium, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT//2))
            draw_text(screen, "Fireboy: Arrows | Watergirl: WASD", font_small, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT*2//3))
            
        elif state == "GAME":
            res = level.run()
            if res == "WIN":
                state = "WIN"
            elif res == "LOSE":
                state = "LOSE"
                
        elif state == "WIN":
            draw_text(screen, "YOU WIN!", font_large, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT//3))
            score_text = f"Red Diamonds: {level.score_fire} | Blue Diamonds: {level.score_water}"
            draw_text(screen, score_text, font_medium, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT//2))
            draw_text(screen, "Press SPACE to return to Menu", font_small, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT*2//3))
            
        elif state == "LOSE":
            draw_text(screen, "YOU LOSE!", font_large, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT//3))
            draw_text(screen, "Press SPACE to return to Menu", font_small, COLORS['TEXT'], (SCREEN_WIDTH//2, SCREEN_HEIGHT//2))
            
        pygame.display.flip()
        clock.tick(FPS)

if __name__ == "__main__":
    main()
