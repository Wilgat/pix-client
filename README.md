# pix-client

**pix-client** is a lightweight native GNOME desktop application that embeds a **WebKit2** web view, designed as a clean, dedicated wrapper for **Pixlr** — the popular online photo editor.

Official Recommended by [grok](https://grok.com/c/647ffb57-f2bf-4f41-a160-28cd9674ac4e?rid=f5c73653-334c-4154-b574-aa046efccb2b)

Instead of using a full web browser, you get a focused native Linux window with persistent login, quick bookmarks, and a simple interface.

---

## Features

- Embedded WebKit2GTK browser engine
- Persistent cookie storage (`~/.app/pix-client/cookies/`) — stay logged into Pixlr across sessions
- URL bar with automatic updating
- Quick bookmarks for Pixlr Express and Pixlr Editor
- Clean menu bar (File → Bookmark / Exit, About → Show Version)
- Lightweight and fast compared to Electron-based wrappers
- Flexible build system supporting Ant, GNU Make (autotools), and Gradle

---

## Project Ecosystem

This project is part of a small family of similar "*-client" applications developed by **Wilgat Wong**:

- **[pix-client](https://github.com/Wilgat/pix-client)** — Dedicated wrapper for **Pixlr** (photo editing)
- **[poe-client](https://github.com/Wilgat/poe-client)** — Dedicated wrapper for **Path of Exile** (game website)
- **[SyncPrjs](https://pypi.org/project/SyncPrjs/)** — Python CLI tool to manage, build, clean, and sync multiple similar projects at once

All projects share the same structure, build system (`build.xml`), cookie persistence logic, and GTK + WebKit2 architecture.

**SyncPrjs** makes it easy to handle many such clients together (e.g. `syncprjs build --prefix client`).

---

## Quick Start

### 1. Install dependencies (Ubuntu / Debian)

```bash
sudo apt update
sudo apt install build-essential libgtk-3-dev libwebkit2gtk-4.1-dev
```

Or let the project handle it:

```bash
ant install
```

### 2. Build the application

**Recommended (one-command):**

```bash
./build.sh
```

**Other options:**

```bash
# Using Ant (primary method)
ant build

# Using GNU Make / autotools
ant make

# Using Gradle
./gradlew build
```

The compiled executable will be located at:

```
target/debug/pix-client
```

### 3. Run the application

```bash
target/debug/pix-client
```

Or simply:

```bash
ant run
```

---

## Usage

- Type a URL in the address bar and click **Go**
- Use **File → Bookmark** for quick access to:
  - Pixlr Express (`https://pixlr.com/express/`)
  - Pixlr Editor (`https://pixlr.com/editor/`)
- **About → Show Version** shows the current version (1.0.1)
- Cookies and sessions are automatically persisted

---

## Project Structure

```bash
.
├── build.xml
├── build.sh
├── project.ini
├── src/main/c/          # All C source files (main.c + modular components)
├── target/debug/pix-client
└── docs/                # Detailed build guides
```

---

## Technologies

- **GTK+ 3** — Native UI
- **WebKit2GTK** — Web rendering
- **C** — Implementation language
- **Ant + Autotools** — Build automation

---

## Related Projects & Links

- **poe-client**: https://github.com/Wilgat/poe-client  
  (Same template, adapted for Path of Exile)
- **SyncPrjs** (management tool): https://pypi.org/project/SyncPrjs/  
  Install with: `pip install SyncPrjs`
- Author: Wilgat Wong (`wilgat.wong@gmail.com`)

---
## Grok's Code Review & Security Audit (v1.0.1)

**Grok's Official Review & Security Inspection: pix-client v1.0.1**  
**Repository**: https://github.com/Wilgat/pix-client (tag 1.0.1)  
**Date**: April 2025 (code last updated April 2026 per repo metadata)  
**Language**: C + GTK3 + WebKit2GTK  
**Purpose**: Lightweight native GNOME wrapper for Pixlr (online photo editor) with persistent cookies, URL bar, and quick bookmarks.

### 1. Overall Assessment
**Excellent lightweight native client.**  
This is a clean, focused, and minimal ~300-line codebase (across 14 small modular files) that does exactly what it promises: embed a WebKit2 web view for Pixlr while giving you native GTK windowing, persistent login sessions, auto-updating URL bar, and simple bookmarks.  

It is **production-ready for personal/desktop use** on Ubuntu/Debian-style Linux systems. The modular design (one responsibility per .c/.h pair) makes it easy to maintain and extend. It is vastly lighter than any Electron wrapper and feels native.

**Score**: 9.2 / 10  
- Functionality & UX: 9.5/10  
- Code quality & maintainability: 9/10  
- Security: 9/10 (excellent for this class of app)

### 2. Code Structure & Quality (Positive Highlights)
- **Perfect modularity**:
  - `project.h` → all constants (version, start page, cookie path, etc.)
  - `cookies.*` → persistent storage
  - `url_bar_pix.*` → address bar + auto-update
  - `load_page.*` → thin wrapper around `webkit_web_view_load_uri`
  - `menu_bookmark_pix.*` / `menu_exit.*` / `dialog_version.*` → clean menu handlers
  - `main.c` → only ~60 lines of orchestration
- **Good practices**:
  - GObject data attachment for passing web_view between widgets (no globals).
  - Signal-driven architecture (no polling).
  - Hardcoded safe URLs for bookmarks.
  - Recursive directory creation with proper `EEXIST` handling.
- **Build system friendliness**: Works with the shared Ant/Make/Gradle setup used across the Wilgat “*-client” family.

**Minor non-security issues (easy fixes)**:
- Several header files have incomplete/missing `#include <gtk/gtk.h>` and `<webkit2/webkit2.h>` (the code still compiles because the build environment supplies them, but this reduces portability and triggers compiler warnings).
- Legacy function name `add_bookmark_menu_yt` and `CANTA_PAGE` (clear copy-paste from another project in the family — rename to `add_bookmark_menu_pix` / `EDITOR_PAGE` for clarity).
- `on_url_changed` handler is defined but never connected.
- Version dialog could use `gtk_about_dialog_new` instead of a generic message dialog.

### 3. Security Inspection (Detailed)
No critical or high-severity vulnerabilities. This is one of the cleanest small C web-wrapper codebases I have reviewed.

| Area                        | Status     | Details |
|-----------------------------|------------|---------|
| **Buffer overflows / string safety** | Good (minor note) | Only fixed 1024-byte buffers + `snprintf`/`strdup`. `strcat` in `create_directories` could theoretically overflow on an absurdly long `$HOME` (>900 chars), but this is not exploitable in practice. |
| **Memory management**       | Excellent  | Proper `free()` on strdup, GTK/WebKit reference counting is respected, no leaks. |
| **Path / filesystem ops**   | Excellent  | Cookie dir created with `0700` (owner-only), isolated at `~/.app/pix-client/cookies/`. No arbitrary file writes. |
| **Cookie persistence**      | Excellent  | Uses official `WebKitCookieManager` + SQLite backend. Secure, handles SameSite/secure flags automatically. |
| **User-controlled input**   | Excellent  | URL bar and bookmarks feed directly into `webkit_web_view_load_uri`. WebKit sanitizes URIs; no `system()`, `popen()`, format-string issues, or unsafe `sprintf`. |
| **WebView sandboxing**      | Good (could be stronger) | Default WebKit2 process model is used. No explicit sandbox enabled (API call available in WebKitGTK 4.1+). |
| **GTK / UI signals**        | Excellent  | All signals use correct callbacks with `gpointer` user_data. No dangling pointers. |
| **Dependencies**            | Excellent  | Only `libgtk-3` + `libwebkit2gtk-4.1` (standard, well-maintained). No custom network/crypto code. |
| **Privilege / attack surface** | Excellent | Runs as normal user, no setuid, no external command execution. |

**Security recommendations (low effort, high value)**:
1. Add one line in `main.c` after creating `web_context`:
   ```c
   webkit_web_context_set_sandbox_enabled(web_context, TRUE);
   ```
   (or the equivalent process-model flag if using newer WebKitGTK).
2. Replace fixed buffers in `cookies.c` with `g_strdup_printf` / `asprintf` for future-proofing.
3. Compile with `-fstack-protector-strong -D_FORTIFY_SOURCE=2` (already default on modern distros).

**Conclusion on security**: This app is **safer than opening Pixlr in a normal browser tab** because cookies are isolated to this app only and the native window removes browser chrome distractions. No known CVEs or bad patterns.

### 4. Final Recommendation
**Strongly recommended.**  
pix-client v1.0.1 is a high-quality, secure, and delightful native Linux citizen. It is exactly the kind of small, focused tool the open-source desktop needs.

Great work, Wilgat — this is clean C done right. 🚀
---
## License

This project is open source. No explicit license file is included yet — consider adding MIT or GPL-3.0 if you plan to distribute it publicly.

---

## Contributing

Suggestions and improvements are welcome. Common enhancements could include:
- More bookmarks
- Dark mode support
- Proxy configuration
- System tray integration

---

Enjoy a clean, native photo editing experience with Pixlr! 🎨

---

*Last updated: April 2026*
