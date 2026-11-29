#include "moon_knight.h"
#include <stdio.h>
#include <string.h>

volatile int mk_command=0, mk_argument=0;
volatile int mk_state=MK_MENU, mk_area=1, mk_room=1;
volatile int mk_player_hp=0, mk_enemy_hp=0, mk_difficulty=1, mk_character=1;
volatile int mk_key=0, mk_amulet=0, mk_crescent=0, mk_puzzle_count=0;
volatile int mk_saved=0;
volatile unsigned int mk_screen_version=0;
char mk_screen[1200];

static int puzzle1=0, puzzle2=0, puzzle3=0, clues=0;
static int defending=0, end_id=0, turn_count=0;

/* Designed to run without UART, printf retargeting, or an operating system.
 * Examine mk_screen in the debugger and set mk_command/mk_argument.
 */
static void screen(const char *text)
{
    strncpy(mk_screen, text, sizeof(mk_screen)-1);
    mk_screen[sizeof(mk_screen)-1]='\0';
    mk_screen_version++;
}

static void menu(void)
{
    mk_state=MK_MENU;
    screen("MOON KNIGHT: SHADOWS OF KHONSHU\n"
           "MAIN MENU\n1 START (command=1)\n2 CONTINUE (command=2)\n"
           "3 QUIT (command=3)\nSet mk_command in Expressions.");
}

static void new_game(void)
{
    mk_area=1; mk_room=1; mk_key=0; mk_amulet=0; mk_crescent=0;
    mk_puzzle_count=0; mk_saved=0; puzzle1=0; puzzle2=0; puzzle3=0;
    clues=0; defending=0; end_id=0; turn_count=0;
    mk_state=MK_CHARACTER;
    screen("CHARACTER SELECTION\n"
           "1 Marc Spector - fighter\n2 Steven Grant - historian\n"
           "3 Jake Lockley - investigator\n"
           "command=4, argument=1/2/3 to choose.");
}

static void show_map(void)
{
    mk_state=MK_EXPLORATION;
    mk_saved=1;
    if (mk_room==1) {
        screen("AREA 1: NEW YORK CITY / ROOFTOP\n"
               "+--------------------------+\n"
               "| P    ?    I             |\n"
               "|               -> MUSEUM |\n"
               "+--------------------------+\n"
               "P=YOU ?=CLUE I=CRESCENT\n"
               "command 7 inspect (arg 1=weapon,2=clue)\n"
               "command 8 talk; 6 move to room 2; 9 inventory.\n"
               "16 Main Menu (to use Continue).");
    } else if (mk_room==2) {
        screen("AREA 1: NEW YORK CITY / MUSEUM\n"
               "+--------------------------+\n"
               "| P  NPC  ?  [LOCK]       |\n"
               "|  < ROOFTOP     -> TEMPLE|\n"
               "+--------------------------+\n"
               "NPC=CURATOR ?=TABLET\n"
               "command 8 talk; 7 inspect; 10 puzzle (arg=1/2/3)\n"
               "command 6 move (arg=1 back,2 forward).\n"
               "16 Main Menu. Puzzle answer: use NPC hint.");
    } else if (mk_room==3) {
        screen("AREA 2: ANCIENT TEMPLE / ENTRANCE\n"
               "+--------------------------+\n"
               "| P     A      [GATE]     |\n"
               "|   < MUSEUM   -> CHAMBER |\n"
               "+--------------------------+\n"
               "A=AMULET (collect with inspect)\n"
               "command 7 inspect; 10 puzzle (arg=1/2/3)\n"
               "command 6 move (arg=1 back,2 forward).\n"
               "Gate requires puzzles 1 and 2. 16 Main Menu.");
    } else {
        screen("AREA 2: ANCIENT TEMPLE / RITUAL ROOM\n"
               "+--------------------------+\n"
               "| P  ?     CULT LEADER    |\n"
               "|   < ENTRANCE     BOSS   |\n"
               "+--------------------------+\n"
               "?=FINAL RIDDLE\n"
               "command 10 puzzle (arg=1/2/3)\n"
               "command 11 attack or 12 defend once puzzle solved\n"
               "command 6 move (arg=1 back). 16 Main Menu.\n");
    }
}

static void show_inventory(void)
{
    char buf[1200];
    mk_state=MK_BAG;
    snprintf(buf,sizeof(buf),"INVENTORY: %s %s %s\n"
             "CRESCENT (weapon): %s\n"
             "  /\\_ /\\  (ASCII crescent blade)\n"
             "TEMPLE KEY: %s\n"
             "  o==|==>  (ASCII key)\n"
             "MOON AMULET: %s\n"
             "  ( * )   (ASCII amulet)\n"
             "PUZZLES: %d / 3\ncommand=13 to return.",
             mk_crescent ? "[W]":"",mk_key ? "[K]":"",mk_amulet ? "[A]":"",
             mk_crescent ? "COLLECTED":"not collected",
             mk_key ? "COLLECTED":"not collected",
             mk_amulet ? "COLLECTED":"not collected",
             mk_puzzle_count);
    screen(buf);
}

static void show_status(void)
{
    char buf[1200];
    snprintf(buf,sizeof(buf),"MOON KNIGHT STATUS\n"
        "State=%d Area=%d Room=%d\nCharacter=%d Difficulty=%d\n"
        "HP=%d Enemy HP=%d\nCrescent=%d Key=%d Amulet=%d\n"
        "Puzzles=%d/3 Saved=%d\ncommand=13 to return to map.",
        mk_state,mk_area,mk_room,mk_character,mk_difficulty,
        mk_player_hp,mk_enemy_hp,mk_crescent,mk_key,mk_amulet,
        mk_puzzle_count,mk_saved);
    screen(buf);
}

static void puzzle_screen(void)
{
    mk_state=MK_CHALLENGE;
    if(mk_room==2) {
        screen("PUZZLE 1: SYMBOL ORDER\n"
               "Curator hint: the moon rises before the sun.\n"
               "1 SUN, MOON, STAR\n2 MOON, STAR, SUN\n3 STAR, SUN, MOON\n"
               "command=10, argument=1/2/3. Correct earns TEMPLE KEY.");
    } else if(mk_room==3) {
        screen("PUZZLE 2: LOCKED TEMPLE GATE\n"
               "The tablet reads: 2, 4, 8, ?\n"
               "1 = 10\n2 = 12\n3 = 16\n"
               "command=10, argument=1/2/3 to unlock gate.");
    } else {
        screen("PUZZLE 3: ANCIENT RIDDLE\n"
               "I have phases but no voice; I light the night.\n"
               "1 SUN\n2 MOON\n3 STAR\n"
               "command=10, argument=1/2/3 to begin boss fight.");
    }
}

/* Short, original comic-inspired dialogue. No lines copied from comics. */
static const char *moon_voice_attack(void)
{
    if (mk_character==2) return "STEVEN: I know the history. You are not making it.";
    if (mk_character==3) return "JAKE: You picked the wrong night to get loud.";
    return "MARC: I have fought worse things in darker places.";
}

static const char *moon_voice_hurt(void)
{
    if (mk_character==2) return "STEVEN: That hurt. Still standing, though.";
    if (mk_character==3) return "JAKE: Keep swinging. See what happens.";
    return "MARC: That all you have?";
}

static const char *cult_taunt(int turn)
{
    switch (turn % 4) {
      case 0: return "CULT LEADER: Your moon god cannot save you!";
      case 1: return "CULT LEADER: That hood won't hide your fear!";
      case 2: return "CULT LEADER: Kneel before the rising darkness!";
      default:return "CULT LEADER: You're just a man in a mask!";
    }
}

static void begin_combat(void)
{
    mk_state=MK_COMBAT;
    mk_enemy_hp=(mk_difficulty==2)?40:24;
    defending=0;
    turn_count=0;
    {
      char buf[1200];
      snprintf(buf,sizeof(buf),
        "THE CULT LEADER STEPS OUT OF THE SHADOWS.\n"
        "CULT LEADER: Khonshu sent his little pet? Pathetic.\n"
        "%s\n\n"
        "BOSS FIGHT: 11 ATTACK | 12 DEFEND\n"
        "Defending reduces the next hit.\n"
        "Damage is calculated in ARM Assembly.",moon_voice_attack());
      screen(buf);
    }
}

static void fight(int do_defend)
{
    char buf[1200];
    int player_attack=(mk_character==1)?13:((mk_character==2)?9:11);
    int enemy_attack=(mk_difficulty==2)?11:7;
    int hit=0, taken;
    const char *action;
    mk_state=MK_COMBAT;
    if(do_defend) {
        defending=1;
        action="MOON KNIGHT braces for the next strike.";
    } else {
        hit=moon_damage_asm(player_attack+(mk_crescent?3:0),
                            (mk_difficulty==2)?5:3,0);
        mk_enemy_hp-=hit;
        if(mk_enemy_hp<0) mk_enemy_hp=0;
        action="MOON KNIGHT lands a crescent-powered hit!";
    }
    turn_count++;
    if(mk_enemy_hp<=0) {
        mk_state=MK_FINAL_CHOICE;
        snprintf(buf,sizeof(buf),
            "%s\n%s\nDamage inflicted: %d\n"
            "CULT LEADER: No... the ritual was supposed to be mine!\n"
            "MOON KNIGHT: It ends here.\n\n"
            "ENEMY DEFEATED! FINAL DECISION\n"
            "1 BREAK THE SEAL (requires moon amulet)\n"
            "2 ACCEPT KHONSHU'S DEAL\n3 REFUSE THE DEAL\n"
            "Enter: 14 1 / 14 2 / 14 3",
            action,moon_voice_attack(),hit);
        screen(buf);
        return;
    }
    taken=moon_damage_asm(enemy_attack,defending?7:2,0);
    mk_player_hp-=taken;
    defending=0;
    if(mk_player_hp<=0) {
        mk_player_hp=0;
        snprintf(buf,sizeof(buf),
            "%s\nDamage inflicted: %d\n%s\n"
            "The cult leader hits you for %d damage.\n"
            "CULT LEADER: You should have stayed buried!\n\n"
            "GAME OVER - Moon Knight has fallen.\n"
            "1 = NEW GAME | 3 = QUIT",
            action,hit,cult_taunt(turn_count),taken);
        screen(buf);
        return;
    }
    snprintf(buf,sizeof(buf),
        "BOSS FIGHT - TURN %d\n"
        "%s\n%s\n"
        "You dealt %d damage. Enemy HP: %d\n\n"
        "%s\n"
        "The cult leader strikes for %d damage.\n"
        "%s\n"
        "Moon Knight HP: %d\n\n"
        "11 ATTACK | 12 DEFEND",
        turn_count,action,do_defend?"MOON KNIGHT: Come on, then.":moon_voice_attack(),
        hit,mk_enemy_hp,cult_taunt(turn_count),taken,moon_voice_hurt(),mk_player_hp);
    screen(buf);
}

void MoonKnight_Init(void)
{
    mk_command=0; mk_argument=0;
    mk_saved=0;
    menu();
}

void MoonKnight_Tick(void)
{
    int command=mk_command;
    int arg=mk_argument;
    /* Clear command FIRST: the debugger can send the next one safely. */
    if(command==MK_NONE) return;
    mk_command=MK_NONE;
    mk_argument=0;

    if(command==MK_QUIT) {mk_state=MK_EXIT;screen("EXIT: GAME CLOSED.");return;}
    if(command==MK_MENU_RETURN && mk_saved && mk_state!=MK_COMBAT &&
       mk_state!=MK_FINAL_CHOICE) {menu();return;}
    if(command==MK_START && (mk_state==MK_MENU || mk_state==MK_GAME_OVER ||
                             mk_state==MK_VICTORY || mk_state==MK_EXIT)) {
        new_game();return;
    }
    if((mk_state==MK_MENU || mk_state==MK_EXIT) && command==MK_CONTINUE) {
        if(mk_saved) show_map();
        else screen("NO SAVE YET. command=1 to start.");
        return;
    }
    if(mk_state==MK_CHARACTER && command==MK_SELECT) {
        if(arg>=1 && arg<=3) {
            mk_character=arg;mk_state=MK_DIFFICULTY_MENU;
            screen("CHOOSE DIFFICULTY\n1 EASY (HP=50, enemy HP=24)\n"
                   "2 HARD (HP=35, enemy HP=40)\n"
                   "command=5, argument=1/2.");
        } else screen("Choose character 1, 2, or 3. command=4.");
        return;
    }
    if(mk_state==MK_DIFFICULTY_MENU && command==MK_DIFFICULTY) {
        if(arg==1 || arg==2) {
            mk_difficulty=arg;
            mk_player_hp=(arg==1)?50:35;
            show_map();
        } else screen("Difficulty must be 1 or 2. command=5.");
        return;
    }
    if(command==MK_STATUS && mk_saved && mk_state!=MK_COMBAT) {show_status();return;}
    if(command==MK_BACK && mk_saved && mk_state!=MK_COMBAT &&
       mk_state!=MK_FINAL_CHOICE && mk_state!=MK_GAME_OVER) {show_map();return;}
    if(command==MK_INVENTORY && mk_saved && mk_state!=MK_COMBAT &&
       mk_state!=MK_FINAL_CHOICE) {show_inventory();return;}
    if(command==MK_MOVE && mk_state==MK_EXPLORATION) {
        if(mk_room==1) {mk_room=2;show_map();}
        else if(mk_room==2) {
            if(arg==1) {mk_room=1;show_map();}
            else if(mk_key) {mk_room=3;mk_area=2;show_map();}
            else screen("LOCKED: solve the museum puzzle to find the key.\n"
                        "command=10 to start puzzle.");
        } else if(mk_room==3) {
            if(arg==1) {mk_room=2;mk_area=1;show_map();}
            else if(puzzle2) {mk_room=4;show_map();}
            else screen("GATE LOCKED: solve puzzle 2 (command=10).");
        } else if(mk_room==4 && arg==1) {mk_room=3;show_map();}
        return;
    }
    if(command==MK_TALK && mk_state==MK_EXPLORATION) {
        mk_state=MK_DIALOGUE;
        if(mk_room==1) screen("INFORMANT: The cult is already waiting for you.\n"
                              "MOON KNIGHT: Then they can keep waiting.\n"
                              "INFORMANT: Find the curator. He knows the symbols.\n"
                              "command=13 to return.");
        else if(mk_room==2) {clues=1;screen("CURATOR: Moon, then Star, then Sun.\n"
                                     "MOON KNIGHT: Finally, a useful answer.\n"
                                     "CLUE SAVED. command=13 to return.");}
        else screen("No friendly NPC here. command=13 to return.");
        return;
    }
    if(command==MK_INSPECT && mk_state==MK_EXPLORATION) {
        mk_state=MK_INTERACTION;
        if(mk_room==1 && arg==1) {
            mk_crescent=1;
            screen("FOUND: CRESCENT BLADE!\n  /\\_ /\\\n"
                   "MOON KNIGHT: Now this feels familiar.\n"
                   "Weapon damage +3. Enter 13 to return.");
        } else if(mk_room==1) {
            clues=1;screen("CLUE: The museum tablet points toward the moon.\n"
                           "command=13 to return.");
        } else if(mk_room==2) {
            screen("STONE TABLET: Three symbols are carved into stone.\n"
                   "Talk to the curator for their order.\ncommand=13 to return.");
        } else if(mk_room==3) {
            mk_amulet=1;
            screen("FOUND: ANCIENT MOON AMULET!\n  ( * )\n"
                   "KHONSHU: That relic binds more than stone.\n"
                   "MOON KNIGHT: Then I will use it to end this.\n"
                   "Freedom ending unlocked. Enter 13 to return.");
        } else {
            screen("THE ALTAR GLOWS. Solve the final riddle.\n"
                   "command=13 to return.");
        }
        return;
    }
    if(command==MK_PUZZLE && (mk_state==MK_EXPLORATION || mk_state==MK_CHALLENGE)) {
        int correct=(mk_room==2)?2:((mk_room==3)?3:2);
        if(mk_state==MK_EXPLORATION) {puzzle_screen();return;}
        if(arg!=correct) {
            screen("WRONG ANSWER. THE ANCIENT SYMBOLS FLASH RED.\n"
                   "CULT VOICE: The moon knight cannot even read!\n"
                   "MOON KNIGHT: Keep talking. I am thinking.\n"
                   "Try 10 1, 10 2, or 10 3.");
            return;
        }
        if(mk_room==2 && !puzzle1) {
            puzzle1=1;mk_key=1;mk_puzzle_count++;
            screen("PUZZLE 1 SOLVED! TEMPLE KEY FOUND!\n  o==|==>\n"
                   "CURATOR: You actually deciphered it!\n"
                   "MOON KNIGHT: Good. Open the way.\n"
                   "Enter 13, then 6 2 to enter the temple.");
        } else if(mk_room==3 && !puzzle2) {
            puzzle2=1;mk_puzzle_count++;
            screen("PUZZLE 2 SOLVED! THE GATE OPENS.\n"
                   "CULT VOICE: You have no right to enter!\n"
                   "MOON KNIGHT: Try stopping me.\n"
                   "Enter 13, then 6 2 to reach the chamber.");
        } else if(mk_room==4 && !puzzle3) {
            puzzle3=1;mk_puzzle_count++;
            begin_combat();
        } else screen("PUZZLE ALREADY SOLVED. command=13 to return.");
        return;
    }
    if(mk_state==MK_COMBAT && (command==MK_ATTACK || command==MK_DEFEND)) {
        fight(command==MK_DEFEND);return;
    }
    if(mk_state==MK_FINAL_CHOICE && command==MK_FINAL) {
        if(arg==1 && !mk_amulet) {
            screen("NEED THE MOON AMULET! Choose 2 or 3.\n"
                   "command=14, argument=2/3.");return;
        }
        if(arg>=1 && arg<=3) {
            mk_state=MK_VICTORY;
            end_id=arg;
            if(arg==1) screen("*** VICTORY: FREEDOM ***\n"
                              "You broke Khonshu's seal and saved the city!\n"
                              "command=1 play again, 3 quit.");
            else if(arg==2) screen("*** VICTORY: AVATAR ***\n"
                                    "You remain Khonshu's champion.\n"
                                    "command=1 play again, 3 quit.");
            else screen("*** ENDING: DARKNESS ***\n"
                        "The ritual succeeds.\n"
                        "command=1 play again, 3 quit.");
        }
        return;
    }
    screen("COMMAND NOT VALID IN THIS STATE.\n"
           "Try 13 (Back), 15 (Status), or inspect mk_state.");
}
