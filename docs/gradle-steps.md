# Building pix-client Using Gradle

This guide explains how to build **pix-client** using **Gradle**, even though the project is written in C.

Gradle is not the primary build tool for this project (Ant is), but it is supported via a custom `build.gradle` that wraps the native compilation and autotools process.

---

## 1. Install Gradle (via SDKMAN - Recommended)

```bash
curl -fsSL https://get.sdkman.io | bash
source "$HOME/.sdkman/bin/sdkman-init.sh"

sdk install java 21-temurin      # Gradle works well with Java 17 or 21
sdk install gradle 8.13          # Or latest stable version
```

Verify installation:

```bash
gradle --version
java -version
```

---

## 2. Project Structure

The expected structure is:

```bash
pix-client/
├── build.gradle
├── project.ini
├── build.sh
├── src/
│   └── main/
│       └── c/
│           ├── main.c
│           ├── cookies.c
│           ├── cookies.h
│           ├── url_bar_pix.c
│           ├── url_bar_pix.h
│           ├── menu_bookmark_pix.c
│           ├── menu_bookmark_pix.h
│           ├── dialog_version.c
│           ├── dialog_version.h
│           ├── load_page.c
│           ├── load_page.h
│           ├── menu_exit.c
│           ├── menu_exit.h
│           └── project.h
├── target/
│   └── debug/
│       └── pix-client
└── docs/
```

---

## 3. Create / Update `project.ini`

Make sure `project.ini` exists in the root with at least these settings:

```ini
PRJ=pix-client
SRC=src
BUILD=target
VERSION=1.0
AUTHOR=july.wong@gmail.com
REQUIRED_PACKAGES=build-essential libgtk-3-dev libwebkit2gtk-4.1-dev
AVOIDED_PACKAGES=
LIB_VERSIONS=gtk+-3.0 webkit2gtk-4.1
```

---

## 4. Gradle Tasks Overview

The `build.gradle` file provides the following main tasks:

| Task                  | Description                                      |
|-----------------------|--------------------------------------------------|
| `gradle build`        | Install dependencies + generate files + build    |
| `gradle make`         | Run full autotools build (`autoreconf` + `make`) |
| `gradle run`          | Build (if needed) and launch the application     |
| `gradle clean`        | Clean all generated files and build artifacts    |
| `gradle listSources`  | List all C source files                          |
| `gradle installDependencies` | Install system packages                   |

---

## 5. Build the Application

### Recommended commands:

```bash
# First time only - install system dependencies
gradle installDependencies

# Build using Gradle
gradle build

# Or directly run the make-style build
gradle make

# Run the application
gradle run
```

After a successful build, the executable will be located at:

```
target/debug/pix-client
```

You can also run it directly:

```bash
target/debug/pix-client
```

---

## 6. Using the Gradle Wrapper (Recommended for Sharing)

If you want to avoid installing Gradle globally, use the wrapper:

```bash
# Generate wrapper (one-time)
gradle wrapper

# Then use:
./gradlew build
./gradlew run
./gradlew clean
```

---

## 7. Cleaning the Project

```bash
gradle clean
```

This removes:
- All generated autotools files (`configure`, `Makefile`, etc.)
- Build artifacts
- The `target/` directory

---

## Important Notes

- The full `pix-client` contains many modular files (URL bar, bookmark menu, version dialog, etc.). The Gradle script is designed to pick up all `*.c` files in `src/main/c/`.
- Persistent cookie storage is located at `~/.app/pix-client/cookies/`.
- Gradle is useful if you work in a mixed Java + native environment or prefer its dependency management and caching features.

---

## Recommendation

While Gradle support exists, for this particular project we recommend using:

- **`ant build`** — Most complete and actively maintained method
- **`./build.sh`** — Fastest for quick iterations

Use Gradle when you need its advanced features or are integrating this project into a larger multi-language build pipeline.

---

## See Also

- `docs/build-methods.md` — Comparison of all build methods
- `docs/ant-steps.md` — Primary Ant build guide (recommended)
- `docs/basic-steps.md` — Simple setup
- `docs/gnu-make-steps.md` — Autotools guide

Happy building with **pix-client**! 🎨
