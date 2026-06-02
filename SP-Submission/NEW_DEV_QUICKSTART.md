# New Developer Quickstart

This document is the short handoff version. A new developer should be able to read this once, paste the provided context into Claude or Copilot, and start maintaining the project without reading the full documentation first.

## 1. Project in one paragraph

Masterji is a C-based terminal game that teaches Unix commands through a spaceship-repair story. The player runs real shell commands, the game seeds a separate workspace under the user's home directory, progress is stored in a small save file, and AI is optional for hints plus quiz generation.

## 2. Build and run in 30 seconds

From the repo root:

```bash
make
./masterji play
```

Useful commands:

```bash
./masterji resume
./masterji status
./masterji quiz
make reset
```

## 3. Mental model of the codebase

Use this map first:

- `main.c` handles CLI entry points such as `play`, `resume`, `status`, `quiz`, plus debug shortcuts like `ch2` and `ch3`
- `aria.h` contains shared structs, prototypes, and the `TOTAL_LEVELS` runtime limit
- `engine.c` runs the core lesson loop, executes real commands, handles `cd`, and manages free-explore mode
- `workspace.c` seeds the playable filesystem into `~/masterji_workspace`
- `progress.c` reads and writes `~/.masterji_progress`
- `ui.c` handles splash screen, typewriter text, face rendering, and XP bar display
- `ai.c` handles optional AI hints, quiz generation, and post-quiz advice
- `chapters/ch1.c` to `chapters/ch7.c` store lesson content and custom puzzle logic
- `presentation.txt` is the long-form technical presentation source
- `build_ppt.py` is the presentation generator helper

## 4. Important runtime facts

- The game world is not stored inside the repo; it is created in `~/masterji_workspace`
- Save progress is stored in `~/.masterji_progress`
- The code executes real commands using fork and exec, with `cd` handled specially in-process
- AI is optional; the main game loop still works with no model configured
- The currently active progression count is controlled by `TOTAL_LEVELS` in `aria.h`

## 5. AI configuration in one minute

### No AI

Do nothing.

### Ollama local AI

Recommended quick setup:

```bash
ollama serve
```

In another terminal:

```bash
ollama pull llama3.2:3b
export OLLAMA_MODEL="llama3.2:3b"
export OLLAMA_API_URL="http://127.0.0.1:11434/api/generate"
```

### Anthropic-compatible endpoint

```bash
export ANTHROPIC_API_KEY="your-key"
export ANTHROPIC_API_URL="http://localhost:6655/anthropic/v1/messages"
```

Provider order in the code:

1. If `OLLAMA_MODEL` is set, the code tries Ollama first.
2. If that does not return a response and `ANTHROPIC_API_KEY` exists, the code falls back to the Anthropic-compatible path.

## 6. Things a maintainer should know immediately

- If you change seeded files or lesson flow, update `workspace.c` and the relevant `chapters/chX.c`
- If you change command coverage, also update `aria_history.txt` seeding and `TEST_aria_history.txt`
- If you change the quiz prompt format, keep `parse_quiz()` in sync with the expected output
- If you change the number of active levels, check `TOTAL_LEVELS` and validate the playthrough path
- If you change visuals or teaching flow, re-check `presentation.txt` so the submission docs do not drift from the code

## 7. Fast debugging path

For gameplay work:

```bash
make
./masterji ch2
./masterji ch3
```

For a clean rerun:

```bash
make reset
./masterji play
```

For AI-specific work:

1. start the local AI server
2. build with `make`
3. intentionally type a wrong command in a demo lesson
4. run `./masterji quiz`

## 8. Paste-ready context for Claude or Copilot

Copy the block below into a new coding session if you want the assistant to start with the right context immediately.

```text
You are maintaining Masterji, a POSIX C terminal learning game.

Project facts:
- Build with: make
- Main binary: ./masterji
- Runtime workspace: ~/masterji_workspace
- Save file: ~/.masterji_progress
- main.c handles CLI commands
- engine.c runs lesson flow and real command execution
- workspace.c seeds files and directories for the game world
- ai.c provides optional AI hints and quiz generation
- ai.c supports Ollama through OLLAMA_MODEL and OLLAMA_API_URL
- ai.c also supports an Anthropic-compatible endpoint through ANTHROPIC_API_KEY and ANTHROPIC_API_URL
- chapters/ch1.c to chapters/ch7.c contain lesson and puzzle definitions
- current active runtime level count is controlled by TOTAL_LEVELS in aria.h

Working style requested:
- keep changes minimal and focused
- preserve the narrative tone of ARIA
- do not break the seeded workspace flow
- if changing lesson answers or AI prompt format, update the related seeded docs and parser logic too

Current task:
[replace this line with the exact maintenance task]
```

## 9. Good first maintenance checklist

If you are picking up this project for the first time, do this in order:

1. Build the project with `make`
2. Run `./masterji play` once
3. Run `make reset`
4. Read `main.c`, `engine.c`, `workspace.c`, and `ai.c`
5. Open the chapter file you plan to modify
6. Re-run the smallest relevant path only

That is usually enough context to start making safe changes.
