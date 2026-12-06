#include "ui/UserMessage.hpp"

namespace receipts::ui {

std::string userMessage(const Error &error) {
    switch (error.code) {
    case ErrorCode::Network: return "No connection. Please try again when you are online.";
    case ErrorCode::Server: return "The server is not available right now. Please try again later.";
    case ErrorCode::ModelMissing: return "The scanner models are not downloaded yet.";
    case ErrorCode::NotFound: return "This receipt no longer exists.";
    case ErrorCode::InvalidInput: return error.message.empty() ? "Please check your input." : error.message;
    case ErrorCode::NotSignedIn:
    case ErrorCode::Internal: break;
    }
    return error.message.empty() ? "Something went wrong." : error.message;
}

} // namespace receipts::ui
