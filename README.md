# Moon Knight: Shadows of Khonshu — Playable Web Edition

A Marvel-inspired text-based role-playing game that uses a dark, clickable browser interface. It is an unofficial educational fan project.

## Play online

After enabling GitHub Pages for this folder, open your published GitHub Pages address. Or double-click `index.html` locally to play in a desktop browser.

## How to play (no puzzle spoilers)

1. Choose **Start New Game**, then select Marc Spector, Steven Grant, or Jake Lockley.
2. Choose **Easy** or **Hard** difficulty.
3. Explore the New York rooftop, museum archive, temple entrance, and ritual chamber.
4. Use the on-screen buttons to investigate clues, speak to NPCs, collect artifacts, and move.
5. Solve three puzzles by reading the clues and choosing an answer.
6. During combat, select **Attack** or **Defend** to face the Cult Leader.
7. Your final decision influences the ending.

Inventory and status can be opened during exploration. The browser automatically saves progress in local browser storage when you enter an area. **Continue** resumes that saved progress on the same browser (provided its local data has not been cleared).

## Website files

- `index.html` — page layout
- `style.css` — responsive appearance
- `game.js` — gameplay and state management

## Publish on GitHub Pages

1. Upload these three files to the root of your GitHub repository, or put them in a `/docs` folder.
2. Open **Settings → Pages**.
3. Under **Build and deployment**, select **Deploy from a branch**.
4. Choose your main branch and `/ (root)` (or `/docs` if you used that folder), then **Save**.
5. Use the Pages URL shown by GitHub once publishing is complete.

## Technical clarification

The original hardware game runs on an STM32L476RG microcontroller and is written in **C and ARM Assembly** with USART2/PuTTY input and output. This is a **separate browser adaptation** written in HTML, CSS, and JavaScript, implementing the same core storyline, areas, puzzles, inventory, difficulty statistics, combat formula, character dialogue, and endings. GitHub Pages cannot directly run STM32 ARM assembly or STM32 HAL firmware. Keep the original STM32 source in the repository for coursework verification.

Version: `web-v1.0`. Suggested Git branch: `main`.
