/**
 * Host mirror of the notify gate in contracts/src/lifecycle.cpp.
 * Not an AtomicAssets call. Not proof of ownership.
 */

export function onTransfer(to, self) {
  if (to !== self) return "ignore";
  return "seen";
}

/** The skeleton always forwards an empty tokens_to_back vector. */
export function tokensToBack() {
  return [];
}
