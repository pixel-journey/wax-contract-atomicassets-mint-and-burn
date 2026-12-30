# wax-contract-atomicassets-mint-and-burn

**Trust:** `educational-reference`. Not deployed. Not audited. C++ is uncompiled in this tree.

Educational WAX/Antelope C++ skeleton showing an AtomicAssets lifecycle contract that:

- Calls `atomicassets::mintasset` (collection author or authorized minter)
- Listens for `transfer` notifications on `atomicassets`
- Calls `setassetdata` for mutable updates (when allowed by schema)
- Calls `burnasset` (owner or collection author)

Companion TypeScript previews live in [wax-atomic-template-and-schema-explorer](https://github.com/pixel-journey/wax-atomic-template-and-schema-explorer) (`mintShape.ts`, `burnShape.ts`).

## Honesty gates

- No WASM is produced here. No account is created. No broadcast.
- Action shapes must be re-checked against the live AtomicAssets ABI.
- Ownership and collection authorization are not proven in this skeleton — host contracts must enforce them.
- `tokens_to_back` must stay empty on AtomicAssets v2.

## Layout (planned)

| Path | Role |
| --- | --- |
| `contracts/src/lifecycle.cpp` | Educational contract skeleton |
| `contracts/include/` | Pure helpers if extracted |
| `docs/` | Action notes and notification patterns |
| `test/notify.test.mjs` | Host mirror of the notify gate |

A transfer to `bob` is ignored when this contract is `life`. A transfer to `life` is `seen`, which is not ownership. The mint tuple always sends an empty `tokens_to_back`. [docs/SEEN-IS-NOT-OWNED.md](docs/SEEN-IS-NOT-OWNED.md). `npm test` runs the host mirror. The C++ is still uncompiled.

## Related

- [wax-contract-testing-patterns](https://github.com/pixel-journey/wax-contract-testing-patterns) — layered testing approach
- [wax-atomicassets-v2-action-previews](https://github.com/pixel-journey/wax-atomicassets-v2-action-previews)

## What this repo will not claim

- A production-ready, deployed, or audited contract.
- That the skeleton compiles without CDT and the live ABI.
- That notifications replace ownership checks.
