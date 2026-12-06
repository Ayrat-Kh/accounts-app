#pragma once

#include "models/ModelSource.hpp"
#include "net/HttpTransport.hpp"

#include <memory>

namespace receipts::models {

// The files straight from the people who publish them (Tesseract's
// tessdata_best on GitHub, EmbeddingGemma on Hugging Face), pinned to the
// exact revisions and checksums that scripts/download-models.sh fetches.
// Needs no account, so the app works without signing in.
class PublisherModelSource : public ModelSource {
public:
    explicit PublisherModelSource(std::shared_ptr<net::HttpTransport> transport);

    Result<std::vector<api::AssetInfo>> listAssets() override;
    Result<api::AssetPiece> downloadPiece(const api::AssetInfo &asset, std::uint64_t first,
                                          std::uint64_t last) override;

private:
    std::shared_ptr<net::HttpTransport> transport_;
};

} // namespace receipts::models
