# Building pix-client with Apache Ant

This guide explains how to build the **pix-client** GNOME application using **Apache Ant** as the primary build tool.

The project uses a modular C structure with GTK3 + WebKit2GTK to provide a lightweight native desktop wrapper for Pixlr.

---

## Prerequisites

### 1. Install SDKMAN, Java, and Ant (recommended)

```bash
curl -fsSL https://get.sdkman.io | bash
source "$HOME/.sdkman/bin/sdkman-init.sh"

# Install latest stable versions (as of April 2026)
sdk install java 21-temurin          # or 17/24 — Ant works with Java 8+
sdk install ant 1.10.16
```

### 2. Verify installation

```bash
ant -version
java -version
```

You should see **Ant 1.10.16** (or newer) and a compatible Java version.

### 3. Install system dependencies

You can do this manually or let Ant handle it:

```bash
sudo apt update
sudo apt install build-essential libgtk-3-dev libwebkit2gtk-4.1-dev
```

---

## Project Structure

Your current project follows this layout:

```bash
pix-client/
├── build.xml
├── build.sh
├── project.ini
├── src/
│   └── main/
│       └── c/
│           ├── cookies.c
│           ├── cookies.h
│           ├── dialog_version.c
│           ├── dialog_version.h
│           ├── load_page.c
│           ├── load_page.h
│           ├── main.c
│           ├── menu_bookmark_pix.c
│           ├── menu_bookmark_pix.h
│           ├── menu_exit.c
│           ├── menu_exit.h
│           ├── project.h
│           ├── url_bar_pix.c
│           └── url_bar_pix.h
├── target/
│   └── debug/
│       └── pix-client
└── docs/
```

---

## Key Files Explained

- **`project.h`** — Central configuration (project name, version, start page, cookie path, etc.)
- **`main.c`** — Application entry point (creates window, menu bar, URL bar, web view, and connects signals)
- **`cookies.c / cookies.h`** — Handles persistent cookie storage in `~/.app/pix-client/cookies/`
- **`url_bar_pix.c / .h`** — URL entry with "Go" button and automatic URL updating
- **`menu_bookmark_pix.c / .h`** — Bookmark menu for quick access to Pixlr Express and Editor
- **`build.xml`** — The main Ant build script (defines targets like `build`, `clean`, `run`, `install`, etc.)

---

## Common Ant Targets

Open a terminal in the project root and run:

| Command              | Description |
|----------------------|-----------|
| `ant install`        | Install required system packages (GTK, WebKit2GTK, etc.) |
| `ant build`          | Clean + compile + move binary to `target/debug/pix-client` (recommended) |
| `ant compile`        | Direct GCC compilation (bypasses autotools) |
| `ant make`           | Generate autotools files + `./configure` + `make` |
| `ant run`            | Build (if needed) and launch the application |
| `ant clean`          | Remove all generated files and build artifacts |
| `ant deb`            | (Experimental) Create a basic `.deb` package |

**Most used commands:**

```bash
ant install    # First time only
ant build
ant run
```

---

## Step-by-Step Build Process

1. **Clone or navigate to the project**

   ```bash
   cd ~/projects/c/gnome/pix-client
   ```

2. **Install dependencies**

   ```bash
   ant install
   ```

3. **Build the application**

   ```bash
   ant build
   ```

   The executable will be placed at `target/debug/pix-client`.

4. **Run the application**

   ```bash
   ant run
   ```

   or directly:

   ```bash
   target/debug/pix-client
   ```

5. **Clean the project** (if you want to rebuild from scratch)

   ```bash
   ant clean
   ```

---

## Notes & Tips

- The `build` target first cleans, then uses the direct `compile` + `move` approach (simpler and more reliable for this project than full autotools).
- Persistent cookies are stored in `~/.app/pix-client/cookies/cookies.sqlite` so you stay logged into Pixlr.
- The application includes a URL bar, bookmark menu (Pixlr Express / Editor), Exit, and Version dialog.
- For managing multiple similar projects (`pix-client`, `poe-client`, etc.), consider installing **SyncPrjs**:

  ```bash
  pip install SyncPrjs
  ```

  Then you can run commands like `syncprjs build --prefix client`.

---

## Troubleshooting

- **Missing libraries**: Run `ant install` again or install `libwebkit2gtk-4.1-dev` manually.
- **Build fails on pkg-config**: Ensure `pkg-config --cflags --libs gtk+-3.0 webkit2gtk-4.1` works.
- **Permission issues**: Use `sudo` only when needed (mainly during `install`).
- **Java/Ant version problems**: Use Java 17 or 21 with Ant 1.10.16.

---

This guide is kept in sync with the actual `build.xml`, source files, and project structure you are currently using.

For other build methods, see:
- `docs/basic-steps.md`
- `docs/gnu-make-steps.md`
- `docs/gradle-steps.md`
- `docs/build-methods.md`

Enjoy building and using **pix-client**! 🎨
