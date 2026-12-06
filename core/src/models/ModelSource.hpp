#pragma once

// Where the model files come from. ModelDownloader does the resuming and
// verifying; a source only lists the files and serves byte ranges of them.

#include "api/ApiClient.hpp"

#include <cstdint>
#include <vector>

namespace receipts::models {

class ModelSource {
public:
    virtual ~ModelSource() = default;
    virtual Result<std::vector<api::AssetInfo>> listAssets() = 0;
    // Bytes [first, last] of one file, at most 8 MiB.
    virtual Result<api::AssetPiece> downloadPiece(const api::AssetInfo &asset, std::uint64_t first,
                                                  std::uint64_t last) = 0;
};

// Our own mirror, accounts-api's /v1/assets. Needs a signed-in user.
class ServerModelSource : public ModelSource {
public:
    explicit ServerModelSource(api::ApiClient &api) : api_(api) {}

    Result<std::vector<api::AssetInfo>> listAssets() override { return api_.listAssets(); }
    Result<api::AssetPiece> downloadPiece(const api::AssetInfo &asset, std::uint64_t first,
                                          std::uint64_t last) override {
        return api_.downloadAssetPiece(asset.name, first, last);
    }

private:
    api::ApiClient &api_;
};

} // namespace receipts::models
