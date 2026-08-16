# Morse Code Asteroids

**CS 3505 – A9: An Educational App**
Team "Good With Whatever": Leo Plute, Juno Crison, Austin January, Duc La, Alex Falk

A Qt/C++ desktop application that teaches Morse code through two modes:

- **Practice mode** – steps through the alphabet one letter at a time, showing (optionally hiding) the Morse pattern and checking the user's input before advancing.
- **Test mode** – an "Asteroids"-style arcade challenge across three difficulty tiers. Letters fall from the top of the screen as asteroids, and the player must key the correct Morse code (via the spacebar, timed for dots/dashes, or on-screen buttons) before each asteroid reaches the ground.

The falling-asteroid gameplay is rendered with a live [Box2D](https://box2d.org/) physics simulation synced to `QGraphicsView` sprites, while the Morse input, practice logic, and test/scoring logic are each handled by their own Qt model class (`MorseModel`, `PracticeModeModel`, `TestModeModel`) communicating with the `MainWindow` view via Qt's signal/slot system.

Video demo of the final submission:
https://drive.google.com/file/d/1Bo96DyF0VWW0raQk2NE4fCtJGjJnX1vG/view?usp=sharing

## Team & Process

This was a team project built by a group of 5. We met multiple times a week to plan and review progress, and diagrammed the class structure and signal/slot flow between the view (`MainWindow`), the models (`MorseModel`, `PracticeModeModel`, `TestModeModel`), and the game view (`AsteroidsView`) before writing any code, which shaped the MVC-style architecture the codebase follows.

## Project Structure

- `mainwindow.*`, `mainwindow.ui` – main view/controller; manages the stacked screens (welcome, practice, test, game over, victory, history) and routes signals between models.
- `morsemodel.*` – handles spacebar-timed dot/dash input.
- `practicemodemodel.*` – backend logic for practice mode.
- `testmodemodel.*` – backend logic for test mode, difficulty tiers, and scoring.
- `asteroidsview.*` – `QGraphicsView` subclass driving the Box2D world and falling-asteroid/laser visuals.
- `Box2D/` – vendored Box2D physics engine used for the asteroid game simulation.
- `images/` – sprites, UI art, and Morse code reference material.

## Building

Requires Qt 6 (Widgets) and a C++17 compiler.

```
make          # runs qmake and builds the app into build/
make run      # builds and launches the app
make clean    # removes build artifacts
```

Alternatively, open `MorseCodeEdApp.pro` directly in Qt Creator and build from there.
