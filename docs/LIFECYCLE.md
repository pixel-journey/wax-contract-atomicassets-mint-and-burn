# AtomicAssets lifecycle (educational skeleton)

> **Trust:** `educational-reference`. `contracts/src/lifecycle.cpp` is not compiled and does not broadcast.

| Step | Action / path | Notes |
| --- | --- | --- |
| Mint | `mintasset` | Authorized minter only; `tokens_to_back` empty on v2 |
| Notify | `on_notify("atomicassets::transfer")` | Fires when assets arrive; does not prove ownership by itself |
| Mutate | `setassetdata` | Schema must allow the mutable fields |
| Burn | `burnasset` | Irreversible; owner or collection author |

## Honesty

- This skeleton does **not** read the collection `authorized` table or asset owner.
- A real contract must enforce those checks before calling the AtomicAssets actions.
- Re-check every field name against the live ABI (`get_abi` on `atomicassets`).

Companion TypeScript previews: [wax-atomic-template-and-schema-explorer](https://github.com/pixel-journey/wax-atomic-template-and-schema-explorer).

## What this page will not claim

- That the skeleton compiles or deploys.
- That a notification replaces an ownership check.
- A broadcast from this repository.
