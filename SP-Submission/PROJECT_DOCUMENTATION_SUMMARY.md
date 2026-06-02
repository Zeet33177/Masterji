# System Programming Submission Summary

This folder is prepared as the final submission package for the System Programming assignment.

It contains the project presentation along with the complete supporting documentation requested for evaluation, including:

- project overview
- capabilities and functionalities
- prompts used during development
- implementation and use of AI in the project
- setup and execution documentation

## Project Title

Masterji: A Terminal-Based Unix Learning Game

## Project Overview

Masterji is a C-based terminal game designed to help students learn Unix commands through an interactive story-driven experience. The player takes the role of a repair operator on a damaged spaceship and learns commands by solving mission-based challenges inside a simulated recovery narrative.

The project is designed so that learning happens through action rather than passive reading. Instead of showing a menu or fake commands, the player uses real Unix-style commands such as `pwd`, `ls`, `cat`, `rm`, `mv`, `cd`, `wc`, and `grep` as part of the gameplay.

## Main Capabilities and Functionalities

The project includes the following core capabilities:

1. Story-based Unix learning through a chapter-wise mission structure.
2. Real command usage instead of menu-driven interaction.
3. Progressive skill-building from basic navigation to log analysis and command pipelines.
4. Puzzle-based learning where commands are used to repair ship systems.
5. Persistent progress tracking so the player can resume later.
6. A growing command history/reference file inside the game world.
7. A quiz mode that evaluates command understanding.
8. A presentation-ready architecture with separated modules for UI, engine, workspace logic, progress, AI, and chapter content.

## Functional Features Included in the Project

- Chapter 1 introduces navigation and file discovery through `pwd`, `ls`, hidden files, and `cat`.
- Chapter 2 focuses on file inspection, deletion, renaming, and directory movement.
- Chapter 3 teaches log handling using `wc -l`, `grep`, and case-insensitive searching.
- The game uses a themed ship map and narrative progression to show repair status.
- The system stores save progress so the user can continue from where they left off.
- The quiz feature uses the full command history reference to generate assessment questions.
- The project supports command-based testing shortcuts for faster development iteration.

## AI Implementation and Use in the Project

AI was used in two ways in this project:

### 1. AI-assisted development

Generative AI tools were used during the design and implementation process to iteratively shape:

- chapter flow
- narrative structure
- game mechanics
- documentation
- prompt engineering for hint generation and quiz generation

The reconstructed development prompts used during the build process are documented separately in `PROMPT_HISTORY.md`.

### 2. AI inside the project itself

The project also includes optional AI functionality inside the application:

- short in-character hints when the player enters an incorrect command
- AI-generated quiz questions based on the command history
- short weak-spot review or advice after quiz performance

The project was originally designed around a Claude-compatible API flow and was later documented for local-model replacement using Ollama.

## Files Included in This Submission Folder

- `presentation.pptx` : Project presentation
- `LOCAL_SETUP.md` : Detailed setup and execution guide
- `PROMPT_HISTORY.md` : Prompt history used to develop the project
- `NEW_DEV_QUICKSTART.md` : Quick context and maintenance handoff guide
- `PROJECT_DOCUMENTATION_SUMMARY.md` : This summary file
- `index.txt` : File index for the submission package

## Notes for Evaluation

This submission folder is intentionally documentation-focused. It is prepared so that the evaluator can directly access the presentation and all written project documentation without needing to navigate the full source repository.

The included documents together cover:

- what the project does
- how it works
- what commands and features it supports
- how AI was used and integrated
- what prompts were used during development

This keeps the submission compact while still satisfying the documentation requirements of the assignment.
