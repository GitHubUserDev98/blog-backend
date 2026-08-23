#pragma once
#include <string>
#include <optional>

namespace blog::auth {

// Creates a signed JWT (HS256). Expires ttl_seconds from now.
std::string create_token(const std::string& subject, const std::string& secret, int ttl_seconds);

// Verifies signature and expiry. Returns the "sub" claim if valid, nullopt otherwise.
std::optional<std::string> verify_token(const std::string& token, const std::string& secret);

} // namespace blog::auth
