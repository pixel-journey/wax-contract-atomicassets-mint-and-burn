import test from "node:test";
import assert from "node:assert/strict";
import { buildMintAction, patchMutableMap } from "../src/aa.mjs";

test("buildMintAction targets atomicassets::mintasset with positive templateId", () => {
  const act = buildMintAction({
    minter: "demo.wax",
    collection: "mycollection",
    schema: "items",
    templateId: 1001,
    recipient: "alice.wax",
    label: "Starter",
  });
  assert.equal(act.account, "atomicassets");
  assert.equal(act.name, "mintasset");
  assert.throws(() => buildMintAction({ minter: "a", collection: "c", schema: "s", templateId: 0, recipient: "b", label: "x" }));
});

test("patchMutableMap preserves sibling fields to avoid setassetdata wipe bug", () => {
  const next = patchMutableMap({ label: "Starter", level: 1 }, { level: 2 });
  assert.deepEqual(next, { label: "Starter", level: 2 });
});
