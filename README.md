# Assignment 05 — Growing Trees (C++17)

This bundle includes:
- `include/SmartList.hpp` — singly-linked list refactored to use `std::unique_ptr` (no raw `delete`).
- `include/Tree.hpp` — BST `Tree<T>` with children as `std::shared_ptr` and a `std::weak_ptr` parent backlink.
- `src/main.cpp` — tiny regression tests (list ops, insert/find, level-order, prune).
- `docs/LLM-Review.md` — paste your Copilot/LLM prompt and the tool’s output here.

## Build (GCC/Clang)
```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp -o assign05
./assign05
```

## Build (MSVC)
```bat
cl /std:c++17 /EHsc /W4 /I include src\main.cpp
main.exe
```

## Notes
- The Tree keeps `parent` as `weak_ptr` to avoid cycles.
- `level_order(Tree, Visit)` and `prune(Tree)` are **free functions**, per the assignment.
- Replace the placeholder in `docs/LLM-Review.md` with your actual LLM output to satisfy the submission requirement.
