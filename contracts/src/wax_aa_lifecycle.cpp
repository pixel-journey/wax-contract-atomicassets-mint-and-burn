#include <eosio/action.hpp>
#include <eosio/asset.hpp>
#include <eosio/eosio.hpp>
#include <map>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

using namespace eosio;

/**
 * Educational Canonical AtomicAssets Lifecycle Contract for WAX / Antelope.
 *
 * Teaches:
 * - Dispatching inline atomicassets::mintasset (requires authorized_accounts + eosio.code)
 * - Receiving NFTs via [[eosio::on_notify("atomicassets::transfer")]] with strict get_first_receiver()
 * - Updating mutable data via inline atomicassets::setassetdata (passing full attribute map!)
 * - Burning held NFTs via inline atomicassets::burnasset and reclaiming local custody RAM
 *
 * Educational example — not deployed on mainnet and not audited.
 */
CONTRACT wax_aa_lifecycle : public contract {
public:
    using contract::contract;

    static constexpr name AA_CONTRACT = "atomicassets"_n;

    // AtomicAssets ATTRIBUTE_MAP value variant (subset sufficient for standard string/int attributes).
    using atomic_attr = std::variant<
        int8_t, int16_t, int32_t, int64_t,
        uint8_t, uint16_t, uint32_t, uint64_t,
        float, double, std::string
    >;
    using attr_map = std::map<std::string, atomic_attr>;

    struct [[eosio::table]] held_row {
        uint64_t asset_id = 0;
        name depositor;

        uint64_t primary_key() const { return asset_id; }
    };

    using held_table = multi_index<"heldnfts"_n, held_row>;

    // Mint an AtomicAssets NFT to recipient using this contract as authorized_minter.
    [[eosio::action]]
    void mintnft(
        const name& collection_name,
        const name& schema_name,
        int32_t template_id,
        const name& recipient,
        const std::string& initial_label
    ) {
        require_auth(get_self());
        check(is_account(recipient), "recipient does not exist");
        check(template_id > 0, "template_id must be positive");
        check(initial_label.size() <= 64, "label too long");

        attr_map immutable_data;
        attr_map mutable_data;
        mutable_data["label"] = initial_label;
        mutable_data["level"] = static_cast<uint32_t>(1);
        std::vector<asset> tokens_to_back;

        action(
            permission_level{get_self(), "active"_n},
            AA_CONTRACT,
            "mintasset"_n,
            std::make_tuple(
                get_self(),
                collection_name,
                schema_name,
                template_id,
                recipient,
                immutable_data,
                mutable_data,
                tokens_to_back
            )
        ).send();
    }

    // Update mutable data via atomicassets::setassetdata.
    // IMPORTANT: setassetdata overwrites the entire mutable_data map, so always pass all sibling fields!
    [[eosio::action]]
    void updatemut(const name& asset_owner, uint64_t asset_id, const std::string& label, uint32_t level) {
        require_auth(get_self());
        check(is_account(asset_owner), "asset_owner does not exist");
        check(label.size() <= 64, "label too long");

        attr_map full_mutable_data;
        full_mutable_data["label"] = label;
        full_mutable_data["level"] = level;

        action(
            permission_level{get_self(), "active"_n},
            AA_CONTRACT,
            "setassetdata"_n,
            std::make_tuple(get_self(), asset_owner, asset_id, full_mutable_data)
        ).send();
    }

    // Receive incoming NFTs with memo "hold" or "burn".
    [[eosio::on_notify("atomicassets::transfer")]]
    void on_nft_xfer(
        const name& from,
        const name& to,
        const std::vector<uint64_t>& asset_ids,
        const std::string& memo
    ) {
        if (from == get_self() || to != get_self()) return;
        check(get_first_receiver() == AA_CONTRACT, "unexpected nft contract");
        check(!asset_ids.empty() && asset_ids.size() <= 10, "transfer 1..10 assets");

        if (memo == "burn") {
            for (uint64_t aid : asset_ids) {
                action(
                    permission_level{get_self(), "active"_n},
                    AA_CONTRACT,
                    "burnasset"_n,
                    std::make_tuple(get_self(), aid)
                ).send();
            }
            return;
        }

        check(memo == "hold", "memo must be 'hold' or 'burn'");
        held_table held(get_self(), get_self().value);
        for (uint64_t aid : asset_ids) {
            check(held.find(aid) == held.end(), "asset already held");
            held.emplace(get_self(), [&](auto& r) {
                r.asset_id = aid;
                r.depositor = from;
            });
        }
    }

    // Depositor burns a previously held NFT and reclaims local table RAM.
    [[eosio::action]]
    void burnheld(const name& depositor, uint64_t asset_id) {
        require_auth(depositor);
        held_table held(get_self(), get_self().value);
        auto it = held.find(asset_id);
        check(it != held.end(), "asset not held");
        check(it->depositor == depositor, "caller is not depositor");
        held.erase(it);

        action(
            permission_level{get_self(), "active"_n},
            AA_CONTRACT,
            "burnasset"_n,
            std::make_tuple(get_self(), asset_id)
        ).send();
    }
};
