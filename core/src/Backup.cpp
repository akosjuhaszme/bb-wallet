// SPDX-License-Identifier: MIT
#include "wallet/Backup.h"
#include "wallet/BarcodeFormat.h"

#include <stdint.h>
#include <cstddef>
#include <string>
#include <vector>

namespace wallet {

namespace {

const int kMaxNestingDepth = 64;

void appendInt64(std::string &out, int64_t value)
{
    if (value == 0) {
        out.push_back('0');
        return;
    }

    char buf[24];
    int idx = 0;
    bool negative = false;
    uint64_t uval = 0;

    if (value < 0) {
        negative = true;
        uval = static_cast<uint64_t>(-(value + 1)) + 1ULL;
    } else {
        uval = static_cast<uint64_t>(value);
    }

    while (uval > 0) {
        buf[idx++] = static_cast<char>('0' + (uval % 10));
        uval /= 10;
    }

    if (negative) {
        out.push_back('-');
    }
    while (idx > 0) {
        out.push_back(buf[--idx]);
    }
}

char hexDigitLower(unsigned int v)
{
    return v < 10 ? static_cast<char>('0' + v) : static_cast<char>('a' + (v - 10));
}

void appendHexColor(std::string &out, uint32_t argb)
{
    out.push_back('"');
    out.push_back('#');
    for (int i = 7; i >= 0; --i) {
        unsigned int shift = static_cast<unsigned int>(i * 4);
        unsigned int nibble = (argb >> shift) & 0xFu;
        out.push_back(hexDigitLower(nibble));
    }
    out.push_back('"');
}

void appendJsonString(std::string &out, const std::string &s)
{
    out.push_back('"');
    for (std::size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c == '"') {
            out.append("\\\"");
        } else if (c == '\\') {
            out.append("\\\\");
        } else if (c == '\b') {
            out.append("\\b");
        } else if (c == '\f') {
            out.append("\\f");
        } else if (c == '\n') {
            out.append("\\n");
        } else if (c == '\r') {
            out.append("\\r");
        } else if (c == '\t') {
            out.append("\\t");
        } else if (c < 0x20) {
            out.append("\\u00");
            out.push_back(hexDigitLower((c >> 4) & 0xFu));
            out.push_back(hexDigitLower(c & 0xFu));
        } else {
            out.push_back(static_cast<char>(c));
        }
    }
    out.push_back('"');
}

void appendUtf8Codepoint(std::string &out, uint32_t cp)
{
    if (cp <= 0x7F) {
        out.push_back(static_cast<char>(cp));
    } else if (cp <= 0x7FF) {
        out.push_back(static_cast<char>(0xC0 | ((cp >> 6) & 0x1F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0xFFFF) {
        out.push_back(static_cast<char>(0xE0 | ((cp >> 12) & 0x0F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0x10FFFF) {
        out.push_back(static_cast<char>(0xF0 | ((cp >> 18) & 0x07)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}

class JsonParser {
public:
    explicit JsonParser(const std::string &src)
        : src_(src), pos_(0), len_(src.size()) {}

    bool fail(const std::string &msg)
    {
        error_ = msg;
        return false;
    }

    const std::string &error() const { return error_; }

    void skipWhitespace()
    {
        while (pos_ < len_) {
            char c = src_[pos_];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                ++pos_;
            } else {
                break;
            }
        }
    }

    bool hasMore()
    {
        skipWhitespace();
        return pos_ < len_;
    }

    bool consume(char expected)
    {
        skipWhitespace();
        if (pos_ < len_ && src_[pos_] == expected) {
            ++pos_;
            return true;
        }
        return false;
    }

    bool parseHex4(uint16_t &out)
    {
        uint16_t val = 0;
        for (int i = 0; i < 4; ++i) {
            if (pos_ >= len_) {
                return false;
            }
            char c = src_[pos_++];
            val <<= 4;
            if (c >= '0' && c <= '9') {
                val |= static_cast<uint16_t>(c - '0');
            } else if (c >= 'a' && c <= 'f') {
                val |= static_cast<uint16_t>(10 + (c - 'a'));
            } else if (c >= 'A' && c <= 'F') {
                val |= static_cast<uint16_t>(10 + (c - 'A'));
            } else {
                return false;
            }
        }
        out = val;
        return true;
    }

    bool parseString(std::string &out)
    {
        skipWhitespace();
        if (pos_ >= len_ || src_[pos_] != '"') {
            return fail("Expected '\"' for string");
        }
        ++pos_;

        out.clear();
        while (pos_ < len_) {
            char c = src_[pos_++];
            if (c == '"') {
                return true;
            }
            if (static_cast<unsigned char>(c) < 0x20) {
                return fail("Unescaped control character in string");
            }
            if (c == '\\') {
                if (pos_ >= len_) {
                    return fail("Unterminated escape sequence");
                }
                char esc = src_[pos_++];
                switch (esc) {
                case '"': out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/': out.push_back('/'); break;
                case 'b': out.push_back('\b'); break;
                case 'f': out.push_back('\f'); break;
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                case 'u': {
                    uint16_t u1 = 0;
                    if (!parseHex4(u1)) {
                        return fail("Invalid \\u escape sequence");
                    }
                    if (u1 >= 0xD800 && u1 <= 0xDBFF) {
                        // High surrogate, must be followed by \uDC00-\uDFFF
                        if (pos_ + 2 <= len_ && src_[pos_] == '\\' && src_[pos_ + 1] == 'u') {
                            pos_ += 2;
                            uint16_t u2 = 0;
                            if (!parseHex4(u2) || u2 < 0xDC00 || u2 > 0xDFFF) {
                                return fail("Invalid low surrogate in \\u escape sequence");
                            }
                            uint32_t cp = 0x10000u + ((static_cast<uint32_t>(u1 - 0xD800) << 10) |
                                                      static_cast<uint32_t>(u2 - 0xDC00));
                            appendUtf8Codepoint(out, cp);
                        } else {
                            return fail("Lone high surrogate in \\u escape sequence");
                        }
                    } else if (u1 >= 0xDC00 && u1 <= 0xDFFF) {
                        return fail("Lone low surrogate in \\u escape sequence");
                    } else {
                        appendUtf8Codepoint(out, u1);
                    }
                    break;
                }
                default:
                    return fail("Unknown escape character");
                }
            } else {
                out.push_back(c);
            }
        }
        return fail("Unterminated string");
    }

    bool parseInteger(int64_t &out)
    {
        skipWhitespace();
        if (pos_ >= len_) {
            return fail("Unexpected end of input while parsing number");
        }

        bool negative = false;
        if (src_[pos_] == '-') {
            negative = true;
            ++pos_;
            if (pos_ >= len_) {
                return fail("Trailing '-' with no digits");
            }
        }

        if (src_[pos_] < '0' || src_[pos_] > '9') {
            return fail("Expected digit in number");
        }

        if (src_[pos_] == '0') {
            ++pos_;
            if (pos_ < len_ && src_[pos_] >= '0' && src_[pos_] <= '9') {
                return fail("Leading zeros not allowed in number");
            }
            out = 0;
        } else {
            uint64_t val = 0;
            const uint64_t kMaxPos = 0x7FFFFFFFFFFFFFFFULL; // 9223372036854775807
            const uint64_t kMaxNeg = 0x8000000000000000ULL; // 9223372036854775808
            const uint64_t limit = negative ? kMaxNeg : kMaxPos;

            while (pos_ < len_ && src_[pos_] >= '0' && src_[pos_] <= '9') {
                uint64_t digit = static_cast<uint64_t>(src_[pos_] - '0');
                if (val > (limit - digit) / 10ULL) {
                    return fail("Integer overflow in number");
                }
                val = val * 10ULL + digit;
                ++pos_;
            }

            if (negative) {
                // val - 1 always fits, so this also yields INT64_MIN without the macro.
                out = val == 0 ? 0 : -static_cast<int64_t>(val - 1ULL) - 1;
            } else {
                out = static_cast<int64_t>(val);
            }
        }

        // Card fields are integers: a fraction or exponent is a type error, not something to truncate.
        if (pos_ < len_ && (src_[pos_] == '.' || src_[pos_] == 'e' || src_[pos_] == 'E')) {
            return fail("Expected an integer, got a fractional number");
        }

        return true;
    }

    bool parseIntField(int &out)
    {
        int64_t val = 0;
        if (!parseInteger(val)) {
            return false;
        }
        if (val < -2147483647LL - 1 || val > 2147483647LL) {
            return fail("Integer field out of range");
        }
        out = static_cast<int>(val);
        return true;
    }

    // Validates any JSON number (fraction/exponent, any magnitude) without converting it.
    bool skipNumber()
    {
        if (pos_ < len_ && src_[pos_] == '-') {
            ++pos_;
        }
        if (pos_ >= len_ || src_[pos_] < '0' || src_[pos_] > '9') {
            return fail("Expected digit in number");
        }
        if (src_[pos_] == '0') {
            ++pos_;
        } else {
            while (pos_ < len_ && src_[pos_] >= '0' && src_[pos_] <= '9') {
                ++pos_;
            }
        }
        if (pos_ < len_ && src_[pos_] == '.') {
            ++pos_;
            if (pos_ >= len_ || src_[pos_] < '0' || src_[pos_] > '9') {
                return fail("Expected digit after decimal point");
            }
            while (pos_ < len_ && src_[pos_] >= '0' && src_[pos_] <= '9') {
                ++pos_;
            }
        }
        if (pos_ < len_ && (src_[pos_] == 'e' || src_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < len_ && (src_[pos_] == '+' || src_[pos_] == '-')) {
                ++pos_;
            }
            if (pos_ >= len_ || src_[pos_] < '0' || src_[pos_] > '9') {
                return fail("Expected digit in exponent");
            }
            while (pos_ < len_ && src_[pos_] >= '0' && src_[pos_] <= '9') {
                ++pos_;
            }
        }
        return true;
    }

    // Consumes a JSON null if it is the next token. Optional fields given as null keep their default.
    bool consumeNull()
    {
        skipWhitespace();
        if (pos_ + 4 <= len_ && src_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
            return true;
        }
        return false;
    }

    bool skipValue(int depth)
    {
        if (depth > kMaxNestingDepth) {
            return fail("JSON exceeds maximum nesting depth");
        }
        skipWhitespace();
        if (pos_ >= len_) {
            return fail("Unexpected end of input while skipping value");
        }

        char c = src_[pos_];
        if (c == '"') {
            std::string dummy;
            return parseString(dummy);
        }
        if (c == '{') {
            ++pos_;
            skipWhitespace();
            if (consume('}')) {
                return true;
            }
            while (true) {
                std::string key;
                if (!parseString(key)) {
                    return false;
                }
                if (!consume(':')) {
                    return fail("Expected ':' after key in object");
                }
                if (!skipValue(depth + 1)) {
                    return false;
                }
                skipWhitespace();
                if (consume('}')) {
                    return true;
                }
                if (!consume(',')) {
                    return fail("Expected ',' or '}' in object");
                }
            }
        }
        if (c == '[') {
            ++pos_;
            skipWhitespace();
            if (consume(']')) {
                return true;
            }
            while (true) {
                if (!skipValue(depth + 1)) {
                    return false;
                }
                skipWhitespace();
                if (consume(']')) {
                    return true;
                }
                if (!consume(',')) {
                    return fail("Expected ',' or ']' in array");
                }
            }
        }
        if (c == 't') {
            if (pos_ + 4 <= len_ && src_.compare(pos_, 4, "true") == 0) {
                pos_ += 4;
                return true;
            }
            return fail("Expected 'true'");
        }
        if (c == 'f') {
            if (pos_ + 5 <= len_ && src_.compare(pos_, 5, "false") == 0) {
                pos_ += 5;
                return true;
            }
            return fail("Expected 'false'");
        }
        if (c == 'n') {
            if (pos_ + 4 <= len_ && src_.compare(pos_, 4, "null") == 0) {
                pos_ += 4;
                return true;
            }
            return fail("Expected 'null'");
        }
        if (c == '-' || (c >= '0' && c <= '9')) {
            return skipNumber();
        }

        return fail("Unexpected character while parsing value");
    }

private:
    const std::string &src_;
    std::size_t pos_;
    std::size_t len_;
    std::string error_;
};

bool parseColorHex(const std::string &str, uint32_t &colorArgb)
{
    if (str.empty() || str[0] != '#') {
        return false;
    }
    std::size_t hexLen = str.size() - 1;
    if (hexLen != 8 && hexLen != 6) {
        return false;
    }

    uint32_t val = 0;
    for (std::size_t i = 1; i < str.size(); ++i) {
        char c = str[i];
        val <<= 4;
        if (c >= '0' && c <= '9') {
            val |= static_cast<uint32_t>(c - '0');
        } else if (c >= 'a' && c <= 'f') {
            val |= static_cast<uint32_t>(10 + (c - 'a'));
        } else if (c >= 'A' && c <= 'F') {
            val |= static_cast<uint32_t>(10 + (c - 'A'));
        } else {
            return false;
        }
    }

    if (hexLen == 6) {
        colorArgb = 0xFF000000u | val;
    } else {
        colorArgb = val;
    }
    return true;
}

bool parseHistoryEntry(JsonParser &p, PointsTransaction &entry, int depth)
{
    if (depth > kMaxNestingDepth) {
        return p.fail("JSON exceeds maximum nesting depth");
    }
    if (!p.consume('{')) {
        return p.fail("Expected '{' for points history entry");
    }
    entry.id = 0;
    entry.cardId = 0;
    entry.delta = 0;
    entry.balanceAfter = 0;
    entry.createdAt = 0;
    entry.note.clear();
    if (p.consume('}')) {
        return true;
    }
    while (true) {
        std::string key;
        if (!p.parseString(key)) {
            return false;
        }
        if (!p.consume(':')) {
            return p.fail("Expected ':' after points history key");
        }
        if (p.consumeNull()) {
            // keep default
        } else if (key == "delta") {
            if (!p.parseInteger(entry.delta)) return false;
        } else if (key == "balanceAfter") {
            if (!p.parseInteger(entry.balanceAfter)) return false;
        } else if (key == "createdAt") {
            if (!p.parseInteger(entry.createdAt)) return false;
        } else if (key == "note") {
            if (!p.parseString(entry.note)) return false;
        } else {
            if (!p.skipValue(depth + 1)) return false;
        }
        if (p.consume('}')) {
            return true;
        }
        if (!p.consume(',')) {
            return p.fail("Expected ',' or '}' in points history entry");
        }
    }
}

bool parseHistoryArray(JsonParser &p, std::vector<PointsTransaction> &history, int depth)
{
    if (!p.consume('[')) {
        return p.fail("Expected '[' for pointsHistory");
    }
    history.clear();
    if (p.consume(']')) {
        return true;
    }
    while (true) {
        PointsTransaction entry;
        if (!parseHistoryEntry(p, entry, depth + 1)) {
            return false;
        }
        history.push_back(entry);
        if (p.consume(']')) {
            return true;
        }
        if (!p.consume(',')) {
            return p.fail("Expected ',' or ']' in pointsHistory");
        }
    }
}

bool parseCardObject(JsonParser &p, Card &card, std::vector<PointsTransaction> &history, int depth,
                     std::vector<std::string> &warnings)
{
    if (depth > kMaxNestingDepth) {
        return p.fail("JSON exceeds maximum nesting depth");
    }
    if (!p.consume('{')) {
        return p.fail("Expected '{' for card object");
    }

    card = Card();
    history.clear();

    if (p.consume('}')) {
        return true;
    }

    while (true) {
        std::string key;
        if (!p.parseString(key)) {
            return false;
        }
        if (!p.consume(':')) {
            return p.fail("Expected ':' after card key");
        }

        if (p.consumeNull()) {
            // An explicit null keeps the Card() default, same as a missing key.
        } else if (key == "kind") {
            if (!p.parseIntField(card.kind)) return false;
        } else if (key == "name") {
            if (!p.parseString(card.name)) return false;
        } else if (key == "issuer") {
            if (!p.parseString(card.issuer)) return false;
        } else if (key == "number") {
            if (!p.parseString(card.number)) return false;
        } else if (key == "format") {
            std::string fmtStr;
            if (!p.parseString(fmtStr)) return false;
            card.format = barcodeFormatFromString(fmtStr);
            if (card.format == BarcodeUnknown && !fmtStr.empty() && fmtStr != "unknown") {
                warnings.push_back("Unknown barcode format \"" + fmtStr + "\"");
            }
        } else if (key == "color") {
            std::string colStr;
            if (!p.parseString(colStr)) return false;
            uint32_t argb = 0;
            if (parseColorHex(colStr, argb)) {
                card.colorArgb = argb;
            } else {
                warnings.push_back("Invalid colour \"" + colStr + "\", using default");
            }
        } else if (key == "points") {
            if (!p.parseInteger(card.points)) return false;
        } else if (key == "website") {
            if (!p.parseString(card.website)) return false;
        } else if (key == "notes") {
            if (!p.parseString(card.notes)) return false;
        } else if (key == "sortOrder") {
            if (!p.parseIntField(card.sortOrder)) return false;
        } else if (key == "useCount") {
            if (!p.parseIntField(card.useCount)) return false;
        } else if (key == "createdAt") {
            if (!p.parseInteger(card.createdAt)) return false;
        } else if (key == "updatedAt") {
            if (!p.parseInteger(card.updatedAt)) return false;
        } else if (key == "pointsHistory") {
            if (!parseHistoryArray(p, history, depth + 1)) return false;
        } else {
            // Forward compatibility: ignore unknown keys
            if (!p.skipValue(depth + 1)) return false;
        }

        if (p.consume('}')) {
            return true;
        }
        if (!p.consume(',')) {
            return p.fail("Expected ',' or '}' in card object");
        }
    }
}

} // namespace

std::string writeBackup(const std::vector<Card> &cards, int64_t exportedAt)
{
    return writeBackup(cards, std::vector<std::vector<PointsTransaction> >(), exportedAt);
}

std::string writeBackup(const std::vector<Card> &cards,
                        const std::vector<std::vector<PointsTransaction> > &histories,
                        int64_t exportedAt)
{
    std::string out;
    out.reserve(256 + cards.size() * 256);

    out.append("{\"format\":\"bb-wallet-backup\",\"version\":1,\"exportedAt\":");
    appendInt64(out, exportedAt);
    out.append(",\"cards\":[");

    for (std::size_t i = 0; i < cards.size(); ++i) {
        if (i > 0) {
            out.push_back(',');
        }
        const Card &c = cards[i];
        out.append("{\"kind\":");
        appendInt64(out, c.kind);
        out.append(",\"name\":");
        appendJsonString(out, c.name);
        out.append(",\"issuer\":");
        appendJsonString(out, c.issuer);
        out.append(",\"number\":");
        appendJsonString(out, c.number);
        out.append(",\"format\":");
        appendJsonString(out, barcodeFormatToString(c.format));
        out.append(",\"color\":");
        appendHexColor(out, c.colorArgb);
        out.append(",\"points\":");
        appendInt64(out, c.points);
        out.append(",\"website\":");
        appendJsonString(out, c.website);
        out.append(",\"notes\":");
        appendJsonString(out, c.notes);
        out.append(",\"sortOrder\":");
        appendInt64(out, c.sortOrder);
        out.append(",\"useCount\":");
        appendInt64(out, c.useCount);
        out.append(",\"createdAt\":");
        appendInt64(out, c.createdAt);
        out.append(",\"updatedAt\":");
        appendInt64(out, c.updatedAt);
        if (i < histories.size() && !histories[i].empty()) {
            const std::vector<PointsTransaction> &h = histories[i];
            out.append(",\"pointsHistory\":[");
            for (std::size_t k = 0; k < h.size(); ++k) {
                if (k > 0) {
                    out.push_back(',');
                }
                out.append("{\"delta\":");
                appendInt64(out, h[k].delta);
                out.append(",\"balanceAfter\":");
                appendInt64(out, h[k].balanceAfter);
                out.append(",\"createdAt\":");
                appendInt64(out, h[k].createdAt);
                out.append(",\"note\":");
                appendJsonString(out, h[k].note);
                out.push_back('}');
            }
            out.push_back(']');
        }
        out.push_back('}');
    }

    out.append("]}");
    return out;
}

BackupReadResult readBackup(const std::string &json)
{
    BackupReadResult result;
    if (json.empty()) {
        result.ok = false;
        result.error = "Empty input";
        return result;
    }

    JsonParser p(json);
    if (!p.consume('{')) {
        result.ok = false;
        result.error = p.error().empty() ? "Expected root '{'" : p.error();
        return result;
    }

    std::string formatTag;
    bool hasFormat = false;
    int64_t versionVal = 0;
    bool hasVersion = false;
    bool hasCards = false;

    if (p.consume('}')) {
        result.ok = false;
        result.error = "Missing required format tag and version";
        return result;
    }

    while (true) {
        std::string key;
        if (!p.parseString(key)) {
            result.ok = false;
            result.error = p.error();
            return result;
        }
        if (!p.consume(':')) {
            result.ok = false;
            result.error = "Expected ':' after root key";
            return result;
        }

        if (key == "format") {
            if (!p.parseString(formatTag)) {
                result.ok = false;
                result.error = p.error();
                return result;
            }
            hasFormat = true;
        } else if (key == "version") {
            if (!p.parseInteger(versionVal)) {
                result.ok = false;
                result.error = p.error();
                return result;
            }
            hasVersion = true;
        } else if (key == "cards") {
            if (!p.consume('[')) {
                result.ok = false;
                result.error = "Expected '[' for cards array";
                return result;
            }
            hasCards = true;
            if (!p.consume(']')) {
                while (true) {
                    Card card;
                    std::vector<PointsTransaction> history;
                    if (!parseCardObject(p, card, history, 1, result.warnings)) {
                        result.ok = false;
                        result.error = p.error();
                        return result;
                    }
                    result.cards.push_back(card);
                    result.pointsHistories.push_back(history);
                    if (p.consume(']')) {
                        break;
                    }
                    if (!p.consume(',')) {
                        result.ok = false;
                        result.error = "Expected ',' or ']' in cards array";
                        return result;
                    }
                }
            }
        } else {
            // Forward compatibility: ignore unknown root keys
            if (!p.skipValue(1)) {
                result.ok = false;
                result.error = p.error();
                return result;
            }
        }

        if (p.consume('}')) {
            break;
        }
        if (!p.consume(',')) {
            result.ok = false;
            result.error = "Expected ',' or '}' in root object";
            return result;
        }
    }

    // Must not have trailing non-whitespace characters
    if (p.hasMore()) {
        result.ok = false;
        result.error = "Trailing characters after JSON root";
        return result;
    }

    if (!hasFormat || formatTag != "bb-wallet-backup") {
        result.ok = false;
        result.error = "Invalid or missing format tag";
        return result;
    }

    if (!hasVersion || versionVal < 1) {
        result.ok = false;
        result.error = "Missing or invalid backup version";
        return result;
    }

    if (versionVal > 1) {
        result.ok = false;
        result.error = "Unsupported future backup version";
        return result;
    }

    if (!hasCards) {
        result.warnings.push_back("No cards array found in backup");
    }

    result.version = static_cast<int>(versionVal);
    result.ok = true;
    return result;
}

} // namespace wallet
