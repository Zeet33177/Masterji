from pptx import Presentation
from pptx.util import Pt, Emu
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN
import copy, re
from lxml import etree

SRC  = "/Users/I578475/Desktop/handouts/masterji_demo.pptx"
DEST = "/Users/I578475/Desktop/Project26/unix-assignment/masterji_presentation.pptx"

prs = Presentation(SRC)

# ── helpers ────────────────────────────────────────────────────────────────────

def set_text(shape, text, font_size=None, bold=None, color=None):
    tf = shape.text_frame
    tf.clear()
    from pptx.util import Pt
    paras = text.split("\n")
    for pi, para_text in enumerate(paras):
        p = tf.paragraphs[0] if pi == 0 else tf.add_paragraph()
        run = p.add_run()
        run.text = para_text
        if font_size:
            run.font.size = Pt(font_size)
        if bold is not None:
            run.font.bold = bold
        if color:
            run.font.color.rgb = RGBColor(*color)

def set_text_rich(shape, blocks, default_size=14):
    """
    blocks = list of (text, bold, size, color_rgb_or_None)
    Each block is one paragraph.
    """
    tf = shape.text_frame
    tf.clear()
    tf.word_wrap = True
    for bi, (text, bold, size, color) in enumerate(blocks):
        p = tf.paragraphs[0] if bi == 0 else tf.add_paragraph()
        run = p.add_run()
        run.text = text
        run.font.bold = bold
        run.font.size = Pt(size if size else default_size)
        if color:
            run.font.color.rgb = RGBColor(*color)

# ── Slide 1 — Title slide (already correct, just update name/roll if needed) ──
# Leave slide 1 as-is (BITS template title slide)

# ── Slide 2 — Introduction ─────────────────────────────────────────────────────
s2 = prs.slides[1]
for shape in s2.shapes:
    if shape.name == "object 2":          # title
        set_text(shape, "Masterji", font_size=36, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.name == "TextBox 7":         # body
        set_text_rich(shape, [
            ("Masterji is a terminal-based Unix learning game built in C — designed to make learning Unix commands fun through gamification.", True, 15, None),
            ("", False, 8, None),
            ("It turns boring command-line lessons into:", False, 14, None),
            ("", False, 6, None),
            ("  •  A story — you are stranded in deep space, repair the ship to survive", False, 13, None),
            ("  •  Real challenges — every command you type actually runs on your system", False, 13, None),
            ("  •  Rewarded progress — earn XP, unlock chapters, watch the ship get repaired", False, 13, None),
            ("  •  AI-assisted learning — live hints from ARIA when you are stuck", False, 13, None),
            ("  •  Hands-on practice — 30+ Unix commands taught across 7 chapters", False, 13, None),
            ("", False, 8, None),
            ("Learn by doing. Not by reading.", True, 14, (0x5B, 0x2D, 0x8E)),
        ])

# ── Slide 3 — What Problem Is It Solving? ─────────────────────────────────────
s3 = prs.slides[2]
for shape in s3.shapes:
    if shape.name == "Title 1":
        set_text(shape, "What Problem Is It Solving?", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.name == "Text Placeholder 2":
        set_text_rich(shape, [
            ("Problem Statement", True, 15, None),
            ("Students learning Unix find traditional methods — man pages, slides, isolated drills — disengaging and forgettable. There is no motivation to keep practising.", False, 13, None),
            ("", False, 7, None),
            ("Masterji Solution", True, 15, None),
            ("A gamified terminal learning engine built in C that:", False, 13, None),
            ("  •  Wraps every Unix command inside a real story mission", False, 13, None),
            ("  •  Enforces learning by doing — wrong answers trigger AI hints, not just errors", False, 13, None),
            ("  •  Creates a real filesystem so every command produces meaningful output", False, 13, None),
            ("  •  Tracks progress with XP, chapters and a visual ship repair map", False, 13, None),
            ("  •  Requires zero setup — compile once, play anywhere in the terminal", False, 13, None),
        ])

# ── Slide 4 — How Masterji Works Internally ───────────────────────────────────
s4 = prs.slides[3]
for shape in s4.shapes:
    if "Title" in shape.name:
        set_text(shape, "How Masterji Works Internally", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.name == "Rectangle 1":
        set_text_rich(shape, [
            ("Masterji uses real POSIX system calls to execute every command the player types in a live shell environment.", False, 13, None),
            ("", False, 7, None),
            ("Workflow", True, 14, None),
            ("Player types command", False, 12, None),
            ("  ↓  fork() + execvp() spawns real process", False, 12, None),
            ("  ↓  Output printed to terminal", False, 12, None),
            ("  ↓  Engine checks answer / awards XP", False, 12, None),
            ("  ↓  Progress saved to ~/.masterji_progress", False, 12, None),
            ("  ↓  Next lesson loads", False, 12, None),
            ("", False, 7, None),
            ("Special Cases", True, 14, None),
            ("  •  cd  → chdir() in parent process (not forked)", False, 12, None),
            ("  •  pipes/redirects → handed to /bin/sh -c", False, 12, None),
            ("  •  Ctrl+C → SIGINT handler saves progress before exit", False, 12, None),
        ])

# ── Add new slides by duplicating slide 4's layout ────────────────────────────

def add_slide(prs, layout_index=1):
    layout = prs.slide_layouts[layout_index]
    return prs.slides.add_slide(layout)

# ── Slide 5 — Project Architecture ────────────────────────────────────────────
s5 = add_slide(prs, 1)
for shape in s5.placeholders:
    if shape.placeholder_format.idx == 0:
        set_text(shape, "Project Architecture", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.placeholder_format.idx == 1:
        set_text_rich(shape, [
            ("11 source files, ~1650 lines of C", True, 14, None),
            ("", False, 7, None),
            ("  aria.h         — central header: all types, macros, externs", False, 13, None),
            ("  main.c         — entry point, CLI routing (play / resume / status)", False, 13, None),
            ("  engine.c       — core game loop, fork/exec, lesson dispatcher", False, 13, None),
            ("  workspace.c    — creates real filesystem workspace on disk", False, 13, None),
            ("  ai.c           — Claude AI hint system via libcurl HTTP POST", False, 13, None),
            ("  progress.c     — save / load 3 integers to ~/.masterji_progress", False, 13, None),
            ("  ui.c           — typewriter effect, XP bar, ANSI colours", False, 13, None),
            ("  chapters/      — ch1.c to ch7.c, each chapter's lessons & puzzles", False, 13, None),
            ("", False, 7, None),
            ("Build:   gcc -Wall -o masterji *.c chapters/*.c -lcurl", True, 13, (0x5B, 0x2D, 0x8E)),
        ])

# ── Slide 6 — Core Data Structures ────────────────────────────────────────────
s6 = add_slide(prs, 1)
for shape in s6.placeholders:
    if shape.placeholder_format.idx == 0:
        set_text(shape, "Core Data Structures", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.placeholder_format.idx == 1:
        set_text_rich(shape, [
            ("Three structs power the entire game:", False, 14, None),
            ("", False, 7, None),
            ("Lesson  — one interactive step", True, 14, None),
            ("  dialogue[], accepted[], xp, hint, tip", False, 13, None),
            ("  custom_fn  →  function pointer for complex puzzles", False, 13, None),
            ("", False, 7, None),
            ("Level  — one full chapter", True, 14, None),
            ("  name, tagline, intro, Lesson* array, count", False, 13, None),
            ("", False, 7, None),
            ("Progress  — entire save state", True, 14, None),
            ("  int xp,  int level,  int lesson  (just 3 integers)", False, 13, None),
            ("", False, 7, None),
            ("The custom_fn function pointer is the key design decision — it lets any lesson be replaced by a full C function without changing the engine.", False, 13, (0x5B, 0x2D, 0x8E)),
        ])

# ── Slide 7 — Key Unix / Systems Concepts Used ────────────────────────────────
s7 = add_slide(prs, 1)
for shape in s7.placeholders:
    if shape.placeholder_format.idx == 0:
        set_text(shape, "Key Systems Programming Concepts", font_size=26, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.placeholder_format.idx == 1:
        set_text_rich(shape, [
            ("  •  fork() + execvp()     — every player command spawns a real child process", False, 13, None),
            ("  •  chdir()               — cd handled in parent process (forking would discard it)", False, 13, None),
            ("  •  SIGINT signal handler — Ctrl+C saves progress before exit", False, 13, None),
            ("  •  termios raw mode      — detects Tab keypress without Enter for skip-animation", False, 13, None),
            ("  •  select() non-blocking — checks keyboard input during typewriter animation", False, 13, None),
            ("  •  POSIX file I/O        — open(), read(), write(), close() for save system", False, 13, None),
            ("  •  stat() / access()     — checks if files/dirs exist before acting", False, 13, None),
            ("  •  mkdir() / unlink()    — creates and deletes real filesystem entries", False, 13, None),
            ("  •  libcurl HTTP POST     — sends JSON to Claude API, reads response", False, 13, None),
            ("  •  Function pointers     — custom_fn enables lesson polymorphism in C", False, 13, None),
            ("  •  ANSI escape codes     — colours, bold, cursor control in terminal", False, 13, None),
        ])

# ── Slide 8 — Chapter Breakdown ───────────────────────────────────────────────
s8 = add_slide(prs, 1)
for shape in s8.placeholders:
    if shape.placeholder_format.idx == 0:
        set_text(shape, "Chapter Breakdown", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.placeholder_format.idx == 1:
        set_text_rich(shape, [
            ("Ch 1 — Emergency Boot       pwd, ls, cat, hidden files             60 XP", False, 13, None),
            ("Ch 2 — The Manifest         rm, mv, cd, admin puzzle               90 XP", False, 13, None),
            ("Ch 3 — Life Support         grep, grep -i, wc -l, 10k-line log     60 XP", False, 13, None),
            ("Ch 4 — Sensor Array         grep flags, sort, uniq, diff, tee      60 XP", False, 13, None),
            ("Ch 5 — Processes            ps, df, du, stat, cut                  60 XP", False, 13, None),
            ("Ch 6 — Navigation Computer  vi editor — insert, save, search       75 XP", False, 13, None),
            ("Ch 7 — Engage Warp          paste, comm, chmod, pipelines          60 XP", False, 13, None),
            ("", False, 7, None),
            ("Total:  7 chapters   ·   30 lessons   ·   445 XP   ·   30+ Unix commands", True, 14, (0x5B, 0x2D, 0x8E)),
            ("", False, 7, None),
            ("Each chapter repairs one damaged section of the ship (XX1 → XX2 → XX3).", False, 13, None),
            ("Player sees the ship map update in real time as systems are restored.", False, 13, None),
        ])

# ── Slide 9 — AI Hint System ──────────────────────────────────────────────────
s9 = add_slide(prs, 1)
for shape in s9.placeholders:
    if shape.placeholder_format.idx == 0:
        set_text(shape, "AI Hint System (ai.c)", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.placeholder_format.idx == 1:
        set_text_rich(shape, [
            ("When the player types a wrong command, ARIA generates a live AI hint — without revealing the answer.", False, 14, None),
            ("", False, 7, None),
            ("How it works:", True, 14, None),
            ("  1.  Player types wrong command in demo mode", False, 13, None),
            ('  2.  aria_hint(bad_cmd, lesson_goal) is called', False, 13, None),
            ("  3.  libcurl sends HTTP POST to Claude Haiku API", False, 13, None),
            ('  4.  Payload: { "model": "claude-haiku-4-5", "max_tokens": 60, ... }', False, 12, None),
            ("  5.  Response parsed with strstr() to extract text field", False, 13, None),
            ("  6.  ARIA prints the hint in character", False, 13, None),
            ("", False, 7, None),
            ("Example:", True, 14, None),
            ("  Player types:   ls -la", False, 13, None),
            ('  Goal:           pwd', False, 13, None),
            ('  ARIA responds:  "That shows files — but I need to know your location first."', False, 13, (0x5B, 0x2D, 0x8E)),
            ("", False, 7, None),
            ("Timeout: 8 seconds. Falls back silently if API is unavailable.", False, 12, None),
        ])

# ── Slide 10 — Demo ───────────────────────────────────────────────────────────
s10 = add_slide(prs, 1)
for shape in s10.placeholders:
    if shape.placeholder_format.idx == 0:
        set_text(shape, "Live Demo", font_size=28, bold=True, color=(0x5B, 0x2D, 0x8E))
    if shape.placeholder_format.idx == 1:
        set_text_rich(shape, [
            ("Run the following commands live in terminal:", False, 14, None),
            ("", False, 7, None),
            ("  make                  →  compile all 11 source files", False, 13, None),
            ("  ./masterji            →  show usage screen", False, 13, None),
            ("  ./masterji play       →  start game, show splash + typewriter", False, 13, None),
            ("", False, 7, None),
            ("In-game demo points:", True, 14, None),
            ("  •  Type a wrong command  →  AI hint appears from ARIA", False, 13, None),
            ("  •  Complete lesson 4     →  use ls -a, find .aria_metadata, check Z33T", False, 13, None),
            ("  •  Press Ctrl+C          →  SIGINT saves progress gracefully", False, 13, None),
            ("  ./masterji resume     →  picks up exactly where you left off", False, 13, None),
            ("  ./masterji status     →  XP bar shown", False, 13, None),
            ("", False, 7, None),
            ("Code to show sir:  engine.c lines 37-65  (fork/exec)  |  aria.h line 35  (custom_fn)", True, 13, (0x5B, 0x2D, 0x8E)),
        ])

# ── save ──────────────────────────────────────────────────────────────────────
prs.save(DEST)
print(f"Saved: {DEST}")
print(f"Total slides: {len(prs.slides)}")
