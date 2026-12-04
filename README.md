MonkeyTyper
A fast-paced arcade typing game written in C++ using SFML (Simple and Fast Multimedia Library). Words spawn on the left side of the 
screen and drift horizontally across the arena—type and submit each word before it reaches the right edge to score points and preserve 
your health.

Features:

- Four Difficulty Presets (`GameConfig`): Configure word length ranges and movement speed multipliers from the Options menu before
  starting a round.
- Visual Proximity Warning (`WordManager`): Drifting words dynamically change color from white to salmon (`x ≥ 640`) and dark red
  (`x ≥ 1100`) as they get closer to the danger zone.
- Score, Health & Game Over Loop (`Game`): Tracks live score, remaining lives (starts with `3` health), and an elapsed speed counter,
  transitioning to a Game Over screen with audio feedback (`game_over.ogg`) and instant restart support.
- State-Driven UI (`Menu`, `GameConfig`): Smooth transitions between the main menu, difficulty selector, and active gameplay rendered
- at `1920×1080` (`60 FPS`).

Difficulty Modes:

Normal: default length (2–10 letters), speed multiplier `1.0x` 
Easy: 2–4 letters length, speed multiplier `1.0x` 
Medium: 3–5 letters length, speed multiplier `1.5x` 
Hard: 7–10 letters length, speed multiplier `1.5x` 

Controls:
Menu & Options
- `Up` / `Down` Arrows: Navigate menu items and difficulty presets
- `Enter`: Confirm selection
- `ESC`: Return to the main menu

In-Game:
- `A–Z` Keys: Type characters into the input box (automatically converted to lowercase)
- `Backspace`: Delete the last typed character
- `Enter`: Submit the typed word
- `R`: Restart immediately after Game Over
- `ESC`: Exit current game and return to the main menu

