import { describe, it } from "node:test";
import assert from "node:assert/strict";
import { onTransfer, tokensToBack } from "../src/notify.mjs";

describe("a transfer to someone else is ignored, and backing is empty", () => {
  it("ignores a notify whose to is not this contract", () => {
    assert.equal(onTransfer("bob", "life"), "ignore");
    assert.equal(onTransfer("life", "life"), "seen");
  });

  it("forwards no backing tokens", () => {
    assert.deepEqual(tokensToBack(), []);
    assert.equal(tokensToBack().length, 0);
  });
});
