# Moon-Knight-Shadow-of-Khonshu
Moon Knight: Shadows of Khonshu is a Marvel-inspired text-based role-playing game developed in C and ARM Assembly for the STM32L476RG microcontroller.  Players take control of Moon Knight as he investigates mysterious events, explores ancient locations, solves puzzles, collects artifacts, and battles a dangerous cult leader. 
The game features interactive dialogue, character selection, difficulty settings, and multiple endings based on player decisions.

Game Features
Three playable identities: Marc Spector, Steven Grant, and Jake Lockley

Two difficulty levels: Easy and Hard

Four explorable locations, Three interactive puzzles ,ASCII maps and collectible item artwork
Inventory management, Turn-based combat using ARM Assembly calculations , Enemy dialogue and character-specific responses
, Three possible endings.

Hardware and Software Requirements:

STM32L476RG Nucleo development board
STM32 System Workbench
PuTTY serial terminal
USB cable
C and ARM Assembly

How to Run the Game:
Connect the STM32 board to your computer using USB.

Open the project in STM32 System Workbench.

Build the project and verify there are no compilation errors.

Launch the debugger and press F8 to resume execution.

Open PuTTY.

Select Serial and enter your board's COM port.

Set the baud rate to 115200.

Click Open.

Reset the STM32 board if necessary.

The Moon Knight main menu should appear.

How to Play: 
All gameplay takes place inside the PuTTY terminal.

Type a command and press Enter to perform an action. Some commands require a second number to select an option.


Starting the Game:
Command	Action
1	Start a new game
2	Continue current game
3	Quit

Character Selection:
Command	Character
4 1	Marc Spector
4 2	Steven Grant
4 3	Jake Lockley

Difficulty Selection:
Command	Difficulty
5 1	Easy
5 2	Hard

Game Controls:
Command	Action
6	Move to another area
6 1	Move backward where available
6 2	Move forward where available
7	Examine or collect an item
8	Talk to a character
9	Open inventory
10	Start or answer a puzzle
11	Attack an enemy
12	Defend against an enemy
13	Return to exploration
15	Display player status
16	Return to main menu

Exploring the Game:
Players explore four connected locations.

1. New York Rooftop
Begin your investigation, collect equipment, investigate clues, and speak with an informant.

2. Museum Archive
Investigate ancient artifacts, speak with the curator, and solve a puzzle to progress.

3. Ancient Temple Entrance
Search for important artifacts and overcome challenges to access the ritual chamber.

4. Ritual Chamber
Complete the final challenge and confront the Cult Leader.


Puzzles and Challenges:
The game contains three interactive puzzles involving symbols, numbers, and ancient riddles.

To attempt a puzzle:

Navigate to the appropriate location.

Enter 10 to begin the puzzle.

Read the instructions and available answers.

Enter the command corresponding to your chosen answer.

Press Enter to submit.

Correct answers allow players to progress, while incorrect answers may require another attempt.


Combat System:
During combat, players can attack or defend.

11 — Attack the enemy.

12 — Defend to reduce incoming damage.

Combat damage is calculated using an ARM Assembly function.

Enemies taunt Moon Knight throughout battles, while Moon Knight responds with dialogue based on the selected character.

The player must reduce the enemy's HP to zero to win the fight.


Inventory and Collectibles:
Players can discover three major items:

Crescent Blade: Increases combat attack damage.

Temple Key: Allows access to the temple.

Moon Amulet: A mysterious artifact that influences the final outcome.

Enter 9 to view collected items and their ASCII artwork.


Game Endings:
After the final battle, the player makes a decision that determines the conclusion of the story.

The game contains three possible endings:

Freedom

Avatar

Darkness

Explore the game, collect important artifacts, and make your decisions carefully to discover each ending.


Difficulty Settings:
Attribute	Easy	Hard
Player starting HP	50	35
Cult Leader HP	24	40
Enemy base attack	7	11
Hard mode provides a greater combat challenge.



USART2 communication allows the STM32 board to display game output and receive player commands through PuTTY.

Project Version
Version: 1.0


Acknowledgments
Developed as an embedded systems programming project using STM32 System Workbench, STM32 HAL libraries, C, and ARM Assembly.

Moon Knight is a Marvel Comics character. This project is an unofficial, educational, fan-made game.
