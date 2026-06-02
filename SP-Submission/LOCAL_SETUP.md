# Masterji Local Setup and AI Configuration

This document explains how to download, build, run, and maintain Masterji on a local machine. It also explains how to replace the Anthropic-style setup with a fully local Ollama model.

## 1. What this project is

Masterji is a terminal-based Unix learning game written in C.

The player interacts with a real shell-like environment and solves command-line tasks inside a seeded workspace. The game stores progress on disk, creates a separate learning workspace in the user's home directory, and can optionally use AI for:

- short in-character hints when the player types a wrong command in demo lessons
- generating the quiz from the command history file
- giving short study advice after the quiz

The core game runs without AI. AI is optional.

## 2. Best platform to use

This is a POSIX-style C project. It uses headers and APIs such as:

- unistd.h
- signal handling
- fork and exec
- chdir
- termios
- libcurl

Because of that, the easiest platforms are:

- macOS
- Linux
- WSL on Windows

Native Windows Command Prompt or PowerShell without a Unix-like environment is not recommended.

## 3. What you need before building

You need the following tools installed:

- a C compiler such as gcc or clang
- make
- libcurl and its development headers
- a terminal that supports ANSI escape sequences

Optional:

- Ollama if you want fully local AI hints and quiz generation

## 4. Downloading the project

If you received a zip file:

1. Extract the zip.
2. Open a terminal.
3. Move into the extracted folder.

Example:

```bash
cd /path/to/unix-assignment
```

If you received the project through Git instead:

```bash
git clone <repository-url>
cd unix-assignment
```

## 5. Important repository facts

- The build output binary is `masterji`.
- The active runtime command flow is in `main.c`.
- The game creates a separate runtime workspace in `~/masterji_workspace`.
- Save progress is stored in `~/.masterji_progress`.
- AI logic lives in `ai.c`.
- The seeded learning files are created by `workspace.c`.
- Lesson and puzzle data live under `chapters/`.

## 6. Build instructions

From the project root, run:

```bash
make
```

If the build succeeds, you should get a file named `masterji` in the root directory.

### Optional install command

The Makefile also contains an install target:

```bash
sudo make install
```

That copies `masterji` to `/usr/local/bin/masterji`, so you can run the game from anywhere.

## 7. First run instructions

Run one of these commands from the project root:

```bash
./masterji play
./masterji resume
./masterji status
./masterji quiz
```

What they do:

- `./masterji play` starts from the beginning
- `./masterji resume` continues from saved progress
- `./masterji status` shows saved progress
- `./masterji quiz` starts the AI-generated quiz mode

## 8. Resetting the game state

The Makefile contains a reset target:

```bash
make reset
```

This removes:

- `~/masterji_workspace`
- `~/.masterji_progress`

Use this if you want a completely fresh run.

## 9. If the build fails

### macOS

First install the Apple command line tools if they are missing:

```bash
xcode-select --install
```

If your system cannot find curl headers or libcurl, install curl through Homebrew:

```bash
brew install curl
```

If needed, build with the Homebrew curl include and library paths:

```bash
make CFLAGS="-Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -I$(brew --prefix curl)/include" LIBS="-L$(brew --prefix curl)/lib -lcurl"
```

### Ubuntu or Debian

```bash
sudo apt update
sudo apt install build-essential libcurl4-openssl-dev make
```

Then build again:

```bash
make
```

### Fedora

```bash
sudo dnf install gcc make libcurl-devel
make
```

## 10. AI modes supported by the project

After the update in `ai.c`, the project supports three practical modes.

### Mode A: no AI at all

Do nothing. Leave AI-related environment variables unset.

Result:

- the base game still runs
- AI hints are skipped
- quiz generation will not work until AI is configured

### Mode B: Anthropic-compatible endpoint

If you have an Anthropic-compatible proxy already running, set:

```bash
export ANTHROPIC_API_KEY="your-key-here"
```

Optional override if your endpoint is not the default local proxy:

```bash
export ANTHROPIC_API_URL="http://localhost:6655/anthropic/v1/messages"
```

Default endpoint used by the project when `ANTHROPIC_API_URL` is not set:

```text
http://localhost:6655/anthropic/v1/messages
```

### Mode C: Ollama local model

This is the best mode if you want to run the AI locally with no cloud API dependency.

The project now supports Ollama directly through these variables:

```bash
export OLLAMA_MODEL="llama3.2:3b"
export OLLAMA_API_URL="http://127.0.0.1:11434/api/generate"
```

If `OLLAMA_MODEL` is set, Masterji tries Ollama first. If Ollama is unavailable and an Anthropic key is also present, the code falls back to the Anthropic-compatible path.

## 11. Detailed Ollama setup

This section is intentionally detailed so another person can set up the project on a clean local machine.

### Step 1: install Ollama

Official install options current as of 1 June 2026:

#### macOS

Option 1, installer script:

```bash
curl -fsSL https://ollama.com/install.sh | sh
```

Option 2, manual app install:

- download the `.dmg` from Ollama's download page
- install it like a normal macOS app

Note from the current Ollama download page: the direct macOS download requires macOS 14 Sonoma or later.

#### Linux

```bash
curl -fsSL https://ollama.com/install.sh | sh
```

### Step 2: verify the installation

```bash
ollama --version
```

If that prints a version, the CLI is installed.

### Step 3: start the Ollama server

In a separate terminal:

```bash
ollama serve
```

This normally starts the local API server on:

```text
http://127.0.0.1:11434
```

Keep that terminal open while you use AI-backed features.

### Step 4: pull a local model

Recommended lightweight model for this game:

```bash
ollama pull llama3.2:3b
```

This is a good default because the game mostly needs:

- short hints
- short study advice
- text-only quiz generation

If you want stronger output and your machine has more RAM, you can use a larger model, for example:

```bash
ollama pull qwen2.5:7b
```

### Step 5: configure the environment for this project

In the terminal where you will run Masterji:

```bash
export OLLAMA_MODEL="llama3.2:3b"
export OLLAMA_API_URL="http://127.0.0.1:11434/api/generate"
unset ANTHROPIC_API_KEY
```

Explanation:

- `OLLAMA_MODEL` tells Masterji which local model to call
- `OLLAMA_API_URL` points to Ollama's local generate endpoint
- `unset ANTHROPIC_API_KEY` prevents accidental cloud usage if you want fully local AI

### Step 6: smoke-test the local AI server before running the game

Run this manual check:

```bash
curl http://127.0.0.1:11434/api/generate -d '{
  "model": "llama3.2:3b",
  "prompt": "Reply in one short line: local AI is working.",
  "stream": false
}'
```

If the server is working, you should get JSON back with a `response` field.

### Step 7: run the project with local AI enabled

```bash
make
./masterji play
```

To test AI hints quickly:

1. Start chapter 1.
2. Intentionally type a wrong command when ARIA asks for a specific command.
3. If Ollama is reachable, ARIA should respond with a short in-character hint.

To test AI quiz generation:

```bash
./masterji quiz
```

If AI is configured correctly, the game should generate multiple-choice questions from `TEST_aria_history.txt`.

## 12. Making the Ollama configuration persistent

If you do not want to export the variables every time, add them to your shell profile.

### zsh

```bash
echo 'export OLLAMA_MODEL="llama3.2:3b"' >> ~/.zshrc
echo 'export OLLAMA_API_URL="http://127.0.0.1:11434/api/generate"' >> ~/.zshrc
source ~/.zshrc
```

### bash

```bash
echo 'export OLLAMA_MODEL="llama3.2:3b"' >> ~/.bashrc
echo 'export OLLAMA_API_URL="http://127.0.0.1:11434/api/generate"' >> ~/.bashrc
source ~/.bashrc
```

## 13. How the AI integration works internally

This is useful for maintainers and examiners.

- `ai.c` sends HTTP requests through libcurl
- short hint requests use a small token budget and short timeout
- quiz requests use a larger token budget because the prompt is long
- the updated code now escapes prompts dynamically instead of truncating long prompts into fixed-size buffers
- the code can parse either Anthropic-style `text` output or Ollama-style `response` output

## 14. Runtime files created outside the repository

When the game runs, it creates files outside the repo:

- `~/masterji_workspace` for the playable learning world
- `~/.masterji_progress` for saved XP and chapter progress

This means the repository stays mostly clean while the player's game world lives separately.

## 15. Known practical notes

- The project builds into `masterji` at the repo root.
- The root folder may also contain development-time binaries such as `a.out`, `d`, or `test` if they were created locally.
- The main game commands are `play`, `resume`, `status`, `quiz`, plus temporary debug entries already present in `main.c`.
- If AI is not configured, the main game still works. Only AI features are unavailable.

## 16. Troubleshooting checklist

If hints do not appear:

1. Confirm `OLLAMA_MODEL` is set or `ANTHROPIC_API_KEY` is set.
2. If using Ollama, make sure `ollama serve` is running.
3. Check that the model is actually installed with `ollama list`.
4. Confirm `OLLAMA_API_URL` is `http://127.0.0.1:11434/api/generate` unless you changed it.
5. Intentionally type a wrong command in a demo lesson to trigger the hint path.

If the quiz says API unavailable:

1. Confirm AI is configured.
2. Confirm the AI server responds to a manual curl request.
3. Make sure `TEST_aria_history.txt` exists in the repo root.

If you want a fully fresh state:

```bash
make reset
```

Then start again with:

```bash
./masterji play
```

## 17. One-command local AI recipe

If you want the shortest possible working recipe for local AI, use this sequence:

```bash
curl -fsSL https://ollama.com/install.sh | sh
ollama serve
```

In another terminal:

```bash
cd /path/to/unix-assignment
ollama pull llama3.2:3b
export OLLAMA_MODEL="llama3.2:3b"
export OLLAMA_API_URL="http://127.0.0.1:11434/api/generate"
make
./masterji play
```

That is the cleanest way to replace the old Anthropic-key-based workflow with a fully local model.
