# LLM Review — Smart-Pointer Tree with Parent Links

**Course:** CS372 — Module 05  
**Author:** Jayson Hamilton  
**Context:** Instructor requested using a Generative AI tool (e.g., Copilot) to critique the Tree class.

---

## Prompt used (copy-pasted to Copilot/ChatGPT)

> You are reviewing a C++ class library containing:
>
> 1) `SmartList.hpp` — a singly linked list using `std::unique_ptr` for `next` (no raw delete).
> 2) `Tree.hpp` — a mutable BST with nodes using `std::shared_ptr<Node>` for children and `std::weak_ptr<Node>` for the parent back-link. Root’s parent is `nullptr` (empty `weak_ptr`).
> 3) Standalone functions:  
>    - `level_order(Tree<T,Compare> const&, Visit)` for BFS visiting nodes level by level with a callable.  
>    - `prune(Tree<T,Compare> const&) -> Tree<T,Compare>` that returns a *new* tree that is the original minus all leaves. Parent links must be correct.
>
> Please provide:
> - Strengths of this design.
> - Weaknesses / potential problems (ownership, cycles, exception safety, comparator consistency, performance).
> - Concrete improvement suggestions that keep the smart-pointer + parent-backlink approach.

---

## Tool output (paste verbatim below)

_Paste the AI tool’s response here to satisfy the assignment requirement._
