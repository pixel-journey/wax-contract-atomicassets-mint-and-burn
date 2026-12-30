# WAX AtomicAssets Lifecycle Contract (Mint, Transfer, Mutable Data, Burn)

An educational WAX / Antelope C++17 smart contract demonstrating the full **AtomicAssets** (`atomicassets`) inline integration lifecycle: `mintasset`, `on_notify("atomicassets::transfer")`, `setassetdata`, and `burnasset`.

- **Status**: Educational example — **not deployed on WAX mainnet and not audited**.

## Prerequisites on WAX

1. Add the contract account to the collection's `authorized_accounts` on `atomicassets`.
2. Add `<contract>@eosio.code` to the contract's `active` permission so inline actions (`mintasset`, `setassetdata`, `burnasset`) can execute.

## Common Misconceptions

- **"`setassetdata` merges only the keys you pass."** False! `atomicassets::setassetdata` **replaces** the entire `mutable_data` map. Passing only `{ level: 2 }` silently wipes `label` and every other sibling attribute. Always pass the complete mutable map.
- **"Burning an NFT automatically deletes custom table rows in your dapp contract."** False. Always erase your own contract's `heldnfts` row before or alongside calling `burnasset`.

## Running Tests & Compilation

```bash
npm test
```

## Read More

- [WAX AtomicAssets Tutorial](https://docs.wax.io/build/tutorials/howto_atomicassets)
- [AtomicAssets Contract Reference](https://github.com/pinknetworkx/atomicassets-contract)

MIT — Pixel Journey
