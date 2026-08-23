#include "blog/auth/jwt.hpp"
#include <nlohmann/json.hpp>
#include <openssl/hmac.h>
#include <openssl/crypto.h>
#include <chrono>
#include <vector>

using json = nlohmann::json;

namespace blog::auth {

namespace {

// RFC 4648 §5 URL-safe base64, no padding — the exact variant JWT uses.
std::string base64url_encode(const std::string& input) {
    static const char* table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    std::string output;
    int val = 0, bits = -6;
    for (unsigned char c : input) {
        val = (val << 8) + c;
        bits += 8;
        while (bits >= 0) {
            output.push_back(table[(val >> bits) & 0x3F]);
            bits -= 6;
        }
    }
    if (bits > -6) {
        output.push_back(table[((val << 8) >> (bits + 8)) & 0x3F]);
    }
    return output;
}

std::string base64url_decode(const std::string& input) {
    static const std::string table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    std::vector<int> reverse(256, -1);
    for (size_t i = 0; i < table.size(); ++i) reverse[(unsigned char)table[i]] = (int)i;

    std::string output;
    int val = 0, bits = -8;
    for (unsigned char c : input) {
        if (reverse[c] == -1) continue;
        val = (val << 6) + reverse[c];
        bits += 6;
        if (bits >= 0) {
            output.push_back(char((val >> bits) & 0xFF));
            bits -= 8;
        }
    }
    return output;
}

std::string hmac_sha256(const std::string& data, const std::string& secret) {
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_len = 0;
    HMAC(EVP_sha256(),
         secret.data(), static_cast<int>(secret.size()),
         reinterpret_cast<const unsigned char*>(data.data()), data.size(),
         digest, &digest_len);
    return std::string(reinterpret_cast<char*>(digest), digest_len);
}

long long current_unix_time() {
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

std::string create_token(const std::string& subject, const std::string& secret, int ttl_seconds) {
    json header = {{"alg", "HS256"}, {"typ", "JWT"}};
    json payload = {
        {"sub", subject},
        {"iat", current_unix_time()},
        {"exp", current_unix_time() + ttl_seconds}
    };

    std::string signing_input = base64url_encode(header.dump()) + "." + base64url_encode(payload.dump());
    std::string signature = base64url_encode(hmac_sha256(signing_input, secret));

    return signing_input + "." + signature;
}

std::optional<std::string> verify_token(const std::string& token, const std::string& secret) {
    size_t first_dot = token.find('.');
    size_t second_dot = token.find('.', first_dot + 1);
    if (first_dot == std::string::npos || second_dot == std::string::npos) {
        return std::nullopt;
    }

    std::string signing_input = token.substr(0, second_dot);
    std::string provided_signature = token.substr(second_dot + 1);
    std::string expected_signature = base64url_encode(hmac_sha256(signing_input, secret));

    // Constant-time comparison: a plain == here would leak timing info that could
    // theoretically help an attacker guess a valid signature byte by byte.
    if (provided_signature.size() != expected_signature.size() ||
        CRYPTO_memcmp(provided_signature.data(), expected_signature.data(),
                       expected_signature.size()) != 0) {
        return std::nullopt;
    }

    std::string payload_json = base64url_decode(token.substr(first_dot + 1, second_dot - first_dot - 1));
    json payload;
    try {
        payload = json::parse(payload_json);
    } catch (const json::parse_error&) {
        return std::nullopt;
    }

    if (!payload.contains("exp") || !payload.contains("sub")) {
        return std::nullopt;
    }
    if (current_unix_time() >= payload["exp"].get<long long>()) {
        return std::nullopt;   // expired
    }

    return payload["sub"].get<std::string>();
}

} // namespace blog::auth
