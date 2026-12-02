# KnowledgeOS

**A continuity-preserving semantic runtime kernel.**

KnowledgeOS is a procedural semantic operating environment governed by continuity, semantic state evolution, executable environments, runtime reconstruction, and domain sovereignty.

## Architecture

KnowledgeOS is organized around six execution layers and five governing pillars.

**Execution Layers**
- Layer 0, Continuity Substrate
- Layer 1, Semantic Evolution Engine
- Layer 2, Executable Runtime Environment
- Layer 3, Reconstruction System
- Layer 4, Sovereign Domain Runtime
- Layer 5, Projection Synchronization

**Governing Pillars**
1. Semantic Continuity
2. Semantic State Evolution
3. Executable Semantic Environments
4. Runtime Reconstruction
5. Domain-Bound Semantic Sovereignty

## Development

**Current Milestone: 0.4.0, Continuity and Lineage**

Current foundations include:
- Interactive command-line environment.
- Registry-based command registration and dispatch.
- Runtime and semantic state representation.
- Runtime and semantic state inspection.
- Governed semantic state mutations.
- Mutation validation and rejection.
- Semantic revision tracking.
- Ordered mutation history.
- Mutation integrity and controlled state commits.
- Active branch identification.
- In-memory semantic state checkpoints.
- Root continuity anchor representing the initial semantic state.
- Explicit mutation identities and causal parent relationships.
- Parent revision tracking.
- Sequential mutation lineage.
- Lineage validation and continuity verification.
- Reconstruction of expected semantic values during lineage validation.
- Comparison of reconstructed and current semantic state.
- Controlled command execution and shutdown.

**Current Architectural Limitations**
- Single-branch runtime; multiple branches and merging are not yet implemented.
- Semantic state, mutation history, lineage, and checkpoints remain in memory.
- Lineage validation is structural and does not yet provide cryptographic integrity.
- Full runtime reconstruction and replay are planned for the next milestone.

**Roadmap**

- 0.3.1  Mutation Integrity. Complete.
- 0.4.0  Continuity and Lineage. Complete.
- 0.5.0  Runtime Reconstruction and Replay.
- 0.6.0  Persistent Semantic State.
- Future milestones include Sovereign Domains, ESM Portability, and Local LLM Integration.

## Build

KnowledgeOS uses a Nix development shell with Clang.

```bash
nix develop
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
./main
```

## Current Commands

| Command | Description |
|---|---|
| `help` | Display available commands |
| `status` | Display runtime status |
| `state` | Display semantic state |
| `set` | Mutate semantic state |
| `history` | Display mutation history |
| `branch` | Display active branch |
| `checkpoint` | Create a runtime checkpoint |
| `checkpoints` | Display runtime checkpoints |
| `lineage` | Validate semantic continuity and mutation lineage |
| `exit` | Shutdown KnowledgeOS |

## Development Direction

The next milestone, **0.5.0 Runtime Reconstruction and Replay**, will introduce the ability to reconstruct semantic state from the root continuity anchor by sequentially replaying validated mutation history.

This establishes the foundation for deterministic runtime reconstruction before introducing persistent storage, sovereign domains, and local language model integration.
