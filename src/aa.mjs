export function buildMintAction({ minter, collection, schema, templateId, recipient, label }) {
  if (templateId <= 0) throw new Error("templateId must be positive");
  return {
    account: "atomicassets",
    name: "mintasset",
    data: {
      authorized_minter: minter,
      collection_name: collection,
      schema_name: schema,
      template_id: templateId,
      new_asset_owner: recipient,
      immutable_data: [],
      mutable_data: [
        { key: "label", value: ["string", label] },
        { key: "level", value: ["uint32", 1] },
      ],
      tokens_to_back: [],
    },
  };
}

export function patchMutableMap(existing, patch) {
  // Always merge with existing sibling keys to avoid the AtomicAssets setassetdata wipe bug!
  return { ...existing, ...patch };
}
