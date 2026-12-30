# A notify that is not addressed here is ignored. Seen is not owned.

`ontransfer` in `contracts/src/lifecycle.cpp` returns immediately when `to` is not this contract.

| `to` | This contract | Result |
| --- | --- | --- |
| `bob` | `life` | `ignore` |
| `life` | `life` | `seen` |

`seen` means the notify was addressed here. The skeleton does not write a table and does not prove that this contract owns the asset ids in the notification. A later action still has to read the asset or require authority.

`mint` always sends `tokens_to_back` as an empty vector. The action signature has no field for a caller to pass a non-empty list, so this skeleton cannot express a backed mint. Re-check that field against the live AtomicAssets ABI before copying the tuple. Empty here is a property of this file, not a measurement of a collection.

This page does not broadcast.
