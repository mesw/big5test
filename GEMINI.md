# Big5 Qt WebAssembly Project Instructions

## Tech Stack
- **Framework:** Qt 6.8.3
- **UI:** Qt Quick / QML
- **Target:** WebAssembly (Wasm)
- **Language:** C++17/20 and QML/JavaScript
- **Deployment:** GitHub Pages

## Project Architecture
- The application is a custom implementation of a Big5 personality test.
- **Data Sources:** We rely on the submodule `third_party/bigfive-web`, specifically `packages/questions`, `packages/results`, and `packages/score` for the test's foundational data and logic. 
- **UI/UX:** Must feature a modern, responsive, and visually appealing UI utilizing Qt Quick Controls, optimized for browser rendering.
- **Data Handling:** Application data from the `bigfive-web` submodule should be ingested and processed. Use C++ to parse the files and manage the test state, score calculation, and result generation. Expose data to QML via `Q_PROPERTY` and Qt Models (`QAbstractListModel` etc.) for a clean MVC architecture.
- **Deployment Strategy:** The application will be built locally using Qt Creator and deployed manually to GitHub Pages.

## Coding Conventions
- **Build System:** CMake.
- **Structure:** Strict separation of concerns (QML for view, C++ for controllers/models).
- **Style:** Adhere to Qt naming conventions and idiomatic QML (e.g., explicit property bindings, signal/slot connections). No disabled linters or type-safety bypasses without explicit instruction.
