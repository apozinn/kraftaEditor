# Krafta Editor 0.9.4 — Stability & Workflow Release

Krafta Editor 0.9.4 is a stability and workflow release for developers who want a
lightweight, native editor for everyday programming. It combines C++20 and native
widgets with practical editing, file-navigation and LSP features, without bundling
a heavyweight AI-agent runtime.

This release builds on 0.9.3.1 with editor improvements, safer resource lifetimes,
responsive search and stronger process handling. It is intended for lightweight
day-to-day development; it is not presented as a replacement for every full IDE or
large-project workflow.

## Highlights

- **In-editor search works reliably.** Find matches in the active document, inspect
  the match count, navigate between matches, and use case-sensitive, whole-word and
  regular-expression options. Search positions account for UTF-8 text.
- **More direct editing.** Toggle line comments for selected blocks with `Ctrl+/`,
  edit the current theme from the menu bar, and customize editor fonts reliably.
- **A more useful file workflow.** Toggle hidden files from the menu bar or Control
  Panel (they are now visible by default), reopen the last active file on startup,
  and keep the file tree sorted after file operations.
- **A steadier editor.** Unsaved changes are confirmed before closing tabs or
  workspaces; save failures keep the affected tab open. Split-editor close
  cancellation no longer leaves a partially closed layout.
- **Responsive project search.** Workspace search runs away from the UI thread and
  supports cancellation and clear error reporting.
- **Safer terminal and callback lifetimes.** PTY shutdown, child reaping, and
  asynchronous editor callbacks now follow explicit ownership and lifetime guards.

## Changes since 0.9.3.1

### Editing and navigation

- Selected text can be commented or uncommented as a block with `Ctrl+/`.
- A menu-bar command opens the active theme file for editing.
- Hidden files can be shown or hidden from both the menu bar and Control Panel.
  They are now enabled by default.
- The editor remembers and reopens the last active file at startup.
- Font customization is applied consistently across operating systems.
- The standard light theme now uses JetBrains Mono at 22 pt on Linux; the existing
  Windows and macOS font choices remain configured for their platforms.
- The file tree sorts entries after changes to a directory.
- The in-editor search panel now locates and highlights matches, supports previous
  and next navigation, reports the number of matches, and offers case, whole-word
  and regular-expression options. UTF-8 text uses Scintilla byte positions safely.

### Reliability and crash prevention

- Save operations report success or failure. A failed save does not silently clear
  the modified state or close the tab.
- Closing individual or multiple tabs prompts for unsaved changes and respects
  cancellation, including when a split editor is involved.
- LSP completion and terminal-exit callbacks use weak window references, avoiding
  callbacks into destroyed UI objects.
- Autocomplete and LSP controllers have explicit ownership; autocomplete event
  handlers are unbound during teardown.
- Workspace search runs on a worker thread, can be cancelled, reports exceptions,
  and joins its worker before the page is destroyed.
- PTY startup exits cleanly when changing to the requested working directory fails.
  Child-process waiting has a single owner, and shutdown coordinates the reader,
  waiter and file descriptor lifetimes.
- Directory traversal errors are reported instead of escaping as uncaught
  filesystem exceptions.
- File and directory dialogs use scoped ownership; the settings timer and
  multi-window close state are also tied to their owning frame.
- Invalid default-shortcut JSON has been corrected.
- The Unity-build symbol collision in the selection panel has been resolved.
- The existing FetchContent curl dependency was updated from **8.8.0** to
  **8.19.0**.

### Tests and translations

- Added three Unix PTY lifecycle regression tests: normal exit status, invalid
  working directory, and bounded child-process shutdown/reaping.
- Updated the Portuguese (Brazil) catalog and added translated messages for save
  and search feedback.

## Engineering metrics

| Area | Verifiable result |
| --- | --- |
| Regression coverage | **3** focused PTY lifecycle tests added |
| Search responsiveness | Workspace traversal moved off the UI thread; search supports cancellation |
| Build reliability | **1** Unity-build symbol-collision failure corrected |
| Dependency security | Existing curl dependency updated from **8.8.0** to **8.19.0**; **0** new third-party dependencies added |
| Performance/build speed | No comparable before-and-after timing benchmark was run; no percentage gain is claimed |
| Security assurance | Lifetime and process error paths were hardened; no quantitative security score or independent security certification is claimed |

The repository's current README documents approximate Linux Release-build reference
figures of **under 200 ms startup**, **about 60–70 MB idle RAM**, and an **approximately
11 MB executable**. These are project-level reference measurements, not a
0.9.4-versus-0.9.3.1 benchmark and may vary by platform and system.

## Project status

Krafta Editor is a native C++20 application for Linux, Windows and macOS. Linux and
Windows are marked stable by the project; macOS remains experimental. The editor
provides syntax highlighting for 20+ languages and LSP support for C/C++, Python,
and JavaScript/TypeScript. Its native UI and optional language servers make it a
practical choice for developers who prefer a focused editor without an always-on,
bundled AI-agent stack.

## Commits included

| Commit | Change |
| --- | --- |
| `0b514f0` | Comment or uncomment selected blocks with `Ctrl+/` |
| `4e10f12` | Add a menu command for editing the current theme |
| `72c4e0d` | Add menu-bar control for hidden-file visibility |
| `8c9a974` | Add hidden-file visibility control to the Control Panel |
| `fdc0dab` | Restore the last active file on startup |
| `1adbb28` | Fix cross-platform font customization |
| `b32009f` | Sort the file tree after path changes |
| `5d1c349` | Repair and extend in-editor search and highlighting |
| `26234bf` | Fix v1.0 stability issues |
| `23c3e67` | Fix Unity-build symbol collisions |
| `d23cf13` | Merge the stability fixes into `main` |

Full comparison: [0.9.3.1...0.9.4](https://github.com/apozinn/kraftaEditor/compare/0.9.3.1...0.9.4).
