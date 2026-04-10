# Build Methods for pix-client

The **pix-client** project supports multiple build methods to suit different developer preferences and workflows. 

You can build the application using:
- **Direct GCC compilation** (quick & simple)
- **GNU Make** (via autotools)
- **Apache Ant** (primary and most feature-rich method)
- **Gradle**

Below is a comparison of all available build approaches.

---

## 1. Direct Compilation (Simplest)

This method compiles the source files directly with `gcc` without any build tool.

**Command:**

```bash
# Using the simple build script (recommended)
./build.sh

# Or manually:
gcc -std=c11 \
    src/main/c/*.c \
    -o target/debug/pix-client \
    `pkg-config --cflags --libs gtk+-3.0 webkit2gtk-4.1` \
    -I src/main/c
```

**Advantages:**
- Very fast and straightforward
- No additional tools required
- Good for quick testing

**Disadvantages:**
- No automated dependency installation
- No cleaning or packaging features

---

## 2. GNU Make (Autotools)

This method uses `autoreconf`, `./configure`, and `make`.

**Commands:**

```bash
ant make          # Let Ant generate the autotools files and run make
# or manually:
autoreconf --install
./configure
make
```

**Advantages:**
- Standard for many C/GNOME projects
- Produces proper `Makefile` with dependency tracking
- Good portability

**Disadvantages:**
- More steps and generated files
- Slower for small changes compared to direct compilation

---

## 3. Apache Ant (Recommended)

Ant is the **primary build system** for this project, configured via `build.xml`.

**Common Commands:**

| Command               | Description                                      |
|-----------------------|--------------------------------------------------|
| `ant install`         | Install system dependencies (GTK, WebKit2GTK)   |
| `ant build`           | Clean + compile + move binary (most used)       |
| `ant compile`         | Direct GCC compilation via Ant                  |
| `ant make`            | Generate autotools files and run `make`         |
| `ant run`             | Build (if needed) and launch the application    |
| `ant clean`           | Remove all generated files and artifacts        |
| `ant deb`             | Create a basic Debian `.deb` package            |

**Advantages:**
- Rich feature set (package installation, cleaning, deb packaging, etc.)
- Centralized configuration in `build.xml`
- Consistent behavior across all targets
- Best integration with the project structure

---

## 4. Gradle

Gradle provides modern build automation using a `build.gradle` file.

**Commands:**

```bash
./gradlew build     # Using the Gradle wrapper (recommended)
# or
gradle build
```

**Advantages:**
- Powerful dependency management
- Good for larger or multi-language projects
- Incremental builds and caching

**Disadvantages:**
- Heavier setup for pure C projects
- Less commonly used for GTK/C applications

---

## Recommended Workflow

For most users, we recommend the following:

```bash
# 1. First time setup
ant install

# 2. Normal development
ant build          # or simply: ./build.sh
ant run
```

**Quick cheat sheet:**

- Fastest iteration → `./build.sh`
- Full control & features → `ant build` + `ant run`
- Standard autotools → `ant make`
- Modern build tool → `./gradlew build`

---

## Summary Table

| Method              | Speed | Ease of Use | Features          | Best For                  |
|---------------------|-------|-------------|-------------------|---------------------------|
| Direct GCC          | ★★★★★ | ★★★★★       | Basic             | Quick testing             |
| GNU Make            | ★★★★  | ★★★★        | Good              | Traditional C projects    |
| **Apache Ant**      | ★★★★  | ★★★★★       | Excellent         | **Recommended**           |
| Gradle              | ★★★   | ★★★         | Very Good         | Larger/multi-lang projects|

---

## Conclusion

**pix-client** is designed with flexibility in mind. While **Apache Ant** (`ant build`) is the most complete and recommended method, you can choose any approach that fits your workflow.

For managing multiple similar projects (e.g. `pix-client`, `poe-client`, etc.), consider using **[SyncPrjs](https://pypi.org/project/SyncPrjs/)**:

```bash
pip install SyncPrjs
syncprjs build --prefix client
```

See also:
- `docs/ant-steps.md` — Detailed Ant guide
- `docs/basic-steps.md` — Simple setup instructions
- `docs/gnu-make-steps.md` — Autotools focused guide

Happy building! 🎨
