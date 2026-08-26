# Big Five Personality Test (Qt 6 WebAssembly)

A modern, responsive, and privacy-focused implementation of the **Big Five (OCEAN) Personality Test** built with **Qt 6 (Qt Quick / QML)**, compiled to **WebAssembly (Wasm)** for in-browser execution, and runnable natively on desktop platforms.

The application calculates personality traits across the five fundamental domains (**Openness**, **Conscientiousness**, **Extraversion**, **Agreeableness**, and **Neuroticism**) along with detailed facet breakdowns, based on data and scoring logic from [rubynor/bigfive-web](https://github.com/rubynor/bigfive-web).

---

## ✨ Features

- **🌐 Multi-Language Support:** Dynamic switching between 40+ languages (questions, choices, result evaluations, and UI strings).
- **🔒 100% Client-Side Privacy:** All scoring, state management, and evaluations run locally in WebAssembly. No personal data or answers are sent to any remote server.
- **🎨 Modern Responsive UI:** Built with Qt Quick Controls 2 (Material style) supporting dark/light mode toggle, dynamic layout adjustments across desktop and mobile screens.
- **💾 Session Persistence & Export/Import:**
  - Automatically saves progress locally via `QSettings` (persisted in browser IndexedDB/LocalStorage).
  - Compact string-based export/import format (`<index>;<completed>;<scores>`) allowing users to easily save, transfer, or resume tests across devices and browsers.
  - Built-in clipboard copy/paste buttons.
- **📊 Comprehensive Results & Facet Breakdown:**
  - Domain scores with category tags (`LOW`, `NEUTRAL`, `HIGH`) and tailored descriptions.
  - Detailed facet-level subscores per personality domain.
- **⚡ Developer & Testing Mode:** Includes a test auto-fill ("Cheat") utility for quick UI/logic verification.

---

## 🛠️ Tech Stack & Architecture

- **Framework:** Qt 6.8+ (Qt Quick, Qt Quick Controls 2, QML)
- **Target Platforms:** WebAssembly (Wasm) & Native Desktop (Windows, macOS, Linux)
- **Languages:** C++17/20, QML, TypeScript / Python (for build-time data generation)
- **Build System:** CMake 3.16+
- **Data Source:** Git submodule [`third_party/bigfive-web`](https://github.com/rubynor/bigfive-web)

### Architecture Overview

The project adheres to a strict Model-View-Controller (MVC) separation of concerns:

```
┌─────────────────────────────────────────────────────────────┐
│                       QML View Layer                        │
│   qml/Main.qml (Material Theme, StackLayout, Flow, Dialogs) │
└──────────────┬───────────────────────────────▲──────────────┘
               │ Property Bindings / Actions   │ Qt Signals / Properties
┌──────────────▼───────────────────────────────┴──────────────┐
│                    C++ Logic & Models                       │
│  ├─ QuestionModel (QAbstractListModel, JSON data loader)    │
│  └─ TestController (State, QSettings, scoring calculation)  │
└──────────────┬──────────────────────────────────────────────┘
               │ Reads from compiled Qt Resources (qrc)
┌──────────────▼───────────────────────────────┐
│              Embedded JSON Data              │
│  questions.json, choices.json, results.json  │
└──────────────────────────────────────────────┘
```

- [`src/QuestionModel.h`](file:///c:/Users/MiCHi/Documents/big5test/src/QuestionModel.h) / [`src/QuestionModel.cpp`](file:///c:/Users/MiCHi/Documents/big5test/src/QuestionModel.cpp): `QAbstractListModel` providing question data to QML, handling multi-language data access and fallback to English.
- [`src/TestController.h`](file:///c:/Users/MiCHi/Documents/big5test/src/TestController.h) / [`src/TestController.cpp`](file:///c:/Users/MiCHi/Documents/big5test/src/TestController.cpp): Manages test progression, `QSettings` persistence, import/export serialization, and Big Five domain & facet score aggregation.
- [`qml/Main.qml`](file:///c:/Users/MiCHi/Documents/big5test/qml/Main.qml): Declarative view providing the test workflow (Intro &rarr; Questions &rarr; Results), theme switcher, dialogs, and responsive controls.

---

## 📁 Repository Structure

```
big5test/
├── CMakeLists.txt              # CMake build definition with Qt QML module setup
├── GEMINI.md                   # Project instructions and conventions
├── index.html                  # Web entry point redirecting to Wasm output
├── package.json                # Node.js dependencies for TypeScript tooling
├── tsconfig.json               # TypeScript configuration
├── base_en.json                # English template reference for results
├── translate_results.py        # Helper translation script
├── data/                       # Generated monolithic JSON bundles
│   ├── choices.json            # Answer scale definitions per language
│   ├── languages.json          # Supported language codes and names
│   ├── questions.json          # Complete 120-item question sets per language
│   ├── results.json            # Result descriptions and facet templates
│   ├── ui_translations.json    # Localized UI labels
│   └── translations/           # Extended translation overlays
├── qml/
│   └── Main.qml                # Main QML application interface
├── scripts/
│   └── generate_data.ts        # Data extractor from third_party/bigfive-web
├── src/
│   ├── main.cpp                # Application entry point and QML type registration
│   ├── QuestionModel.h/.cpp    # C++ model for questions & localized datasets
│   └── TestController.h/.cpp   # Controller managing test state and scoring
└── third_party/
    └── bigfive-web/            # Submodule containing upstream questions & logic
```

---

## 🚀 Getting Started

### Prerequisites

1. **Qt 6.8+** (with Qt Quick, Qt Quick Controls 2, and WebAssembly kit).
2. **CMake 3.16+** and a C++17/20 compiler.
3. **Emscripten SDK (emsdk)** matching your Qt WebAssembly installation (e.g. Emscripten 3.1.56+ for Qt 6.8).
4. **Node.js 18+** & **npm** (for running the data extraction script).
5. **Git** (with submodules enabled).

### 1. Clone & Initialize Submodules

```bash
git clone --recurse-submodules https://github.com/mesw/big5test.git
cd big5test

# If cloned without --recurse-submodules:
git submodule update --init --recursive
```

### 2. (Optional) Regenerate JSON Data

Pre-generated JSON files are already committed to `data/`. If you update `third_party/bigfive-web` or modify translations:

```bash
npm install
npx ts-node scripts/generate_data.ts
```

---

## 🔨 Building & Running

### Building for Desktop (Quick Local Testing)

You can build and run directly via **Qt Creator** or from the command line:

```bash
mkdir build-desktop && cd build-desktop
cmake .. -DCMAKE_PREFIX_PATH="<path-to-qt6>/gcc_64" # or msvc2022_64 / clang_64
cmake --build .
./appBig5Wasm # or appBig5Wasm.exe on Windows
```

### Building for WebAssembly

1. Activate your matching Emscripten environment:
   ```bash
   source /path/to/emsdk/emsdk_env.sh
   # On Windows:
   # \path\to\emsdk\emsdk_env.bat
   ```

2. Configure and build with the Qt WebAssembly CMake toolchain:
   ```bash
   mkdir build-wasm && cd build-wasm
   cmake .. -DCMAKE_TOOLCHAIN_FILE="<path-to-qt6>/wasm_singlethread/lib/cmake/Qt6/qt.toolchain.cmake" -DCMAKE_BUILD_TYPE=Release
   cmake --build .
   ```

3. Test locally in your browser:
   ```bash
   # Using Python:
   python3 -m http.server 8000
   # Navigate to: http://localhost:8000/build-wasm/appBig5Wasm.html
   ```

---

## 🌐 Deployment to GitHub Pages

1. Build the project in **Release** mode using the single-threaded WebAssembly kit:
   - Generates: `appBig5Wasm.html`, `appBig5Wasm.js`, `appBig5Wasm.wasm`, `qtloader.js`.
2. Ensure `index.html` at repository root redirects to the deployed Wasm output path or place the compiled files directly in your GitHub Pages publish directory (e.g. root or `/docs`).
3. Deploy to the `gh-pages` branch or configure GitHub Pages in **Settings &rarr; Pages** from `/docs` or the root directory.

> **Note on WebAssembly Threading:** Using `wasm_singlethread` is recommended for standard GitHub Pages hosting since it avoids cross-origin isolation requirements (`Cross-Origin-Opener-Policy` and `Cross-Origin-Embedder-Policy` headers) needed for multi-threaded SharedArrayBuffer support.

---

## 🧮 Scoring & Evaluation System

The test implements the 120-item IPIP-NEO personality inventory:

1. **Answer Scale:** 5-point Likert scale (1 = Very Inaccurate &rarr; 5 = Very Accurate).
2. **Item Keying:**
   - **Plus (`+`) items:** Score = raw value ($1 \dots 5$).
   - **Minus (`-`) items:** Inverted score = $6 - \text{raw value}$ ($5 \dots 1$).
3. **Domain & Facet Aggregation:**
   - Scores are grouped across the 5 domains and 6 facets per domain ($5 \times 6 = 30$ facets).
4. **Category Calculation:**
   $$\text{Average Score} = \frac{\sum \text{Scores}}{\text{Question Count}}$$
   - **Low:** $\text{Average Score} < 2.5$
   - **Neutral:** $2.5 \le \text{Average Score} \le 3.5$
   - **High:** $\text{Average Score} > 3.5$

---

## 📜 License & Acknowledgments

- **License:** [GPLv3](https://www.gnu.org/licenses/gpl-3.0.html)
- **Data & Question Inventory:** Based on [rubynor/bigfive-web](https://github.com/rubynor/bigfive-web) (IPIP-NEO assessment questions and translations).
- **Framework:** Powered by the [Qt Framework](https://www.qt.io/) (Qt 6 Quick Controls & WebAssembly).
