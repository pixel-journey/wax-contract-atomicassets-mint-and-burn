/**
 * Educational AtomicAssets lifecycle skeleton.
 * Not compiled. Not deployed. Not audited.
 *
 * Demonstrates the shape of:
 *   - mintasset (authorized minter)
 *   - ontransfer notification handling
 *   - setassetdata (mutable)
 *   - burnasset (owner / author)
 *
 * Re-check every action name and field against the live atomicassets ABI
 * before treating this as a starting point for a real contract.
 */

#include <eosio/eosio.hpp>
#include <eosio/asset.hpp>
#include <atomicassets.hpp> // host must supply the official header / require_recipient patterns

using namespace eosio;

CONTRACT lifecycle : public contract {
public:
  using contract::contract;

  /**
   * Mint a new asset. Caller must be collection author or in the authorized list.
   * tokens_to_back must be empty on AtomicAssets v2.
   */
  ACTION mint(name authorized_minter,
              name collection_name,
              name schema_name,
              int32_t template_id,
              name new_asset_owner,
              ATTRIBUTE_MAP immutable_data,
              ATTRIBUTE_MAP mutable_data) {
    require_auth(authorized_minter);
    // Host must also verify authorized_minter is author or in collection authorized table.

    action(
      permission_level{get_self(), "active"_n},
      "atomicassets"_n,
      "mintasset"_n,
      std::make_tuple(
        authorized_minter,
        collection_name,
        schema_name,
        template_id,
        new_asset_owner,
        immutable_data,
        mutable_data,
        std::vector<asset>{} // tokens_to_back — empty on v2
      )
    ).send();
  }

  /**
   * Notification: asset was transferred to this contract.
   * from / to / asset_ids / memo arrive via require_recipient on atomicassets::transfer.
   */
  [[eosio::on_notify("atomicassets::transfer")]]
  void ontransfer(name from, name to, std::vector<uint64_t> asset_ids, std::string memo) {
    if (to != get_self()) return;
    // Educational: record receipt or trigger further logic.
    // Do not assume ownership without a table read or further auth.
  }

  /**
   * Update mutable data. Schema must allow the fields.
   */
  ACTION setdata(name authorized,
                 uint64_t asset_id,
                 ATTRIBUTE_MAP new_mutable_data) {
    require_auth(authorized);
    // Host must confirm authorized owns the asset or is collection author,
    // and that the schema permits the mutable fields.

    action(
      permission_level{get_self(), "active"_n},
      "atomicassets"_n,
      "setassetdata"_n,
      std::make_tuple(authorized, asset_id, new_mutable_data)
    ).send();
  }

  /**
   * Burn an asset. Owner or collection author.
   */
  ACTION burn(name authorized, uint64_t asset_id) {
    require_auth(authorized);
    // Host must confirm ownership or collection author rights before calling.

    action(
      permission_level{get_self(), "active"_n},
      "atomicassets"_n,
      "burnasset"_n,
      std::make_tuple(authorized, asset_id)
    ).send();
  }
};

// Dispatch macros would go here in a real compilation unit.
// This file is an educational skeleton only.
