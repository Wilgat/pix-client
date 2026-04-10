# pix-client

**pix-client** is a lightweight native GNOME desktop application that embeds a **WebKit2** web view, designed as a clean, dedicated wrapper for **Pixlr** — the popular online photo editor.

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
