# Contributing to Data Structures in C

Thank you for your interest in contributing! Whether you are fixing a bug, adding edge-case tests, or implementing a new data structure, your help is welcome.

## Project Architecture

This repository is organized into self-contained C modules. Please follow the existing layout when adding or modifying code:

- **`inc/`** — Public header files (`.h`) exposed to library consumers.
- **`lib/`** — Compiled static libraries (`.a`), generated automatically via `make`.
- **`<module>/`** — Each data structure lives in its own directory (e.g., `stack/`, `bst/`, `graph/`) containing:
  - Source implementation files (`.c`)
  - Test programs and sample problem executables
  - A module-specific `README.md` documenting the public API
  - A `test/` subdirectory if the test executable reads input from `stdin`

## Getting Started

1. **Fork the repository** on GitHub, then clone your fork locally (replace `<your-username>` with your GitHub username):
   ```bash
   git clone https://github.com/<your-username>/datastructures.git
   cd datastructures
   ```
2. **Add the original repository as `upstream`** to keep your fork synced with future updates:
   ```bash
   git remote add upstream https://github.com/rajasaladi/datastructures.git
   ```
3. **Build everything** from the root directory to verify your environment (`gcc` and `make` required):
   ```bash
   make
   ```
4. **Create a new branch** for your changes:
   ```bash
   git checkout -b feature/your-feature-name
   ```

## Coding & Contribution Guidelines

- **Follow C standards & clean memory management:** Ensure all dynamically allocated memory is properly freed. If you have `valgrind` or AddressSanitizer (`-fsanitize=address`) available, verify there are no memory leaks or out-of-bounds accesses.
- **Keep modules decoupled:** If your new data structure relies on an existing one (like `bst` depending on `stack` and `queue`), link against its static library in `lib/` rather than duplicating code, and update the dependency table in the root `README.md`.
- **Include tests:** Every bug fix or new feature should include test cases in the module's test executable. Run existing test binaries in `<module>/bin/` to ensure no regressions.
- **Document public interfaces:** Update the module's `README.md` if you add or modify functions in `inc/`.
- **Clean build artifacts:** Do not commit compiled `.o`, `.a`, or binary executables (run `make clean` before staging, or verify `.gitignore` covers your files).

## Submitting a Pull Request

1. Push your branch to your fork:
   ```bash
   git push origin feature/your-feature-name
   ```
2. Open a **Pull Request** against the `master` branch of `rajasaladi/datastructures`.
3. Provide a clear description of what your changes do, which modules are affected, and how you tested them.
