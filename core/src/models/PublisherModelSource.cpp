#include "models/PublisherModelSource.hpp"

#include "net/ContentRange.hpp"

#include <algorithm>
#include <format>

namespace receipts::models {

namespace {

struct PublishedFile {
    api::AssetInfo asset;
    std::string url;
};

// Keep in step with scripts/download-models.sh (same revisions, same files).
const std::vector<PublishedFile> &publishedFiles() {
    static const std::string tessdata =
        "https://raw.githubusercontent.com/tesseract-ocr/tessdata_best/e12c65a915945e4c28e237a9b52bc4a8f39a0cec/";
    static const std::string gguf =
        "https://huggingface.co/ggml-org/embeddinggemma-2-GGUF/resolve/bfcd298762cc34d0357ece5ebdd31791a3a374d8/";
    static const std::vector<PublishedFile> files = {
        {{"deu.traineddata", 8628461, "8407331d6aa0229dc927685c01a7938fc5a641d1a9524f74838cdac599f0d06e"},
         tessdata + "deu.traineddata"},
        {{"eng.traineddata", 15400601, "8280aed0782fe27257a68ea10fe7ef324ca0f8d85bd2fd145d1c2b560bcb66ba"},
         tessdata + "eng.traineddata"},
        {{"rus.traineddata", 15301764, "b617eb6830ffabaaa795dd87ea7fd251adfe9cf0efe05eb9a2e8128b7728d6b6"},
         tessdata + "rus.traineddata"},
        {{"embeddinggemma-2-Q8_0.gguf", 309855456, "2188ac1deca4b77dffefd603c2776a9d76d9d74ec01841392982ebb840b09135"},
         gguf + "embeddinggemma-2-Q8_0.gguf"},
    };
    return files;
}

// Hugging Face answers with a redirect to its CDN; a few hops are normal.
constexpr int maxRedirects = 5;

} // namespace

PublisherModelSource::PublisherModelSource(std::shared_ptr<net::HttpTransport> transport)
    : transport_(std::move(transport)) {}

Result<std::vector<api::AssetInfo>> PublisherModelSource::listAssets() {
    std::vector<api::AssetInfo> assets;
    for (const PublishedFile &file : publishedFiles()) {
        assets.push_back(file.asset);
    }
    return assets;
}

Result<api::AssetPiece> PublisherModelSource::downloadPiece(const api::AssetInfo &asset, std::uint64_t first,
                                                            std::uint64_t last) {
    const auto &files = publishedFiles();
    const auto file = std::ranges::find(files, asset.name, [](const PublishedFile &f) { return f.asset.name; });
    if (file == files.end()) {
        return fail(ErrorCode::InvalidInput, "unknown model file " + asset.name);
    }

    // The transport never follows redirects (it could carry a bearer token
    // to another host); these requests carry none, so following is safe.
    net::HttpRequest request{.url = file->url,
                             .headers = {{"Range", std::format("bytes={}-{}", first, last)}},
                             .timeout = std::chrono::seconds(120)};
    for (int hop = 0; hop <= maxRedirects; ++hop) {
        auto response = transport_->send(request);
        if (!response) {
            return std::unexpected(response.error());
        }
        const std::string &location = response->headers["location"];
        if (response->status >= 300 && response->status < 400 && location.starts_with("https://")) {
            request.url = location;
            continue;
        }
        if (response->status != 206) {
            return fail(ErrorCode::Server,
                        std::format("downloading {} failed (HTTP {})", asset.name, response->status));
        }
        const auto total = net::totalSizeFromContentRange(response->headers["content-range"]);
        if (!total) {
            return fail(ErrorCode::Server, "model response without a valid Content-Range");
        }
        return api::AssetPiece{std::move(response->body), *total};
    }
    return fail(ErrorCode::Server, "too many redirects downloading " + asset.name);
}

} // namespace receipts::models
