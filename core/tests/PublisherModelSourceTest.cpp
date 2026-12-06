#include "models/PublisherModelSource.hpp"
#include "support/Fakes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace receipts;
using namespace receipts::testing;

namespace {

api::AssetInfo assetNamed(models::PublisherModelSource &source, const std::string &name) {
    for (const api::AssetInfo &asset : source.listAssets().value()) {
        if (asset.name == name) {
            return asset;
        }
    }
    FAIL("no asset " << name);
    return {};
}

} // namespace

TEST_CASE("the published files are the ones the scanner needs, with checksums") {
    models::PublisherModelSource source(std::make_shared<FakeHttpTransport>(nullptr));
    const auto assets = source.listAssets().value();

    REQUIRE(assets.size() == 4);
    for (const api::AssetInfo &asset : assets) {
        CHECK(asset.size > 0);
        CHECK(asset.sha256.size() == 64);
    }
}

TEST_CASE("a piece follows the publisher's redirect to its CDN, asking for the same range") {
    std::vector<net::HttpRequest> sent;
    auto transport =
        std::make_shared<FakeHttpTransport>([&](const net::HttpRequest &request) -> Result<net::HttpResponse> {
            sent.push_back(request);
            if (request.url.starts_with("https://huggingface.co/")) {
                return net::HttpResponse{302, {{"location", "https://cdn.test/signed"}}, ""};
            }
            return net::HttpResponse{206, {{"content-range", "bytes 0-3/309855456"}}, "GGUF"};
        });
    models::PublisherModelSource source(transport);

    const auto piece = source.downloadPiece(assetNamed(source, "embeddinggemma-2-Q8_0.gguf"), 0, 3);

    REQUIRE(piece);
    CHECK(piece->bytes == "GGUF");
    CHECK(piece->totalSize == 309855456);
    REQUIRE(sent.size() == 2);
    CHECK(sent[1].url == "https://cdn.test/signed");
    CHECK(sent[1].headers.at("Range") == "bytes=0-3");
    CHECK_FALSE(sent[1].headers.contains("Authorization"));
}

TEST_CASE("a publisher error is reported, not written to disk") {
    auto transport = std::make_shared<FakeHttpTransport>(
        [](const net::HttpRequest &) -> Result<net::HttpResponse> { return net::HttpResponse{404, {}, "Not Found"}; });
    models::PublisherModelSource source(transport);

    const auto piece = source.downloadPiece(assetNamed(source, "eng.traineddata"), 0, 9);

    REQUIRE_FALSE(piece);
    CHECK(piece.error().code == ErrorCode::Server);
}
