#ifndef MOON_KNIGHT_H
#define MOON_KNIGHT_H

/* Commands sent from the debugger: set mk_command and (if needed)
   mk_argument, then resume the MCU. */
enum {
    MK_NONE=0, MK_START=1, MK_CONTINUE=2, MK_QUIT=3,
    MK_SELECT=4, MK_DIFFICULTY=5, MK_MOVE=6, MK_INSPECT=7,
    MK_TALK=8, MK_INVENTORY=9, MK_PUZZLE=10, MK_ATTACK=11,
    MK_DEFEND=12, MK_BACK=13, MK_FINAL=14, MK_STATUS=15,
    MK_MENU_RETURN=16
};

enum { MK_MENU=0, MK_CHARACTER=1, MK_DIFFICULTY_MENU=2,
       MK_EXPLORATION=3, MK_DIALOGUE=4, MK_INTERACTION=5,
       MK_BAG=6, MK_CHALLENGE=7, MK_COMBAT=8,
       MK_FINAL_CHOICE=9, MK_VICTORY=10, MK_GAME_OVER=11,
       MK_EXIT=12 };

/* All of these variables are visible in STM32 System Workbench Expressions. */
extern volatile int mk_command;       /* command number from enum above */
extern volatile int mk_argument;      /* choice number (usually 1, 2, or 3) */
extern volatile int mk_state;         /* current engine state */
extern volatile int mk_area;          /* 1=city, 2=temple */
extern volatile int mk_room;          /* 1..4 */
extern volatile int mk_player_hp;
extern volatile int mk_enemy_hp;
extern volatile int mk_difficulty;    /* 1=Easy, 2=Hard */
extern volatile int mk_character;     /* 1=Marc, 2=Steven, 3=Jake */
extern volatile int mk_key;
extern volatile int mk_amulet;
extern volatile int mk_crescent;
extern volatile int mk_puzzle_count;
extern volatile int mk_saved;
extern volatile unsigned int mk_screen_version;
extern char mk_screen[1200];

void MoonKnight_Init(void);
void MoonKnight_Tick(void);

/* This function is implemented in moon_combat.s (Cortex-M4 Thumb). */
int moon_damage_asm(int attack, int defense, int hard_bonus);

#endif
