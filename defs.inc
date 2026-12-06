; =============================================================================
; FILE: defs.inc
;
; CONSTANTS FILE. It assigns clear names to values used for the display,
; movement, controls, colours, and other game settings.
; =============================================================================

; -----------------------------------------------------------------------------
; Screen and Tile Settings (Appendix A.1)
; -----------------------------------------------------------------------------
SCREEN_W            equ 320
SCREEN_H            equ 200
PLAY_TOP_Y          equ 16          ; First 16 pixels are used by the HUD
PLAY_BOTTOM_Y       equ 192         ; 12 tile rows; the last 8 pixels remain black
TILE_SIZE           equ 16
VIS_COLS            equ 20          ; Number of tiles visible across the screen
VIS_ROWS            equ 12          ; Number of visible tile rows

LEVEL_COLS          equ 60          ; Total level width in tiles (3 screens)
LEVEL_ROWS          equ 12          ; Total level height in tiles
LEVEL_MAP_BYTES     equ 720         ; Total map data size: 60 * 12
LEVEL_WIDTH_PX      equ 960         ; Level width in pixels
MAX_CAMERA_X        equ 640         ; Maximum horizontal camera position
CAMERA_FOLLOW_X     equ 160         ; Camera follows Mario after this screen position
HERO_MAX_X          equ 944         ; Furthest X position for the hero

VGA_SEG             equ 0A000h      ; Video memory segment used in VGA Mode 13h
FB_WORDS            equ 32000       ; Word count for framebuffer copy operations
FB_PARAGRAPHS       equ 0FA0h       ; 4000 paragraphs make up 64000 bytes

; -----------------------------------------------------------------------------
; Tile IDs (Appendix A.2 and castle decoration)
; -----------------------------------------------------------------------------
TILE_SKY            equ 0           ; Empty sky tile
TILE_GROUND         equ 1           ; Solid ground tile
TILE_BRICK          equ 2           ; Breakable brick for Super Mario (+50)
TILE_Q_COIN         equ 3           ; Question block that gives a coin (+200)
TILE_Q_MUSH         equ 4           ; Question block containing a mushroom
TILE_EMPTY          equ 5           ; Used question block
TILE_PIPE_TL        equ 6           ; Top-left part of a pipe
TILE_PIPE_TR        equ 7           ; Top-right part of a pipe
TILE_PIPE_BL        equ 8           ; Bottom-left part of a pipe
TILE_PIPE_BR        equ 9           ; Bottom-right part of a pipe
TILE_STAIR          equ 10          ; Solid stair tile
TILE_COIN           equ 11          ; Collectible coin on the map (+200)
TILE_FLAG           equ 12          ; Flag pole that completes the level
TILE_CASTLE_WALL    equ 13          ; Decorative castle wall tile
TILE_CASTLE_TOP     equ 14          ; Decorative castle top section
TILE_CASTLE_DOOR    equ 15          ; Decorative castle entrance

; -----------------------------------------------------------------------------
; Keyboard Scan Codes (Appendix A.3)
; -----------------------------------------------------------------------------
KEY_ESC             equ 01h
KEY_P               equ 19h
KEY_ENTER           equ 1Ch
KEY_LSHIFT          equ 2Ah
KEY_SPACE           equ 39h
KEY_F1              equ 3Bh         ; Debug option: reduce the timer to 5 seconds
KEY_F2              equ 3Ch         ; Debug option: set the coin count to 99
KEY_UP              equ 48h
KEY_LEFT            equ 4Bh
KEY_RIGHT           equ 4Dh
KEY_DOWN            equ 50h

; -----------------------------------------------------------------------------
; Game Limits and Timer Values (Appendix A.4, 30 Hz)
; -----------------------------------------------------------------------------
PIT_DIVISOR_30HZ    equ 39773       ; PIT value for a timer rate close to 30 Hz
TICKS_PER_SEC       equ 30          ; Number of ticks in one second

START_LIVES         equ 3
MAX_LIVES           equ 99
START_TIME          equ 300
HP_SMALL            equ 1
HP_SUPER            equ 2

SCORE_MAX_HI        equ 000Fh       ; High word of the maximum score (999,999)
SCORE_MAX_LO        equ 423Fh

INVULN_TICKS        equ 60          ; Invulnerability duration after taking damage
FLAT_GOOMBA_TICKS   equ 30          ; Time a flattened Goomba stays visible
SHELL_GRACE_TICKS   equ 8           ; Short delay after a shell is kicked
DEATH_ANIM_TICKS    equ 45          ; Duration of the death animation
LIFE_LOST_TICKS     equ 60          ; Duration of the life-lost screen
WIN_SLIDE_MIN_TICKS equ 30          ; Minimum time for the flag slide
WIN_WALK_TICKS      equ 30          ; Time used for the walk to the castle

HERO_START_X        equ 32          ; Starting horizontal position in the level
HERO_START_Y        equ 144         ; Starting vertical position above the ground
HERO_HITBOX_XOFF    equ 2           ; Horizontal offset of the hero hitbox
HERO_HITBOX_W       equ 12
HERO_SMALL_H        equ 16
HERO_SUPER_H        equ 32

MAX_ENEMIES         equ 8           ; Maximum number of active enemies
ENEMY_REC_SIZE      equ 16          ; Size of one enemy data record
MAX_POPUPS          equ 4           ; Maximum number of score pop-ups at once
POPUP_REC_SIZE      equ 8           ; Size of one pop-up data record

; -----------------------------------------------------------------------------
; Movement and Physics Values in 8.8 Signed Fixed Point (Appendix A.5)
; -----------------------------------------------------------------------------
PHYS_ACCEL          equ 0020h       ; Acceleration while moving
PHYS_FRICTION       equ 0010h       ; Slows the hero when no direction is pressed
PHYS_BRAKE          equ 0040h       ; Stronger slowdown when changing direction
PHYS_MAX_WALK       equ 0180h       ; Maximum walking speed
PHYS_MAX_RUN        equ 0280h       ; Maximum running speed
PHYS_GRAVITY        equ 0040h       ; Downward acceleration
PHYS_JUMP_VEL       equ 0FA80h      ; Initial upward speed for a jump
PHYS_JUMP_CUT       equ 0FE00h      ; Shortens the jump when the button is released
PHYS_MAX_FALL       equ 0400h       ; Maximum falling speed
PHYS_STOMP_VEL      equ 0FD00h      ; Bounce speed after a normal stomp
PHYS_STOMP_HIGH     equ 0FC00h      ; Higher bounce when Space is held
PHYS_DEATH_HOP      equ 0FB20h      ; Upward movement during the death animation

PHYS_GOOMBA_SPD     equ 0080h       ; Goomba movement speed
PHYS_KOOPA_SPD      equ 00C0h       ; Koopa movement speed
PHYS_SHELL_SPD      equ 0300h       ; Speed of a moving shell
PHYS_MUSH_SPD       equ 0100h       ; Mushroom movement speed

; -----------------------------------------------------------------------------
; Enemy Types, States and Record Field Offsets (Module 11)
; -----------------------------------------------------------------------------
ENT_NONE            equ 0
ENT_GOOMBA          equ 1
ENT_KOOPA           equ 2

EST_DEAD            equ 0
EST_WAITING         equ 1           ; Waits until close to the visible screen
EST_WALKING         equ 2
EST_FLAT            equ 3           ; Goomba after being stomped
EST_SHELL_STILL     equ 4           ; Koopa shell at rest
EST_SHELL_SLIDE     equ 5           ; Koopa shell moving across the ground

EN_TYPE             equ 0           ; Enemy type byte
EN_STATE            equ 1           ; Current state byte
EN_X_INT            equ 2           ; Integer part of world X position
EN_X_FRAC           equ 4           ; Fractional part of X position
EN_DIR              equ 5           ; Facing direction: 0 right, 1 left
EN_Y_INT            equ 6           ; Integer part of world Y position
EN_Y_FRAC           equ 8           ; Fractional part of Y position
EN_TIMER            equ 9           ; Timer used by enemy states
EN_VX               equ 10          ; Horizontal velocity (8.8 format)
EN_VY               equ 12          ; Vertical velocity (8.8 format)
EN_GROUND           equ 14          ; Indicates whether the enemy is grounded
EN_ANIM             equ 15          ; Toggles the walking animation

; -----------------------------------------------------------------------------
; Hero Poses and Sprite Display Flags (Module 4)
; -----------------------------------------------------------------------------
POSE_STAND          equ 0
POSE_RUN            equ 1
POSE_JUMP           equ 2

SPR_FLIP_X          equ 01h         ; Flip the sprite from left to right
SPR_TALL            equ 02h         ; Use the taller 16x32 sprite
SPR_BLINK           equ 04h         ; Skip drawing on alternate frames

; -----------------------------------------------------------------------------
; Game State Values (Section 5.12, Jump Table Indices)
; -----------------------------------------------------------------------------
STATE_TITLE         equ 0
STATE_PLAYING       equ 1
STATE_PAUSED        equ 2
STATE_DYING         equ 3
STATE_LIFE_LOST     equ 4
STATE_WIN_SEQ       equ 5
STATE_LEVEL_COMP    equ 6
STATE_GAME_OVER     equ 7
STATE_EXIT          equ 8

; -----------------------------------------------------------------------------
; Custom VGA Palette Values (Loaded into DAC indices 16..45 in Module 2)
; Palette index 0 is used for sprite transparency and black UI areas.
; -----------------------------------------------------------------------------
COL_BLACK           equ 0           ; Transparent sprite colour and screen black
COL_SKY             equ 16          ; Blue used for the sky
COL_BRICK           equ 17          ; Main brick colour
COL_BRICK_DARK      equ 18          ; Dark shade for brick lines
COL_BRICK_HI        equ 19          ; Lighter brick shade
COL_GRASS           equ 20          ; Main grass colour
COL_GRASS_HI        equ 21          ; Highlight for grass and bushes
COL_DIRT            equ 22          ; Main ground colour
COL_DIRT_DARK       equ 23          ; Dark details in the dirt
COL_PIPE_DARK       equ 24          ; Dark green pipe shade
COL_PIPE_MID        equ 25          ; Main pipe green
COL_PIPE_HI         equ 26          ; Light pipe highlight
COL_GOLD            equ 27          ; Main colour for coins and question blocks
COL_GOLD_HI         equ 28          ; Bright highlight for gold objects
COL_GOLD_DARK       equ 29          ; Shadow shade for coins and blocks
COL_SKIN            equ 30          ; Skin tone used for Mario
COL_RED             equ 31          ; Red used for the cap, heart, and mushroom
COL_BLUE            equ 32          ; Blue colour for Mario's overalls
COL_BROWN           equ 33          ; Used for hair, boots, and Goombas
COL_WHITE           equ 34          ; White used for text, eyes, and clouds
COL_GRAY            equ 35          ; Grey shade for empty hearts and shadows
COL_STAIR           equ 36          ; Main stair block colour
COL_STAIR_HI        equ 37          ; Lighter stair block shade
COL_STAIR_DARK      equ 38          ; Darker stair block shade
COL_CASTLE          equ 39          ; Colour used for castle walls
COL_CLOUD_SHD       equ 40          ; Shading beneath clouds
COL_UI_BG           equ 41          ; Background colour for UI panels
COL_UI_BORDER       equ 42          ; Border colour for UI panels
COL_KOOPA_SH        equ 43          ; Main green shade for Koopa shells
COL_KOOPA_HI        equ 44          ; Highlight on Koopa shells
COL_OUTLINE         equ 45          ; Near-black colour for sprite outlines