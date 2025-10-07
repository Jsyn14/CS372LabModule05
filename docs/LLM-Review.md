# LLM Review — Tree.hpp

> **Assignment note:** Replace the “Example output” section below with the actual response from your chosen LLM (Copilot, ChatGPT, etc.). Include the exact prompt and the verbatim output.

## Prompt used
```
You are reviewing a C++ class library containing:
1) SmartList.hpp — a singly linked list using unique_ptr for next. No raw delete.
2) Tree.hpp — a mutable Tree<T> with Node { value, shared_ptr<Node> left/right, weak_ptr<Node> parent }.
There are two standalone functions: level_order(Tree<T> const&, Visit) and prune(Tree<T> const&)->Tree<T> that removes all leaves.

Tasks:
- Identify strengths, weaknesses, and potential problems specifically in Tree.hpp.
- Consider ownership, cycles, exception safety, comparator use, performance, and API ergonomics.
- Suggest concrete improvements without changing the overall design goals (smart pointers + parent backlink).

Provide a concise, bullet-style review.
```

## Example output (placeholder — replace with your tool’s response)
**Strengths**
- Uses `weak_ptr` for `parent`, preventing reference cycles.
- Clear ownership model via `shared_ptr`, no raw `new`/`delete`.
- Non-member `level_order` and `prune` enable flexible algorithms.

**Weaknesses / Risks**
- No `erase`/`clear` API or balancing — worst-case height O(n).
- `findNode` exposes internal nodes for mutation; consider const-safe views.
- Rebuilds nodes in `prune`, which can be heavy for large `T` (consider `emplace`).

**Suggestions**
- Add `emplace` for insert.
- Document complexity/invariants; add tests for parent links.
- Consider iterators or visitors returning level indices.
