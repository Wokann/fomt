#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Bytes = std::vector<std::uint8_t>;

std::string Trim(const std::string &value)
{
    const auto first = value.find_first_not_of(" \t");
    if (first == std::string::npos)
        return "";

    const auto last = value.find_last_not_of(" \t");
    return value.substr(first, last - first + 1);
}

bool IsHexDigit(char value)
{
    return std::isxdigit(static_cast<unsigned char>(value)) != 0;
}

std::uint8_t ParseHexByte(char high, char low)
{
    const std::string text{high, low};
    return static_cast<std::uint8_t>(std::stoul(text, nullptr, 16));
}

std::string HexByte(std::uint8_t value)
{
    static constexpr char kDigits[] = "0123456789ABCDEF";
    std::string result = "00";
    result[0] = kDigits[value >> 4];
    result[1] = kDigits[value & 0x0F];
    return result;
}

std::string HexWord(std::uint16_t value)
{
    return HexByte(static_cast<std::uint8_t>(value >> 8))
        + HexByte(static_cast<std::uint8_t>(value));
}

std::string ReadTextFile(const std::filesystem::path &path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        throw std::runtime_error("cannot read '" + path.string() + "'");

    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

Bytes ReadBinaryFile(const std::filesystem::path &path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        throw std::runtime_error("cannot read '" + path.string() + "'");

    return Bytes(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
}

void EnsureParentDirectory(const std::filesystem::path &path)
{
    const auto parent = path.parent_path();
    if (!parent.empty())
        std::filesystem::create_directories(parent);
}

void WriteTextFile(const std::filesystem::path &path, const std::string &contents)
{
    EnsureParentDirectory(path);
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
    output << contents;
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
}

void WriteBinaryFile(const std::filesystem::path &path, const Bytes &contents)
{
    EnsureParentDirectory(path);
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
    output.write(reinterpret_cast<const char *>(contents.data()), static_cast<std::streamsize>(contents.size()));
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
}

bool IsMacroNameStart(char value)
{
    return value == '_' || std::isalpha(static_cast<unsigned char>(value)) != 0;
}

bool IsMacroNameContinue(char value)
{
    return value == '_' || std::isalnum(static_cast<unsigned char>(value)) != 0;
}

std::set<std::string> RegionDefines(const std::string &region)
{
    std::string normalized;
    normalized.reserve(region.size());
    for (char value : region)
        normalized += static_cast<char>(std::toupper(static_cast<unsigned char>(value)));

    if (normalized != "JP" && normalized != "US" && normalized != "EU" && normalized != "DE")
        throw std::runtime_error("unsupported charmap region '" + region
            + "'; expected JP, US, EU, or DE");
    return { "REGION_" + normalized };
}

std::string LineError(std::size_t number, const std::string &message)
{
    return "line " + std::to_string(number) + ": " + message;
}

class CharmapConditionParser {
public:
    CharmapConditionParser(const std::string &source, const std::set<std::string> &defines,
        std::size_t line_number)
        : source_(source), defines_(defines), line_number_(line_number)
    {
    }

    bool Parse()
    {
        const bool value = ParseOr();
        SkipWhitespace();
        if (offset_ != source_.size())
            throw std::runtime_error(LineError(line_number_, "unexpected condition text '"
                + source_.substr(offset_) + "'"));
        return value;
    }

private:
    bool ParseOr()
    {
        bool value = ParseAnd();
        while (Consume("||")) {
            const bool right = ParseAnd();
            value = value || right;
        }
        return value;
    }

    bool ParseAnd()
    {
        bool value = ParseUnary();
        while (Consume("&&")) {
            const bool right = ParseUnary();
            value = value && right;
        }
        return value;
    }

    bool ParseUnary()
    {
        if (Consume("!"))
            return !ParseUnary();
        if (Consume("(")) {
            const bool value = ParseOr();
            if (!Consume(")"))
                throw std::runtime_error(LineError(line_number_, "missing ')' in condition"));
            return value;
        }
        if (ConsumeWord("defined")) {
            const bool parenthesized = Consume("(");
            const std::string name = ParseMacroName();
            if (parenthesized && !Consume(")"))
                throw std::runtime_error(LineError(line_number_, "missing ')' after defined"));
            return defines_.count(name) != 0;
        }
        return defines_.count(ParseMacroName()) != 0;
    }

    std::string ParseMacroName()
    {
        SkipWhitespace();
        if (offset_ == source_.size() || !IsMacroNameStart(source_[offset_]))
            throw std::runtime_error(LineError(line_number_, "expected macro name"));
        const std::size_t start = offset_++;
        while (offset_ < source_.size() && IsMacroNameContinue(source_[offset_]))
            ++offset_;
        return source_.substr(start, offset_ - start);
    }

    bool Consume(const std::string_view token)
    {
        SkipWhitespace();
        if (source_.compare(offset_, token.size(), token) != 0)
            return false;
        offset_ += token.size();
        return true;
    }

    bool ConsumeWord(const std::string_view token)
    {
        SkipWhitespace();
        if (source_.compare(offset_, token.size(), token) != 0)
            return false;
        const std::size_t after = offset_ + token.size();
        if (after < source_.size() && IsMacroNameContinue(source_[after]))
            return false;
        offset_ = after;
        return true;
    }

    void SkipWhitespace()
    {
        while (offset_ < source_.size()
            && std::isspace(static_cast<unsigned char>(source_[offset_])) != 0)
            ++offset_;
    }

    const std::string &source_;
    const std::set<std::string> &defines_;
    std::size_t line_number_;
    std::size_t offset_ = 0;
};

enum class CharmapDirective {
    None,
    If,
    Ifdef,
    Ifndef,
    Elif,
    Else,
    Endif,
};

CharmapDirective ReadCharmapDirective(const std::string &trimmed, std::string *arguments)
{
    if (trimmed.empty() || trimmed.front() != '#')
        return CharmapDirective::None;

    std::size_t at = 1;
    while (at < trimmed.size() && (trimmed[at] == ' ' || trimmed[at] == '\t'))
        ++at;
    const std::size_t start = at;
    while (at < trimmed.size() && std::isalpha(static_cast<unsigned char>(trimmed[at])) != 0)
        ++at;
    const std::string name = trimmed.substr(start, at - start);
    *arguments = Trim(trimmed.substr(at));

    if (name == "if")
        return CharmapDirective::If;
    if (name == "ifdef")
        return CharmapDirective::Ifdef;
    if (name == "ifndef")
        return CharmapDirective::Ifndef;
    if (name == "elif")
        return CharmapDirective::Elif;
    if (name == "else")
        return CharmapDirective::Else;
    if (name == "endif")
        return CharmapDirective::Endif;
    return CharmapDirective::None;
}

struct CharmapConditional {
    std::size_t line_number;
    bool parent_active;
    bool branch_taken;
    bool active;
    bool saw_else;
};

class Charmap {
public:
    static Charmap Parse(const std::string &source,
        const std::set<std::string> &defines = {})
    {
        Charmap result;
        std::istringstream lines(source);
        std::string line;
        std::size_t line_number = 0;
        std::vector<CharmapConditional> conditionals;

        while (std::getline(lines, line)) {
            ++line_number;
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            const std::string trimmed = Trim(line);
            const bool parent_active = conditionals.empty() || conditionals.back().active;
            std::string arguments;
            const CharmapDirective directive = ReadCharmapDirective(trimmed, &arguments);
            if (directive != CharmapDirective::None) {
                switch (directive) {
                case CharmapDirective::If: {
                    const bool condition = CharmapConditionParser(arguments, defines, line_number).Parse();
                    conditionals.push_back({ line_number, parent_active, condition,
                        parent_active && condition, false });
                    break;
                }
                case CharmapDirective::Ifdef:
                case CharmapDirective::Ifndef: {
                    if (arguments.empty() || !IsMacroNameStart(arguments.front())
                        || !std::all_of(arguments.begin() + 1, arguments.end(), IsMacroNameContinue)) {
                        throw std::runtime_error(LineError(line_number, "expected macro name"));
                    }
                    const bool condition = (defines.count(arguments) != 0)
                        == (directive == CharmapDirective::Ifdef);
                    conditionals.push_back({ line_number, parent_active, condition,
                        parent_active && condition, false });
                    break;
                }
                case CharmapDirective::Elif: {
                    if (conditionals.empty())
                        throw std::runtime_error(LineError(line_number, "unmatched #elif"));
                    CharmapConditional &conditional = conditionals.back();
                    if (conditional.saw_else)
                        throw std::runtime_error(LineError(line_number, "#elif after #else"));
                    const bool condition = CharmapConditionParser(arguments, defines, line_number).Parse();
                    conditional.active = conditional.parent_active && !conditional.branch_taken && condition;
                    conditional.branch_taken = conditional.branch_taken || condition;
                    break;
                }
                case CharmapDirective::Else: {
                    if (!arguments.empty())
                        throw std::runtime_error(LineError(line_number, "#else does not take arguments"));
                    if (conditionals.empty())
                        throw std::runtime_error(LineError(line_number, "unmatched #else"));
                    CharmapConditional &conditional = conditionals.back();
                    if (conditional.saw_else)
                        throw std::runtime_error(LineError(line_number, "duplicate #else"));
                    conditional.saw_else = true;
                    conditional.active = conditional.parent_active && !conditional.branch_taken;
                    conditional.branch_taken = true;
                    break;
                }
                case CharmapDirective::Endif:
                    if (!arguments.empty())
                        throw std::runtime_error(LineError(line_number, "#endif does not take arguments"));
                    if (conditionals.empty())
                        throw std::runtime_error(LineError(line_number, "unmatched #endif"));
                    conditionals.pop_back();
                    break;
                case CharmapDirective::None:
                    break;
                }
                continue;
            }
            if (!parent_active || trimmed.empty() || trimmed.front() == '#')
                continue;

            const auto equals = line.find('=');
            if (equals == std::string::npos)
                throw std::runtime_error(LineError(line_number, "expected HEX=TEXT"));

            const std::string hex = Trim(line.substr(0, equals));
            const std::string text = line.substr(equals + 1);
            if (hex.empty() || hex.size() % 2 != 0
                || !std::all_of(hex.begin(), hex.end(), IsHexDigit)) {
                throw std::runtime_error(LineError(line_number, "invalid hexadecimal byte sequence '" + hex + "'"));
            }

            // Mary-style tables use an empty right-hand side for unassigned slots.
            if (text.empty())
                continue;

            Bytes bytes;
            bytes.reserve(hex.size() / 2);
            for (std::size_t at = 0; at < hex.size(); at += 2)
                bytes.push_back(ParseHexByte(hex[at], hex[at + 1]));

            if (std::find(bytes.begin(), bytes.end(), 0) != bytes.end()) {
                throw std::runtime_error(LineError(
                    line_number, "00 is reserved for the FOMT string terminator"));
            }
            if (result.decode_.count(bytes) != 0)
                throw std::runtime_error(LineError(line_number, "byte sequence '" + hex + "' is defined more than once"));

            result.max_bytes_ = std::max(result.max_bytes_, bytes.size());
            result.max_text_bytes_ = std::max(result.max_text_bytes_, text.size());
            if (bytes.size() > 1) {
                auto &lengths = result.multibyte_lengths_[bytes.front()];
                if (std::find(lengths.begin(), lengths.end(), bytes.size()) == lengths.end()) {
                    lengths.push_back(bytes.size());
                    std::sort(lengths.begin(), lengths.end());
                }
            }

            if (result.encode_.count(text) != 0)
                result.ambiguous_text_.insert(text);
            else
                result.encode_.emplace(text, bytes);
            result.decode_.emplace(std::move(bytes), text);
        }

        if (!conditionals.empty()) {
            throw std::runtime_error("unterminated conditional block opened on line "
                + std::to_string(conditionals.back().line_number));
        }

        if (result.decode_.empty())
            throw std::runtime_error("charmap does not contain any assigned entries");
        return result;
    }

    Bytes EncodeText(const std::string &source) const
    {
        Bytes output;
        std::size_t at = 0;
        while (at < source.size()) {
            if (source.compare(at, 2, "\\x") == 0) {
                if (at + 4 > source.size() || !IsHexDigit(source[at + 2]) || !IsHexDigit(source[at + 3])) {
                    throw std::runtime_error("malformed raw byte escape at byte " + std::to_string(at) + ": expected \\xNN");
                }
                const std::uint8_t byte = ParseHexByte(source[at + 2], source[at + 3]);
                output.push_back(byte);
                at += 4;
                continue;
            }

            const std::vector<std::uint8_t> *match = nullptr;
            std::size_t match_length = 0;
            for (const auto &[text, bytes] : encode_) {
                if (text.size() <= match_length || text.size() > source.size() - at)
                    continue;
                if (source.compare(at, text.size(), text) == 0) {
                    match = &bytes;
                    match_length = text.size();
                }
            }

            if (match == nullptr) {
                const std::size_t snippet_length = std::min<std::size_t>(4, source.size() - at);
                throw std::runtime_error(
                    "source text contains an unmapped sequence at byte " + std::to_string(at)
                    + ": '" + source.substr(at, snippet_length) + "'");
            }
            output.insert(output.end(), match->begin(), match->end());
            at += match_length;
        }
        return output;
    }

    std::vector<std::uint16_t> EncodeGlyphWords(const std::string &source) const
    {
        std::vector<std::uint16_t> output;
        std::size_t at = 0;
        while (at < source.size()) {
            if (source.compare(at, 2, "\\x") == 0) {
                if (at + 4 > source.size() || !IsHexDigit(source[at + 2]) || !IsHexDigit(source[at + 3])) {
                    throw std::runtime_error("malformed raw byte escape at byte " + std::to_string(at)
                        + ": expected \\xNN");
                }
                output.push_back(ParseHexByte(source[at + 2], source[at + 3]));
                at += 4;
                continue;
            }

            const std::vector<std::uint8_t> *match = nullptr;
            std::size_t match_length = 0;
            for (const auto &[text, bytes] : encode_) {
                if (text.size() <= match_length || text.size() > source.size() - at)
                    continue;
                if (source.compare(at, text.size(), text) == 0) {
                    match = &bytes;
                    match_length = text.size();
                }
            }

            if (match == nullptr) {
                const std::size_t snippet_length = std::min<std::size_t>(4, source.size() - at);
                throw std::runtime_error(
                    "source text contains an unmapped sequence at byte " + std::to_string(at)
                    + ": '" + source.substr(at, snippet_length) + "'");
            }
            if (match->empty() || match->size() > 2)
                throw std::runtime_error("glyph text requires one- or two-byte charmap entries");

            const std::uint16_t word = match->size() == 1
                ? (*match)[0]
                : static_cast<std::uint16_t>((static_cast<std::uint16_t>((*match)[0]) << 8)
                    | (*match)[1]);
            output.push_back(word);
            at += match_length;
        }
        return output;
    }

    std::string DecodeText(const Bytes &source) const
    {
        std::string output;
        std::size_t at = 0;
        while (at < source.size()) {
            const std::string *match = nullptr;
            std::size_t match_length = 0;
            const std::size_t maximum = std::min(max_bytes_, source.size() - at);
            for (std::size_t count = maximum; count != 0; --count) {
                const Bytes candidate(source.begin() + static_cast<std::ptrdiff_t>(at),
                    source.begin() + static_cast<std::ptrdiff_t>(at + count));
                const auto found = decode_.find(candidate);
                if (found != decode_.end() && ambiguous_text_.count(found->second) == 0) {
                    match = &found->second;
                    match_length = count;
                    break;
                }
            }

            if (match != nullptr) {
                if (*match == "\\")
                    output += "\\x" + HexByte(source[at]);
                else
                    output += *match;
                at += match_length;
                continue;
            }

            const std::size_t raw_length = RawSequenceLength(source, at);
            for (std::size_t offset = 0; offset < raw_length; ++offset)
                output += "\\x" + HexByte(source[at + offset]);
            at += raw_length;
        }
        return output;
    }

    std::size_t EntryCount() const
    {
        return decode_.size();
    }

private:
    static std::string LineError(std::size_t number, const std::string &message)
    {
        return "charmap line " + std::to_string(number) + ": " + message;
    }

    std::size_t RawSequenceLength(const Bytes &source, std::size_t at) const
    {
        const std::size_t maximum = std::min(max_bytes_, source.size() - at);
        for (std::size_t count = maximum; count > 1; --count) {
            const Bytes candidate(source.begin() + static_cast<std::ptrdiff_t>(at),
                source.begin() + static_cast<std::ptrdiff_t>(at + count));
            if (decode_.count(candidate) != 0)
                return count;
        }

        const auto lengths = multibyte_lengths_.find(source[at]);
        if (lengths != multibyte_lengths_.end()) {
            for (const std::size_t length : lengths->second) {
                if (length <= source.size() - at)
                    return length;
            }
        }
        return 1;
    }

    std::map<Bytes, std::string> decode_;
    std::map<std::string, Bytes> encode_;
    std::set<std::string> ambiguous_text_;
    std::map<std::uint8_t, std::vector<std::size_t>> multibyte_lengths_;
    std::size_t max_bytes_ = 0;
    std::size_t max_text_bytes_ = 0;
};

bool IsValidLabel(const std::string &label)
{
    if (label.empty())
        return false;
    const auto first = static_cast<unsigned char>(label.front());
    if (!(std::isalpha(first) || label.front() == '_' || label.front() == '.'))
        return false;

    return std::all_of(label.begin() + 1, label.end(), [](char value) {
        const auto character = static_cast<unsigned char>(value);
        return std::isalnum(character) || value == '_' || value == '.';
    });
}

std::string ParseStringLiteral(const std::string &source, std::size_t line_number)
{
    const std::string literal = Trim(source);
    if (literal.size() < 2 || literal.front() != '"' || literal.back() != '"') {
        throw std::runtime_error("line " + std::to_string(line_number) + ": expected one quoted C++ string literal");
    }

    std::string output;
    for (std::size_t at = 1; at + 1 < literal.size(); ++at) {
        const char character = literal[at];
        if (character != '\\') {
            output.push_back(character);
            continue;
        }

        if (++at + 1 >= literal.size()) {
            throw std::runtime_error("line " + std::to_string(line_number) + ": trailing backslash in C++ string literal");
        }
        const char escaped = literal[at];
        if (escaped == '"' || escaped == '\\')
            output.push_back(escaped);
        else {
            // Controls such as \n and \p are intentionally resolved by the
            // selected charmap, rather than being hard-coded in this tool.
            output.push_back('\\');
            output.push_back(escaped);
        }
    }
    return output;
}

void EmitCppString(std::ostringstream &output, const std::string &declarator, const Bytes &bytes,
    const std::string &storage_class = "")
{
    output << storage_class << "char const " << declarator << " =\n";
    if (bytes.empty()) {
        output << "    \"\";\n\n";
        return;
    }

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << "    \"";
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"';
        output << (end == bytes.size() ? ";\n\n" : "\n");
    }
}

std::string GuideLineLabel(const std::string &page, std::size_t index,
    const std::string &text, bool has_fixed_title);

void EmitGuideCppString(std::ostringstream &output, const std::string &label,
    const Bytes &bytes, std::size_t alignment = 0)
{
    // agbcp treats a const char array as its initializer literal when that
    // array decays inside a later pointer table.  A first-member wrapper
    // preserves the emitted symbol address while keeping pointer tables tied
    // to the named object rather than an anonymous initializer copy.
    output << "extern ReferenceGuideTextStorage<" << (bytes.size() + 1) << "> const "
           << label;
    if (alignment != 0)
        output << " ALIGN(" << alignment << ')';
    output << " =\n{\n";
    if (bytes.empty()) {
        output << "    \"\"\n};\n\n";
        return;
    }

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << "    \"";
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"' << (end == bytes.size() ? "\n};\n\n" : "\n");
    }
}

std::string GuidePaddingLabel(const std::string &page, std::size_t index,
    const std::string &text, bool has_fixed_title)
{
    const std::string line_label = GuideLineLabel(page, index, text, has_fixed_title);
    constexpr char kTextPrefix[] = "gText_ReferenceGuide_";
    return "gReferenceGuidePadding_" + line_label.substr(sizeof(kTextPrefix) - 1) + "_Before";
}

void EmitGuidePadding(std::ostringstream &output, const std::string &label,
    std::size_t size)
{
    // A PAD directive represents verified, unreferenced original ROM fill;
    // it is deliberately not exposed as semantic game data.
    output << "// Verified unreferenced raw ROM fill.\n"
           << "extern u8 const " << label << "[] = {";
    for (std::size_t index = 0; index < size; ++index)
        output << (index == 0 ? " " : ", ") << '0';
    output << " };\n\n";
}

void EmitStaffCreditsCppString(std::ostringstream &output, const std::string &label,
    std::size_t storage_size, const Bytes &bytes)
{
    if (bytes.size() + 1 > storage_size) {
        throw std::runtime_error("staff-credit text '" + label
            + "' exceeds its aligned storage field");
    }

    // Source-derived fields include the C terminator and zero-fill up to the
    // next four-byte boundary. This output is inserted after the ordinary C
    // preprocessor, so use the compiler spelling rather than the ALIGN macro.
    output << "extern StaffCreditsTextStorage<" << storage_size << "> const " << label
           << " __attribute__((aligned(4))) =\n{\n";
    if (bytes.empty()) {
        output << "    \"\"\n};\n\n";
        return;
    }

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << "    \"";
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"' << (end == bytes.size() ? "\n};\n\n" : "\n");
    }
}

void EmitCppStringRows(std::ostringstream &output, const std::string &declarator,
    const std::vector<Bytes> &rows, const std::string &storage_class = "")
{
    output << storage_class << "char const " << declarator << " =\n{\n";
    for (std::size_t row = 0; row < rows.size(); ++row) {
        output << "    \"";
        for (const std::uint8_t byte : rows[row])
            output << "\\x" << HexByte(byte);
        output << '"' << (row + 1 == rows.size() ? "\n" : ",\n");
    }
    output << "};\n\n";
}

std::size_t SourceLineNumber(const std::string &source, std::size_t at)
{
    return 1 + static_cast<std::size_t>(std::count(source.begin(), source.begin() + at, '\n'));
}

std::size_t FindCppQuotedLiteralEnd(const std::string &source, std::size_t begin,
    std::size_t line_number)
{
    if (begin >= source.size() || source[begin] != '"') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected a quoted C++ string literal");
    }

    for (std::size_t at = begin + 1; at < source.size(); ++at) {
        if (source[at] == '\\') {
            if (++at == source.size()) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": trailing backslash in C++ string literal");
            }
            continue;
        }
        if (source[at] == '"')
            return at + 1;
    }

    throw std::runtime_error("line " + std::to_string(line_number)
        + ": unterminated C++ string literal");
}

std::size_t FindCppCharacterLiteralEnd(const std::string &source, std::size_t begin,
    std::size_t line_number)
{
    if (begin >= source.size() || source[begin] != '\'') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected a C++ character literal");
    }

    for (std::size_t at = begin + 1; at < source.size(); ++at) {
        if (source[at] == '\\') {
            if (++at == source.size()) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": trailing backslash in C++ character literal");
            }
            continue;
        }
        if (source[at] == '\'')
            return at + 1;
    }

    throw std::runtime_error("line " + std::to_string(line_number)
        + ": unterminated C++ character literal");
}

bool IsCppIdentifierCharacter(char value)
{
    const unsigned char character = static_cast<unsigned char>(value);
    return std::isalnum(character) != 0 || value == '_';
}

bool StartsCppIdentifier(const std::string &source, std::size_t at, std::string_view name)
{
    return source.compare(at, name.size(), name) == 0
        && (at == 0 || !IsCppIdentifierCharacter(source[at - 1]))
        && (at + name.size() == source.size()
            || !IsCppIdentifierCharacter(source[at + name.size()]));
}

bool IsSectionSpecifierString(const std::string &source, std::size_t quote)
{
    // A section name is compiler metadata rather than authored game text.
    // This covers both SECTION("...") before ordinary CPP and GCC's expanded
    // __attribute__((section("..."))) form after it.  It intentionally checks
    // only the immediate argument, leaving an adjacent object initializer to
    // follow the normal text-encoding path.
    std::size_t at = quote;
    while (at > 0 && std::isspace(static_cast<unsigned char>(source[at - 1])) != 0)
        --at;
    if (at == 0 || source[at - 1] != '(')
        return false;
    --at;
    while (at > 0 && std::isspace(static_cast<unsigned char>(source[at - 1])) != 0)
        --at;

    const std::size_t identifier_end = at;
    while (at > 0 && IsCppIdentifierCharacter(source[at - 1]))
        --at;
    const std::string_view identifier(source.data() + at, identifier_end - at);
    return identifier == "section" || identifier == "SECTION";
}

bool IsCppLinkageSpecifierString(const std::string &source, std::size_t quote)
{
    // `extern "C"` and `extern "C++"` are C++ grammar, rather than game
    // text.  The source pass runs after macro expansion, so this also covers
    // the project's EXTERN_C wrapper from prelude.h.
    std::size_t at = quote;
    while (at > 0 && std::isspace(static_cast<unsigned char>(source[at - 1])) != 0)
        --at;

    const std::size_t identifier_end = at;
    while (at > 0 && IsCppIdentifierCharacter(source[at - 1]))
        --at;
    return source.compare(at, identifier_end - at, "extern") == 0
        && (at == 0 || !IsCppIdentifierCharacter(source[at - 1]));
}

std::size_t FindInlineAssemblyEnd(const std::string &source, std::size_t begin)
{
    // Inline assembler strings are compiler syntax, not FOMT game text.  In
    // particular, an assembler macro may contain "\\name", which must stay a
    // literal backslash followed by name rather than becoming the FOMT \n
    // control.  Copy the complete asm(...) expression unchanged.
    std::size_t at = begin;
    if (StartsCppIdentifier(source, at, "asm"))
        at += 3;
    else if (StartsCppIdentifier(source, at, "__asm__"))
        at += 7;
    else
        return std::string::npos;

    while (at < source.size() && std::isspace(static_cast<unsigned char>(source[at])) != 0)
        ++at;
    for (;;) {
        if (StartsCppIdentifier(source, at, "volatile"))
            at += 8;
        else if (StartsCppIdentifier(source, at, "__volatile__"))
            at += 12;
        else if (StartsCppIdentifier(source, at, "goto"))
            at += 4;
        else if (StartsCppIdentifier(source, at, "__goto__"))
            at += 8;
        else
            break;
        while (at < source.size() && std::isspace(static_cast<unsigned char>(source[at])) != 0)
            ++at;
    }
    if (at == source.size() || source[at] != '(')
        return std::string::npos;

    std::size_t depth = 0;
    for (; at < source.size(); ++at) {
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            at = newline == std::string::npos ? source.size() : newline;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C/C++ block comment inside asm");
            }
            at = close + 1;
            continue;
        }
        if (source[at] == '"') {
            at = FindCppQuotedLiteralEnd(source, at, SourceLineNumber(source, at)) - 1;
            continue;
        }
        if (source[at] == '\'') {
            at = FindCppCharacterLiteralEnd(source, at, SourceLineNumber(source, at)) - 1;
            continue;
        }
        if (source[at] == '(') {
            ++depth;
        } else if (source[at] == ')' && --depth == 0) {
            return at + 1;
        }
    }
    throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, begin))
        + ": unterminated inline asm expression");
}

std::size_t FindCppDirectiveEnd(const std::string &source, std::size_t at)
{
    if (source[at] != '#')
        return std::string::npos;

    const std::size_t line_begin = source.rfind('\n', at);
    const std::size_t first_column = line_begin == std::string::npos ? 0 : line_begin + 1;
    if (!std::all_of(source.begin() + static_cast<std::ptrdiff_t>(first_column),
            source.begin() + static_cast<std::ptrdiff_t>(at), [](const char value) {
                return std::isspace(static_cast<unsigned char>(value)) != 0;
            })) {
        return std::string::npos;
    }

    const std::size_t newline = source.find('\n', at + 1);
    return newline == std::string::npos ? source.size() : newline + 1;
}

void ValidatePageBreakLayout(const std::string &source)
{
    bool previous_literal_was_page_break = false;
    std::size_t previous_page_break_line = 0;
    for (std::size_t at = 0; at < source.size();) {
        if (const std::size_t end = FindCppDirectiveEnd(source, at); end != std::string::npos) {
            at = end;
            continue;
        }
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            at = newline == std::string::npos ? source.size() : newline + 1;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C++ block comment");
            }
            at = close + 2;
            continue;
        }
        if (const std::size_t inline_asm_end = FindInlineAssemblyEnd(source, at);
            inline_asm_end != std::string::npos) {
            at = inline_asm_end;
            continue;
        }
        if (source[at] == '\'') {
            at = FindCppCharacterLiteralEnd(source, at, SourceLineNumber(source, at));
            continue;
        }
        if (source[at] != '"') {
            ++at;
            continue;
        }

        const std::size_t line_number = SourceLineNumber(source, at);
        const std::size_t end = FindCppQuotedLiteralEnd(source, at, line_number);
        const std::string text = ParseStringLiteral(source.substr(at, end - at), line_number);
        const std::size_t page_break = text.find("\\p");

        if (page_break != std::string::npos && page_break + 2 != text.size()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": \\p must end its quoted string literal");
        }
        if (previous_literal_was_page_break && text.empty()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": an empty string literal may not follow a \\p page break");
        }
        if (previous_literal_was_page_break && line_number == previous_page_break_line) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": text after \\p must start on the next source line");
        }
        previous_literal_was_page_break = page_break != std::string::npos;
        previous_page_break_line = line_number;
        at = end;
    }
}

std::string EmitInlineCppStringLiteral(const Bytes &bytes)
{
    std::ostringstream output;
    if (bytes.empty())
        return "\"\"";

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << '"';
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"';
    }
    return output.str();
}

bool ContainsNonAscii(const std::string &value)
{
    return std::any_of(value.begin(), value.end(), [](const char character) {
        return static_cast<unsigned char>(character) >= 0x80;
    });
}

Bytes EncodeCppSourceStringLiteral(const std::string &literal, const Charmap &charmap,
    std::size_t line_number)
{
    if (literal.size() < 2 || literal.front() != '"' || literal.back() != '"') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected one quoted C/C++ string literal");
    }

    // Parse only C escapes whose byte value must remain literal.  FOMT text
    // controls such as \p, \r, \n, and {Press} stay in mapped_text and are
    // resolved by charmap.txt.  In particular, C source "\\\\A" represents a
    // literal backslash plus A; the backslash must not combine with the A (or
    // a following n/p) into another FOMT control during map lookup.
    Bytes output;
    std::string mapped_text;
    const auto append_mapped = [&]() {
        if (mapped_text.empty())
            return;
        const Bytes mapped = charmap.EncodeText(mapped_text);
        output.insert(output.end(), mapped.begin(), mapped.end());
        mapped_text.clear();
    };
    const auto append_raw = [&](std::uint8_t byte) {
        append_mapped();
        output.push_back(byte);
    };

    for (std::size_t at = 1; at + 1 < literal.size(); ++at) {
        const char character = literal[at];
        if (character != '\\') {
            mapped_text.push_back(character);
            continue;
        }

        if (++at + 1 >= literal.size()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": trailing backslash in C/C++ string literal");
        }
        const char escaped = literal[at];
        switch (escaped) {
        case '\\':
            append_raw(0x5C);
            break;
        case '"':
            append_raw(0x22);
            break;
        case '\'':
            append_raw(0x27);
            break;
        case '?':
            append_raw(0x3F);
            break;
        case 'a':
            append_raw(0x07);
            break;
        case 'b':
            append_raw(0x08);
            break;
        case 'f':
            append_raw(0x0C);
            break;
        case 'v':
            append_raw(0x0B);
            break;
        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7': {
            std::uint8_t value = static_cast<std::uint8_t>(escaped - '0');
            std::size_t digits = 1;
            while (digits < 3 && at + 1 < literal.size() - 1
                && literal[at + 1] >= '0' && literal[at + 1] <= '7') {
                value = static_cast<std::uint8_t>((value << 3) | (literal[++at] - '0'));
                ++digits;
            }
            append_raw(value);
            break;
        }
        case 'x':
            if (at + 2 >= literal.size() - 1
                || !IsHexDigit(literal[at + 1]) || !IsHexDigit(literal[at + 2])) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected \\xNN raw byte escape");
            }
            append_raw(ParseHexByte(literal[at + 1], literal[at + 2]));
            at += 2;
            break;
        default:
            // This includes the project-defined \p control.  Standard \n,
            // \r, and \t are intentionally map-driven too, so their actual
            // byte spelling is centrally defined in charmap.txt.
            mapped_text.push_back('\\');
            mapped_text.push_back(escaped);
            break;
        }
    }
    append_mapped();
    return output;
}

std::vector<std::uint16_t> EncodeCppSourceGlyphLiteral(const std::string &literal,
    const Charmap &charmap, std::size_t line_number)
{
    if (literal.size() < 2 || literal.front() != '"' || literal.back() != '"') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected one quoted C/C++ string literal");
    }

    std::vector<std::uint16_t> output;
    std::string mapped_text;
    const auto append_mapped = [&]() {
        if (mapped_text.empty())
            return;
        const std::vector<std::uint16_t> mapped = charmap.EncodeGlyphWords(mapped_text);
        output.insert(output.end(), mapped.begin(), mapped.end());
        mapped_text.clear();
    };
    const auto append_raw = [&](std::uint8_t byte) {
        append_mapped();
        output.push_back(byte);
    };

    for (std::size_t at = 1; at + 1 < literal.size(); ++at) {
        const char character = literal[at];
        if (character != '\\') {
            mapped_text.push_back(character);
            continue;
        }

        if (++at + 1 >= literal.size()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": trailing backslash in C/C++ string literal");
        }
        const char escaped = literal[at];
        switch (escaped) {
        case '\\':
            append_raw(0x5C);
            break;
        case '"':
            append_raw(0x22);
            break;
        case '\'':
            append_raw(0x27);
            break;
        case '?':
            append_raw(0x3F);
            break;
        case 'a':
            append_raw(0x07);
            break;
        case 'b':
            append_raw(0x08);
            break;
        case 'f':
            append_raw(0x0C);
            break;
        case 'v':
            append_raw(0x0B);
            break;
        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7': {
            std::uint8_t value = static_cast<std::uint8_t>(escaped - '0');
            std::size_t digits = 1;
            while (digits < 3 && at + 1 < literal.size() - 1
                && literal[at + 1] >= '0' && literal[at + 1] <= '7') {
                value = static_cast<std::uint8_t>((value << 3) | (literal[++at] - '0'));
                ++digits;
            }
            append_raw(value);
            break;
        }
        case 'x':
            if (at + 2 >= literal.size() - 1
                || !IsHexDigit(literal[at + 1]) || !IsHexDigit(literal[at + 2])) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected \\xNN raw byte escape");
            }
            append_raw(ParseHexByte(literal[at + 1], literal[at + 2]));
            at += 2;
            break;
        default:
            mapped_text.push_back('\\');
            mapped_text.push_back(escaped);
            break;
        }
    }
    append_mapped();
    return output;
}

std::string EmitGlyphWordElements(const std::vector<std::uint16_t> &words)
{
    std::ostringstream output;
    for (std::size_t index = 0; index < words.size(); ++index) {
        if (index != 0)
            output << ", ";
        output << "0x" << HexWord(words[index]);
    }
    return output.str();
}

std::string EmitByteElements(const Bytes &bytes)
{
    std::ostringstream output;
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        if (index != 0)
            output << ", ";
        output << "0x" << HexByte(bytes[index]);
    }
    return output.str();
}

std::size_t SkipCppSourceTrivia(const std::string &source, std::size_t at)
{
    while (at < source.size()) {
        if (std::isspace(static_cast<unsigned char>(source[at])) != 0) {
            ++at;
        } else if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos)
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C/C++ block comment");
            at = close + 2;
        } else {
            const std::size_t previous_newline = source.rfind('\n', at);
            const std::size_t first_column = previous_newline == std::string::npos ? 0 : previous_newline + 1;
            const bool directive = source[at] == '#' && std::all_of(
                source.begin() + static_cast<std::ptrdiff_t>(first_column),
                source.begin() + static_cast<std::ptrdiff_t>(at), [](char value) {
                    return std::isspace(static_cast<unsigned char>(value)) != 0;
                });
            if (!directive && source.compare(at, 2, "//") != 0)
                break;
            const std::size_t newline = source.find('\n', at + 1);
            at = newline == std::string::npos ? source.size() : newline + 1;
        }
    }
    return at;
}

// A u8 or u16 array whose braced initializer contains quoted literals is
// authored as readable regional text.  It is not valid input for agbcp by
// itself: this generic pass lowers each literal to game-font bytes or words.
// A literal does not imply a terminator; an owning table writes a normal `0`
// element when the native data needs one.
bool TryCompileEncodedArrayInitializer(const std::string &source, const Charmap &charmap,
    std::size_t &at, std::ostringstream &output)
{
    constexpr std::string_view kConst = "const";
    constexpr std::string_view kByteType = "u8";
    constexpr std::string_view kWordType = "u16";

    std::string_view element_type;
    if (StartsCppIdentifier(source, at, kByteType)) {
        element_type = kByteType;
    } else if (StartsCppIdentifier(source, at, kWordType)) {
        element_type = kWordType;
    } else {
        return false;
    }

    // Look ahead through trivia without dropping it from the copied prefix.
    std::size_t cursor = SkipCppSourceTrivia(source, at + element_type.size());
    if (!StartsCppIdentifier(source, cursor, kConst))
        return false;
    cursor = SkipCppSourceTrivia(source, cursor + kConst.size());
    if (cursor == source.size()
        || (std::isalpha(static_cast<unsigned char>(source[cursor])) == 0 && source[cursor] != '_')) {
        return false;
    }
    do {
        ++cursor;
    } while (cursor < source.size()
        && (std::isalnum(static_cast<unsigned char>(source[cursor])) != 0 || source[cursor] == '_'));

    cursor = SkipCppSourceTrivia(source, cursor);
    if (cursor == source.size() || source[cursor] != '[')
        return false;
    do {
        const std::size_t close = source.find(']', cursor + 1);
        if (close == std::string::npos)
            throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                + ": unterminated encoded array dimension");
        cursor = SkipCppSourceTrivia(source, close + 1);
    } while (cursor < source.size() && source[cursor] == '[');

    // Attributes may follow the array declarator.  They contain no initializer
    // braces, so seek only the assignment that starts the direct array body.
    while (cursor < source.size() && source[cursor] != '=') {
        if (source[cursor] == ';' || source[cursor] == '{')
            return false;
        cursor = SkipCppSourceTrivia(source, cursor + 1);
    }
    if (cursor == source.size())
        return false;
    cursor = SkipCppSourceTrivia(source, cursor + 1);
    if (cursor == source.size() || source[cursor] != '{')
        return false;

    output << source.substr(at, cursor - at + 1);
    ++cursor;
    std::size_t brace_depth = 1;
    bool in_encoded_literal_sequence = false;
    bool after_encoded_literal = false;
    while (cursor < source.size()) {
        if (source[cursor] == '#') {
            const std::size_t previous_newline = source.rfind('\n', cursor);
            const std::size_t first_column = previous_newline == std::string::npos ? 0 : previous_newline + 1;
            if (std::all_of(source.begin() + static_cast<std::ptrdiff_t>(first_column),
                    source.begin() + static_cast<std::ptrdiff_t>(cursor), [](char value) {
                        return std::isspace(static_cast<unsigned char>(value)) != 0;
                    })) {
                const std::size_t newline = source.find('\n', cursor + 1);
                const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
                output << source.substr(cursor, end - cursor);
                cursor = end;
                continue;
            }
        }
        if (source.compare(cursor, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', cursor + 2);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(cursor, end - cursor);
            cursor = end;
            continue;
        }
        if (source.compare(cursor, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", cursor + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                    + ": unterminated C/C++ block comment");
            }
            const std::size_t end = close + 2;
            output << source.substr(cursor, end - cursor);
            cursor = end;
            continue;
        }
        if (source[cursor] == '\'') {
            if (in_encoded_literal_sequence && !after_encoded_literal) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                    + ": a direct encoded array cannot contain an empty literal sequence");
            }
            in_encoded_literal_sequence = false;
            after_encoded_literal = false;
            const std::size_t end = FindCppCharacterLiteralEnd(source, cursor,
                SourceLineNumber(source, cursor));
            output << source.substr(cursor, end - cursor);
            cursor = end;
            continue;
        }
        if (source[cursor] == '"') {
            // CPP may insert file markers between adjacent string tokens.
            // They still form one numeric initializer sequence after lowering.
            in_encoded_literal_sequence = true;
            const std::size_t line_number = SourceLineNumber(source, cursor);
            const std::size_t end = FindCppQuotedLiteralEnd(source, cursor, line_number);
            if (element_type == kWordType) {
                const std::vector<std::uint16_t> words = EncodeCppSourceGlyphLiteral(
                    source.substr(cursor, end - cursor), charmap, line_number);
                if (!words.empty()) {
                    if (after_encoded_literal)
                        output << ", ";
                    output << EmitGlyphWordElements(words);
                    after_encoded_literal = true;
                }
            } else {
                const Bytes bytes = EncodeCppSourceStringLiteral(
                    source.substr(cursor, end - cursor), charmap, line_number);
                if (!bytes.empty()) {
                    if (after_encoded_literal)
                        output << ", ";
                    output << EmitByteElements(bytes);
                    after_encoded_literal = true;
                }
            }
            cursor = end;
            continue;
        }
        if (std::isspace(static_cast<unsigned char>(source[cursor])) == 0) {
            if (in_encoded_literal_sequence && !after_encoded_literal) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                    + ": a direct encoded array cannot contain an empty literal sequence");
            }
            in_encoded_literal_sequence = false;
            after_encoded_literal = false;
        }
        if (source[cursor] == '{') {
            ++brace_depth;
        } else if (source[cursor] == '}') {
            --brace_depth;
            if (brace_depth == 0) {
                output << source[cursor++];
                at = cursor;
                return true;
            }
        }
        output << source[cursor++];
    }

    throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
        + ": unterminated direct encoded array initializer");
}

// A staff-credit sequence has deliberately non-C++ authoring syntax, but its
// lowered fields must live at a chosen physical point inside an ordinary .cc
// owner.  The normal source command receives this context only for that owner;
// all other C/C++ sources keep the same generic path.
struct StaffCreditsInlineInput {
    std::string source;
};

std::string CompileInlineStaffCredits(const StaffCreditsInlineInput &input,
    const Charmap &charmap);

bool TryCompileStaffCreditsMarker(const std::string &source, const Charmap &charmap,
    const StaffCreditsInlineInput *staff_credits, std::size_t &at,
    std::ostringstream &output)
{
    constexpr std::string_view kMarker = "FOMT_STAFF_CREDITS";
    if (!StartsCppIdentifier(source, at, kMarker))
        return false;

    std::size_t cursor = at + kMarker.size();
    while (cursor < source.size()
        && std::isspace(static_cast<unsigned char>(source[cursor])) != 0) {
        ++cursor;
    }
    if (cursor == source.size() || source[cursor] != '(')
        return false;
    ++cursor;
    while (cursor < source.size()
        && std::isspace(static_cast<unsigned char>(source[cursor])) != 0) {
        ++cursor;
    }
    if (cursor == source.size() || source[cursor] != ')') {
        throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
            + ": FOMT_STAFF_CREDITS takes no arguments");
    }
    ++cursor;
    while (cursor < source.size()
        && std::isspace(static_cast<unsigned char>(source[cursor])) != 0) {
        ++cursor;
    }
    if (cursor == source.size() || source[cursor] != ';') {
        throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
            + ": FOMT_STAFF_CREDITS must end with ';'");
    }
    if (staff_credits == nullptr) {
        throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
            + ": FOMT_STAFF_CREDITS requires its regional source");
    }

    output << CompileInlineStaffCredits(*staff_credits, charmap);
    at = cursor + 1;
    return true;
}

std::string CompileCppSourceText(const std::string &source, const Charmap &charmap,
    const StaffCreditsInlineInput *staff_credits = nullptr)
{
    // This is deliberately a lexical source pass, not a C++ parser.  It runs
    // after the ordinary C preprocessor in the ROM build, so included .h/.hh
    // text is present in the same stream as its owning .c/.cc translation
    // unit.  Everything other than quoted string tokens is copied verbatim:
    // section attributes, ALIGN(n), structure initializers, and pointer tables
    // therefore retain normal C/C++ semantics.
    ValidatePageBreakLayout(source);

    std::ostringstream output;
    for (std::size_t at = 0; at < source.size();) {
        // Keep CPP line markers and source directives intact. The compiler
        // needs the original file boundaries for interface/implementation
        // pragmas; header/source input before CPP also retains its directives.
        if (const std::size_t end = FindCppDirectiveEnd(source, at); end != std::string::npos) {
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C/C++ block comment");
            }
            const std::size_t end = close + 2;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (const std::size_t inline_asm_end = FindInlineAssemblyEnd(source, at);
            inline_asm_end != std::string::npos) {
            output << source.substr(at, inline_asm_end - at);
            at = inline_asm_end;
            continue;
        }
        if (source[at] == '\'') {
            const std::size_t end = FindCppCharacterLiteralEnd(source, at,
                SourceLineNumber(source, at));
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (TryCompileEncodedArrayInitializer(source, charmap, at, output))
            continue;
        if (TryCompileStaffCreditsMarker(source, charmap, staff_credits, at, output))
            continue;
        if (source[at] != '"') {
            output << source[at++];
            continue;
        }

        const std::size_t line_number = SourceLineNumber(source, at);
        const std::size_t end = FindCppQuotedLiteralEnd(source, at, line_number);
        const std::string literal = source.substr(at, end - at);
        if (IsSectionSpecifierString(source, at) || IsCppLinkageSpecifierString(source, at)) {
            output << literal;
            at = end;
            continue;
        }
        try {
            output << EmitInlineCppStringLiteral(
                EncodeCppSourceStringLiteral(literal, charmap, line_number));
        } catch (const std::runtime_error &error) {
            // Host/compiler implementation strings may use a standard C escape
            // for which FOMT has no text control.  Preserve those unchanged.
            // A UTF-8 source character, however, must never reach agbcp
            // unconverted: it is necessarily authored regional game text.
            if (ContainsNonAscii(literal)) {
                throw std::runtime_error("source text at line " + std::to_string(line_number)
                    + ": " + error.what());
            }
            output << literal;
        }
        at = end;
    }
    return output.str();
}

bool HasStructuredTextInitializer(const std::string &source)
{
    std::istringstream lines(source);
    std::string line;
    while (std::getline(lines, line)) {
        const std::string trimmed = Trim(line);
        if (trimmed.empty() || trimmed.rfind("//", 0) == 0 || trimmed[0] == '#')
            continue;
        if (trimmed.rfind("char const ", 0) == 0
            || trimmed.rfind("extern char const ", 0) == 0) {
            continue;
        }
        const std::size_t equals = trimmed.find('=');
        if (equals != std::string::npos && trimmed.find('{', equals + 1) != std::string::npos)
            return true;
    }
    return false;
}

std::string CompileCppStructuredTextSource(const std::string &source, const Charmap &charmap)
{
    std::ostringstream output;
    output << "// Generated by fomt-text.  Do not edit.\n\n";

    std::size_t brace_depth = 0;
    bool direct_text_declaration = false;
    bool direct_text_initializer = false;
    bool encoded_text = false;
    for (std::size_t at = 0; at < source.size();) {
        const std::size_t line_begin = source.rfind('\n', at);
        const std::size_t first_column = line_begin == std::string::npos ? 0 : line_begin + 1;
        const bool after_line_whitespace = std::all_of(
            source.begin() + static_cast<std::ptrdiff_t>(first_column),
            source.begin() + static_cast<std::ptrdiff_t>(at), [](char value) {
                return std::isspace(static_cast<unsigned char>(value)) != 0;
            });
        if (after_line_whitespace && source.compare(at, sizeof("char const ") - 1, "char const ") == 0)
            direct_text_declaration = true;
        if (source[at] == '#'
            && after_line_whitespace) {
            const std::size_t newline = source.find('\n', at + 1);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C++ block comment");
            }
            const std::size_t end = close + 2;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source[at] == '"') {
            const std::size_t line_number = SourceLineNumber(source, at);
            const std::size_t end = FindCppQuotedLiteralEnd(source, at, line_number);
            if (brace_depth == 0 && !direct_text_initializer) {
                output << source.substr(at, end - at);
            } else {
                Bytes bytes;
                try {
                    bytes = charmap.EncodeText(ParseStringLiteral(source.substr(at, end - at), line_number));
                } catch (const std::runtime_error &error) {
                    throw std::runtime_error("structured text at line "
                        + std::to_string(line_number) + ": " + error.what());
                }
                output << EmitInlineCppStringLiteral(bytes);
                encoded_text = true;
            }
            at = end;
            continue;
        }
        if (source[at] == '\'') {
            const std::size_t end = FindCppCharacterLiteralEnd(source, at, SourceLineNumber(source, at));
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source[at] == '{') {
            ++brace_depth;
        } else if (source[at] == '}') {
            if (brace_depth == 0) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unmatched closing brace in structured text source");
            }
            --brace_depth;
        } else if (source[at] == '=' && direct_text_declaration) {
            direct_text_initializer = true;
        } else if (source[at] == ';' && direct_text_declaration) {
            direct_text_declaration = false;
            direct_text_initializer = false;
        }
        output << source[at++];
    }

    if (brace_depth != 0)
        throw std::runtime_error("structured text source has an unmatched opening brace");
    if (!encoded_text)
        throw std::runtime_error("structured text source has no string literal inside an initializer");
    return output.str();
}

std::size_t ParsePositiveDecimal(const std::string &source, std::size_t line_number,
    const std::string &description)
{
    if (source.empty() || !std::all_of(source.begin(), source.end(), [](char value) {
            return std::isdigit(static_cast<unsigned char>(value)) != 0;
        })) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": " + description + " must be a positive decimal integer");
    }

    const std::size_t value = static_cast<std::size_t>(std::stoul(source));
    if (value == 0) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": " + description + " must be greater than zero");
    }
    return value;
}

struct TextDeclarator {
    std::string label;
    std::string emitted;
    std::string storage_class;
    bool is_fixed_width = false;
    std::size_t fixed_width = 0;
    bool is_fixed_rows = false;
    std::size_t row_count = 0;
    std::size_t row_width = 0;
};

TextDeclarator ParseTextDeclarator(const std::string &source, std::size_t line_number)
{
    const std::size_t first_open = source.find('[');
    if (first_open == std::string::npos) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": text declaration must use a char array");
    }

    TextDeclarator result;
    result.label = Trim(source.substr(0, first_open));
    if (!IsValidLabel(result.label)) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": invalid text label '" + result.label + "'");
    }

    const std::size_t first_close = source.find(']', first_open + 1);
    if (first_close == std::string::npos) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": unterminated first array dimension");
    }

    const std::string first_dimension = Trim(source.substr(first_open + 1, first_close - first_open - 1));
    std::size_t after_dimensions = first_close + 1;
    if (first_dimension.empty()) {
        const std::string attributes = Trim(source.substr(after_dimensions));
        result.emitted = result.label + "[]" + (attributes.empty() ? "" : " " + attributes);
        return result;
    }

    const std::size_t first_width = ParsePositiveDecimal(first_dimension, line_number, "fixed text width");
    if (after_dimensions >= source.size() || source[after_dimensions] != '[') {
        result.is_fixed_width = true;
        result.fixed_width = first_width;
        const std::string attributes = Trim(source.substr(after_dimensions));
        result.emitted = result.label + "[" + std::to_string(result.fixed_width) + "]"
            + (attributes.empty() ? "" : " " + attributes);
        return result;
    }
    const std::size_t second_close = source.find(']', after_dimensions + 1);
    if (second_close == std::string::npos) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": unterminated fixed-row width");
    }

    result.row_count = first_width;
    result.row_width = ParsePositiveDecimal(
        Trim(source.substr(after_dimensions + 1, second_close - after_dimensions - 1)),
        line_number, "fixed-row width");
    result.is_fixed_rows = true;
    const std::string attributes = Trim(source.substr(second_close + 1));
    result.emitted = result.label + "[" + std::to_string(result.row_count) + "]["
        + std::to_string(result.row_width) + "]" + (attributes.empty() ? "" : " " + attributes);
    return result;
}

std::vector<std::string> ExtractIncludeDirectives(const std::string &source)
{
    std::vector<std::string> includes;
    std::istringstream lines(source);
    std::string line;
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(line);
        if (trimmed.rfind("#include", 0) == 0)
            includes.push_back(trimmed);
    }
    return includes;
}

struct GuidePageSource {
    std::string page;
    std::vector<std::string> lines;
    std::map<std::size_t, std::size_t> line_alignments;
    std::map<std::size_t, std::size_t> line_paddings;
    bool has_fixed_title;
};

// The collection manifest is an ordinary X-macro list.  Its source order is
// the game-visible book directory; text_id independently preserves the
// physical data sequence.
enum class GuidePageType {
    First,
    Second,
};

struct GuideManifestEntry {
    std::string page;
    std::size_t text_id;
    GuidePageType page_type;
};

struct GuideCollectionPage {
    GuideManifestEntry manifest;
    GuidePageSource source;
};


struct GuideCatalogEntry {
    std::string label;
    std::string text;
};

using GuideTextCatalog = std::map<Bytes, std::string>;

Bytes PadGuideTextStorage(const Bytes &text)
{
    // A source string has one implicit terminator.  Keep its physical object
    // four-byte aligned without exposing a capacity in the maintained source.
    constexpr std::size_t kAlignment = 4;
    Bytes storage = text;
    const std::size_t size_with_terminator = storage.size() + 1;
    const std::size_t padding = (kAlignment - (size_with_terminator % kAlignment)) % kAlignment;
    storage.insert(storage.end(), padding, 0);
    return storage;
}

std::string GuideSectionStem(const std::string &page);

std::string RepeatGuideText(const std::string &unit, std::size_t count)
{
    std::string result;
    result.reserve(unit.size() * count);
    for (std::size_t index = 0; index < count; ++index)
        result += unit;
    return result;
}

std::string GuideLineLabel(const std::string &page, std::size_t index,
    const std::string &text, bool has_fixed_title = true)
{
    // TITLE reserves slot zero for the fixed header. CONTINUATION instead
    // keeps that first physical pointer as Line00.
    if (index == 0 && has_fixed_title)
        return "gText_ReferenceGuide_" + GuideSectionStem(page) + "_Title";

    if (text.empty())
        return "gText_ReferenceGuide_EmptyLine";

    // These are layout primitives rather than content belonging to a book.
    // Keep their names global so every page directly points at one semantic
    // object when the original ROM shares the same address.
    const std::string ideographic_space = "\xE3\x80\x80";
    const std::string fullwidth_hyphen = "\xEF\xBC\x8D";
    if (text == ideographic_space)
        return "gText_ReferenceGuide_IndentedEmptyLine";
    if (text == RepeatGuideText(ideographic_space, 14))
        return "gText_ReferenceGuide_PaddedEmptyLine";
    if (text == RepeatGuideText(fullwidth_hyphen, 14))
        return "gText_ReferenceGuide_SectionDivider";
    if (text == RepeatGuideText(".", 28))
        return "gText_ReferenceGuide_RecipeSectionDivider";

    std::string number = std::to_string(index);
    if (index < 10)
        number.insert(number.begin(), '0');
    return "gText_ReferenceGuide_" + GuideSectionStem(page) + "_Line" + number;
}

std::string GuideSectionStem(const std::string &page)
{
    std::string result;
    for (std::size_t index = 0; index < page.size(); ++index) {
        const unsigned char value = static_cast<unsigned char>(page[index]);
        const bool begins_word = index != 0
            && ((std::isupper(value) != 0
                    && (std::islower(static_cast<unsigned char>(page[index - 1])) != 0
                        || (index + 1 < page.size()
                            && std::islower(static_cast<unsigned char>(page[index + 1])) != 0)))
                 || (std::isdigit(value) != 0
                    && std::isdigit(static_cast<unsigned char>(page[index - 1])) == 0
                    && page[index - 1] != '_'));
        if (begins_word)
            result.push_back('_');
        result.push_back(static_cast<char>(std::tolower(value)));
    }
    return result;
}

std::string StripLineComment(const std::string &source)
{
    bool in_string = false;
    bool escaped = false;
    for (std::size_t index = 0; index < source.size(); ++index) {
        const char value = source[index];
        if (in_string) {
            if (escaped)
                escaped = false;
            else if (value == '\\')
                escaped = true;
            else if (value == '"')
                in_string = false;
            continue;
        }
        if (value == '"') {
            in_string = true;
            continue;
        }
        if (value == '/' && index + 1 < source.size() && source[index + 1] == '/')
            return source.substr(0, index);
    }
    return source;
}

std::size_t ParseGuideAlignment(const std::string &source, std::size_t line_number)
{
    constexpr char kPrefix[] = "ALIGN(";
    if (source.rfind(kPrefix, 0) != 0 || source.size() <= sizeof(kPrefix)
        || source.back() != ')') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected ALIGN(power_of_two)");
    }
    const std::string value = source.substr(sizeof(kPrefix) - 1,
        source.size() - sizeof(kPrefix));
    if (value.empty() || !std::all_of(value.begin(), value.end(), [](char character) {
            return std::isdigit(static_cast<unsigned char>(character)) != 0;
        })) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": guide alignment must be a positive power of two");
    }
    const std::size_t alignment = static_cast<std::size_t>(std::stoul(value));
    // This agbcp version cannot emit an object alignment greater than four.
    // Larger verified holes must use PAD(n), which preserves bytes without
    // asking the compiler for an unsupported object alignment.
    if (alignment == 0 || (alignment & (alignment - 1)) != 0 || alignment > 4) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": guide alignment must be ALIGN(1), ALIGN(2), or ALIGN(4)");
    }
    return alignment;
}

std::size_t ParseGuidePadding(const std::string &source, std::size_t line_number)
{
    constexpr char kPrefix[] = "PAD(";
    if (source.rfind(kPrefix, 0) != 0 || source.size() <= sizeof(kPrefix)
        || source.back() != ')') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected PAD(byte_count)");
    }
    const std::string value = source.substr(sizeof(kPrefix) - 1,
        source.size() - sizeof(kPrefix));
    if (value.empty() || !std::all_of(value.begin(), value.end(), [](char character) {
            return std::isdigit(static_cast<unsigned char>(character)) != 0;
        })) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": guide padding must be a positive decimal byte count");
    }
    const std::size_t padding = static_cast<std::size_t>(std::stoul(value));
    if (padding == 0) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": guide padding must be a positive decimal byte count");
    }
    return padding;
}

bool IsGuidePageSource(const std::string &source)
{
    return source.find("END_FOMT_REFERENCE_GUIDE_PAGE") != std::string::npos;
}

GuidePageSource ParseGuidePageSource(const std::string &source, const std::string &page)
{
    if (!IsValidLabel(page))
        throw std::runtime_error("invalid generated guide-page name '" + page + "'");

    GuidePageSource result{page, {}, {}, {}, true};
    enum class ParseState {
        TitleKeyword,
        TitleText,
        MainKeyword,
        MainText,
        Closed,
    };
    ParseState state = ParseState::TitleKeyword;
    std::size_t pending_alignment = 0;
    std::size_t pending_padding = 0;
    std::istringstream lines(source);
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        if (trimmed.empty())
            continue;

        if (trimmed.rfind("ALIGN(", 0) == 0) {
            if (pending_alignment != 0) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": consecutive guide alignment directives");
            }
            pending_alignment = ParseGuideAlignment(trimmed, line_number);
            continue;
        }

        if (trimmed.rfind("PAD(", 0) == 0) {
            if (pending_padding != 0) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": consecutive guide padding directives");
            }
            pending_padding = ParseGuidePadding(trimmed, line_number);
            continue;
        }

        if (trimmed.rfind("FOMT_REFERENCE_GUIDE_PAGE(", 0) == 0) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": guide-page name is generated from the manifest; remove the manual declaration");
        }

        if (state == ParseState::TitleKeyword) {
            if (trimmed == "TITLE")
                result.has_fixed_title = true;
            else if (trimmed == "CONTINUATION")
                result.has_fixed_title = false;
            else {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected TITLE or CONTINUATION at the start of the guide page");
            }
            state = ParseState::TitleText;
            continue;
        }

        if (state == ParseState::TitleText) {
            if (pending_alignment != 0) {
                result.line_alignments.emplace(result.lines.size(), pending_alignment);
                pending_alignment = 0;
            }
            if (pending_padding != 0) {
                result.line_paddings.emplace(result.lines.size(), pending_padding);
                pending_padding = 0;
            }
            result.lines.push_back(ParseStringLiteral(trimmed, line_number));
            state = ParseState::MainKeyword;
            continue;
        }

        if (state == ParseState::MainKeyword) {
            if (trimmed != "MAIN") {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected MAIN after the title text");
            }
            state = ParseState::MainText;
            continue;
        }

        if (state == ParseState::MainText) {
            if (trimmed == "END_FOMT_REFERENCE_GUIDE_PAGE") {
                state = ParseState::Closed;
                continue;
            }
            if (pending_alignment != 0) {
                result.line_alignments.emplace(result.lines.size(), pending_alignment);
                pending_alignment = 0;
            }
            if (pending_padding != 0) {
                result.line_paddings.emplace(result.lines.size(), pending_padding);
                pending_padding = 0;
            }
            result.lines.push_back(ParseStringLiteral(trimmed, line_number));
            continue;
        }

        throw std::runtime_error("line " + std::to_string(line_number)
            + ": text after END_FOMT_REFERENCE_GUIDE_PAGE");
    }

    if (state != ParseState::Closed)
        throw std::runtime_error("guide page '" + result.page
            + "' has no END_FOMT_REFERENCE_GUIDE_PAGE");
    if (pending_alignment != 0 || pending_padding != 0) {
        throw std::runtime_error("guide page '" + result.page
            + "' has a layout directive without a following text row");
    }
    if (result.lines.size() < 2)
        throw std::runtime_error("guide page '" + result.page
            + "' must contain one TITLE text and at least one MAIN text row");
    return result;
}

// Staff credits are maintained as one visible scrolling sequence rather than
// as separately named storage fields. First appearance determines physical
// field order; equal encoded rows share one field and pointer. The retail ROM
// confirms this rule and four-byte field alignment in all four regions.
struct StaffCreditsSource {
    std::vector<std::string> lines;
};

bool IsStaffCreditsSource(const std::string &source)
{
    return source.find("END_FOMT_STAFF_CREDITS") != std::string::npos;
}

StaffCreditsSource ParseStaffCreditsSource(const std::string &source)
{
    StaffCreditsSource result;
    bool started = false;
    bool closed = false;
    std::istringstream lines(source);
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        if (trimmed.empty())
            continue;

        if (!started) {
            if (trimmed != "FOMT_STAFF_CREDITS") {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected FOMT_STAFF_CREDITS at the start of the staff credits");
            }
            started = true;
            continue;
        }

        if (closed) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": text after END_FOMT_STAFF_CREDITS");
        }
        if (trimmed == "END_FOMT_STAFF_CREDITS") {
            closed = true;
            continue;
        }
        result.lines.push_back(ParseStringLiteral(trimmed, line_number));
    }

    if (!started)
        throw std::runtime_error("staff-credit source has no FOMT_STAFF_CREDITS marker");
    if (!closed)
        throw std::runtime_error("staff-credit source has no END_FOMT_STAFF_CREDITS marker");
    if (result.lines.empty())
        throw std::runtime_error("staff-credit source has no visible rows");
    return result;
}

struct StaffCreditsRomLayout {
    std::uint32_t text_start;
    std::uint32_t table_start;
};

StaffCreditsRomLayout StaffCreditsLayoutForRegion(const std::string &region)
{
    if (region == "JP")
        return {0x000FB938, 0x000FBC88};
    if (region == "US")
        return {0x000FC0A4, 0x000FC4B4};
    if (region == "EU")
        return {0x000FC0F0, 0x000FC500};
    if (region == "DE")
        return {0x000FC7B0, 0x000FCBC0};
    throw std::runtime_error("staff-credit compilation requires region JP, US, EU, or DE");
}

std::uint32_t ReadLittleEndian32(const Bytes &source, std::size_t offset,
    const std::string &description)
{
    if (offset > source.size() || source.size() - offset < 4)
        throw std::runtime_error(description + " extends past the baseline ROM");
    return static_cast<std::uint32_t>(source[offset])
        | (static_cast<std::uint32_t>(source[offset + 1]) << 8)
        | (static_cast<std::uint32_t>(source[offset + 2]) << 16)
        | (static_cast<std::uint32_t>(source[offset + 3]) << 24);
}

struct StaffCreditsTextField {
    std::uint32_t address;
    std::size_t storage_size;
};

struct StaffCreditsBaseline {
    std::vector<std::uint32_t> row_addresses;
    std::vector<StaffCreditsTextField> fields;
    std::uint32_t table_end;
};

StaffCreditsBaseline ReadStaffCreditsBaseline(const Bytes &rom,
    const StaffCreditsRomLayout &layout)
{
    constexpr std::uint32_t kGbaRomBase = 0x08000000;
    if (layout.text_start >= layout.table_start || layout.table_start >= rom.size())
        throw std::runtime_error("invalid staff-credit baseline layout");

    StaffCreditsBaseline result;
    for (std::uint32_t offset = layout.table_start;; offset += 4) {
        const std::uint32_t pointer = ReadLittleEndian32(rom, offset,
            "staff-credit pointer table");
        if (pointer == 0) {
            result.table_end = offset + 4;
            break;
        }
        const std::uint32_t first = kGbaRomBase + layout.text_start;
        const std::uint32_t last = kGbaRomBase + layout.table_start;
        if (pointer < first || pointer >= last) {
            throw std::runtime_error("staff-credit pointer table references data outside its text pool");
        }
        result.row_addresses.push_back(pointer - kGbaRomBase);
    }
    if (result.row_addresses.empty())
        throw std::runtime_error("staff-credit pointer table has no rows");

    std::set<std::uint32_t> distinct_addresses(result.row_addresses.begin(),
        result.row_addresses.end());
    for (const std::uint32_t address : distinct_addresses) {
        const auto next = distinct_addresses.upper_bound(address);
        const std::uint32_t end = next == distinct_addresses.end()
            ? layout.table_start : *next;
        if (address >= end) {
            throw std::runtime_error("staff-credit text fields are not in ascending physical order");
        }
        const std::size_t storage_size = end - address;
        const auto first = rom.begin() + address;
        if (std::find(first, first + storage_size, 0) == first + storage_size) {
            throw std::runtime_error("staff-credit text field has no terminating zero");
        }
        result.fields.push_back({address, storage_size});
    }
    return result;
}

std::string StaffCreditsLineLabel(std::size_t source_line)
{
    std::string number = std::to_string(source_line);
    while (number.size() < 3)
        number.insert(number.begin(), '0');
    return "gText_StaffCredits_Line" + number;
}

struct StaffCreditsGeneratedField {
    Bytes bytes;
    std::string label;
};

std::string CompileStaffCredits(const std::string &source, const Charmap &charmap,
    bool standalone_output = true)
{
    const StaffCreditsSource credits = ParseStaffCreditsSource(source);
    std::map<Bytes, std::size_t> field_by_bytes;
    std::vector<StaffCreditsGeneratedField> fields;
    std::vector<std::size_t> row_fields;
    for (std::size_t row = 0; row < credits.lines.size(); ++row) {
        Bytes bytes;
        try {
            bytes = charmap.EncodeText(credits.lines[row]);
        } catch (const std::runtime_error &error) {
            throw std::runtime_error("staff-credit row " + std::to_string(row)
                + ": " + error.what());
        }

        const auto inserted = field_by_bytes.emplace(bytes, fields.size());
        if (inserted.second) {
            const std::string label = bytes.empty()
                ? "gText_StaffCredits_EmptyLine" : StaffCreditsLineLabel(row);
            fields.push_back({std::move(bytes), label});
        }
        row_fields.push_back(inserted.first->second);
    }

    std::ostringstream output;
    if (standalone_output) {
        // The standalone command writes a source file that will be passed
        // through CPP later, so its informational comment is safe there.
        output << "// Generated by fomt-text.  Do not edit.\n"
                  "#include \"staff_credits.hh\"\n\n";
    }
    for (const StaffCreditsGeneratedField &field : fields) {
        const std::size_t used_size = field.bytes.size() + 1;
        const std::size_t storage_size = used_size + (4 - used_size % 4) % 4;
        EmitStaffCreditsCppString(output, field.label, storage_size, field.bytes);
    }

    output << "extern char const * const gStaffCreditsLines[] = {\n";
    for (const std::size_t field : row_fields)
        output << "    " << fields[field].label << ".bytes,\n";
    // agbcp is pre-C++11; do not rely on prelude.h's nullptr compatibility
    // macro after lowering text into an already-preprocessed source stream.
    output << "    0,\n};\n";
    return output.str();
}

std::string CompileInlineStaffCredits(const StaffCreditsInlineInput &input,
    const Charmap &charmap)
{
    return CompileStaffCredits(input.source, charmap, false);
}

std::string QuoteFomtTextSource(const std::string &text)
{
    std::ostringstream output;
    output << '"';
    for (const char value : text) {
        if (value == '"')
            output << "\\\"";
        else if (value == '\n')
            output << "\\n";
        else if (value == '\r')
            output << "\\r";
        else
            output << value;
    }
    output << '"';
    return output.str();
}

std::string DecompileStaffCredits(const std::string &region, const Bytes &rom,
    const Charmap &charmap)
{
    const StaffCreditsBaseline baseline = ReadStaffCreditsBaseline(rom,
        StaffCreditsLayoutForRegion(region));
    std::map<std::uint32_t, std::string> text_by_address;
    for (const StaffCreditsTextField &field : baseline.fields) {
        const auto begin = rom.begin() + static_cast<std::ptrdiff_t>(field.address);
        const auto terminator = std::find(begin, begin + static_cast<std::ptrdiff_t>(field.storage_size), 0);
        if (terminator == begin + static_cast<std::ptrdiff_t>(field.storage_size)) {
            throw std::runtime_error("staff-credit text field has no terminating zero");
        }
        text_by_address.emplace(field.address, charmap.DecodeText(Bytes(begin, terminator)));
    }

    std::ostringstream output;
    output << "// Generated from the " << region << " baseline by fomt-text.\n"
              "// This is an editable fomt-text input, not a C++ translation unit.\n"
              "FOMT_STAFF_CREDITS\n";
    for (const std::uint32_t address : baseline.row_addresses)
        output << "    " << QuoteFomtTextSource(text_by_address.at(address)) << '\n';
    output << "END_FOMT_STAFF_CREDITS\n";
    return output.str();
}

bool TryParseGuideManifestRow(const std::string &source, std::vector<std::string> &arguments,
    std::size_t line_number)
{
    std::string row = source;
    if (!row.empty() && row.back() == ',')
        row.pop_back();
    row = Trim(row);
    if (row.size() < 2 || row.front() != '{' || row.back() != '}')
        return false;

    const std::string body = row.substr(1, row.size() - 2);
    std::size_t start = 0;
    bool in_string = false;
    bool escaped = false;
    while (start <= body.size()) {
        std::size_t comma = std::string::npos;
        for (std::size_t index = start; index < body.size(); ++index) {
            const char value = body[index];
            if (in_string) {
                if (escaped)
                    escaped = false;
                else if (value == '\\')
                    escaped = true;
                else if (value == '"')
                    in_string = false;
            } else if (value == '"') {
                in_string = true;
            } else if (value == ',') {
                comma = index;
                break;
            }
        }
        if (in_string) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": unterminated string in Reference Guide manifest row");
        }
        const std::string argument = Trim(body.substr(start,
            comma == std::string::npos ? std::string::npos : comma - start));
        if (argument.empty()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": empty field in Reference Guide manifest row");
        }
        arguments.push_back(argument);
        if (comma == std::string::npos)
            break;
        start = comma + 1;
    }
    return true;
}

bool IsGuideManifestStem(const std::string &stem)
{
    if (stem.empty() || !(std::islower(static_cast<unsigned char>(stem.front())) != 0))
        return false;
    return std::all_of(stem.begin() + 1, stem.end(), [](char value) {
        const auto character = static_cast<unsigned char>(value);
        return std::islower(character) != 0 || std::isdigit(character) != 0 || value == '_';
    });
}

std::size_t ParseGuideTextId(const std::string &source, std::size_t line_number)
{
    if (source.empty() || !std::all_of(source.begin(), source.end(), [](char value) {
            return std::isdigit(static_cast<unsigned char>(value)) != 0;
        })) {
        throw std::runtime_error("line " + std::to_string(line_number)
        + ": Reference Guide text ID must be a non-negative decimal integer");
    }
    return static_cast<std::size_t>(std::stoul(source));
}

GuidePageType ParseGuidePageType(const std::string &source, std::size_t line_number)
{
    if (source == "FOMT_REFERENCE_GUIDE_PAGE_1")
        return GuidePageType::First;
    if (source == "FOMT_REFERENCE_GUIDE_PAGE_2")
        return GuidePageType::Second;
    throw std::runtime_error("line " + std::to_string(line_number)
        + ": Reference Guide page type must be FOMT_REFERENCE_GUIDE_PAGE_1 or "
          "FOMT_REFERENCE_GUIDE_PAGE_2");
}

std::string SelectGuideSource(const std::string &source, const std::set<std::string> &defines)
{
    std::istringstream lines(source);
    std::ostringstream selected;
    std::vector<CharmapConditional> conditionals;
    std::string line;
    std::size_t line_number = 0;
    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        const bool parent_active = conditionals.empty() || conditionals.back().active;
        std::string directive_arguments;
        const CharmapDirective directive = ReadCharmapDirective(trimmed, &directive_arguments);
        if (directive != CharmapDirective::None) {
            switch (directive) {
            case CharmapDirective::If: {
                const bool condition = CharmapConditionParser(directive_arguments, defines, line_number).Parse();
                conditionals.push_back({ line_number, parent_active, condition,
                    parent_active && condition, false });
                break;
            }
            case CharmapDirective::Ifdef:
            case CharmapDirective::Ifndef: {
                if (directive_arguments.empty() || !IsMacroNameStart(directive_arguments.front())
                    || !std::all_of(directive_arguments.begin(), directive_arguments.end(), IsMacroNameContinue)) {
                    throw std::runtime_error(LineError(line_number, "expected macro name"));
                }
                const bool condition = (defines.count(directive_arguments) != 0)
                    == (directive == CharmapDirective::Ifdef);
                conditionals.push_back({ line_number, parent_active, condition,
                    parent_active && condition, false });
                break;
            }
            case CharmapDirective::Elif: {
                if (conditionals.empty())
                    throw std::runtime_error(LineError(line_number, "unmatched #elif"));
                CharmapConditional &conditional = conditionals.back();
                if (conditional.saw_else)
                    throw std::runtime_error(LineError(line_number, "#elif after #else"));
                const bool condition = CharmapConditionParser(directive_arguments, defines, line_number).Parse();
                conditional.active = conditional.parent_active && !conditional.branch_taken && condition;
                conditional.branch_taken = conditional.branch_taken || condition;
                break;
            }
            case CharmapDirective::Else: {
                if (!directive_arguments.empty())
                    throw std::runtime_error(LineError(line_number, "#else does not take arguments"));
                if (conditionals.empty())
                    throw std::runtime_error(LineError(line_number, "unmatched #else"));
                CharmapConditional &conditional = conditionals.back();
                if (conditional.saw_else)
                    throw std::runtime_error(LineError(line_number, "duplicate #else"));
                conditional.saw_else = true;
                conditional.active = conditional.parent_active && !conditional.branch_taken;
                conditional.branch_taken = true;
                break;
            }
            case CharmapDirective::Endif:
                if (!directive_arguments.empty())
                    throw std::runtime_error(LineError(line_number, "#endif does not take arguments"));
                if (conditionals.empty())
                    throw std::runtime_error(LineError(line_number, "unmatched #endif"));
                conditionals.pop_back();
                break;
            case CharmapDirective::None:
                break;
            }
            continue;
        }
        if (!parent_active)
            continue;

        selected << line << '\n';
    }
    if (!conditionals.empty())
        throw std::runtime_error("guide source has an unterminated conditional");
    return selected.str();
}

std::vector<GuideManifestEntry> ParseGuideManifest(const std::filesystem::path &path,
    const std::set<std::string> &defines)
{
    std::vector<GuideManifestEntry> result;
    std::set<std::string> pages;
    std::istringstream lines(SelectGuideSource(ReadTextFile(path), defines));
    std::string line;
    std::size_t line_number = 0;
    bool in_manifest = false;
    bool manifest_closed = false;
    constexpr char kManifestStart[] = "FomtReferenceGuideBookManifest const gReferenceGuideBooks[] = {";
    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        if (trimmed.empty())
            continue;

        if (!in_manifest) {
            if (trimmed == kManifestStart) {
                if (manifest_closed) {
                    throw std::runtime_error("line " + std::to_string(line_number)
                        + ": duplicate Reference Guide manifest array");
                }
                in_manifest = true;
            }
            continue;
        }

        if (trimmed == "};") {
            in_manifest = false;
            manifest_closed = true;
            continue;
        }

        std::vector<std::string> arguments;
        if (!TryParseGuideManifestRow(trimmed, arguments, line_number)) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": expected a { \"book_name\", text_id, page_type } row");
        }
        if (arguments.size() != 3) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": invalid Reference Guide manifest entry");
        }
        const std::string page = ParseStringLiteral(arguments[0], line_number);
        if (!IsGuideManifestStem(page)) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": invalid Reference Guide book name");
        }
        const std::size_t text_id = ParseGuideTextId(arguments[1], line_number);
        const GuidePageType page_type = ParseGuidePageType(arguments[2], line_number);
        if (!pages.insert(page).second) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": duplicate Reference Guide name");
        }
        result.push_back({page, text_id, page_type});
    }

    if (in_manifest || !manifest_closed)
        throw std::runtime_error("guide collection manifest has no closed gReferenceGuideBooks array");
    if (result.empty())
        throw std::runtime_error("guide collection manifest has no selected entries");
    return result;
}

std::filesystem::path GuideArticlePath(const std::filesystem::path &manifest_path,
    const std::string &region, const std::string &page)
{
    const std::filesystem::path root = manifest_path.parent_path().parent_path();
    std::string lower_region = region;
    std::transform(lower_region.begin(), lower_region.end(), lower_region.begin(), [](char value) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(value)));
    });
    return root / "text" / lower_region / "reference_guide"
        / (GuideSectionStem(page) + ".cc");
}

std::vector<GuideCollectionPage> ReadGuideCollectionPages(
    const std::filesystem::path &manifest_path, const std::string &region,
    const std::set<std::string> &defines)
{
    std::vector<GuideCollectionPage> result;
    for (const GuideManifestEntry &entry : ParseGuideManifest(manifest_path, defines)) {
        const std::filesystem::path article_path = GuideArticlePath(manifest_path, region, entry.page);
        const GuidePageSource source = ParseGuidePageSource(SelectGuideSource(ReadTextFile(article_path), defines), entry.page);
        result.push_back({entry, source});
    }
    return result;
}

std::vector<GuideCatalogEntry> ParseLegacyGuideCatalogEntries(const std::string &source)
{
    std::vector<GuideCatalogEntry> entries;
    std::string current_label;
    std::string current_text;
    bool has_current = false;
    std::istringstream lines(source);
    std::string line;
    std::size_t line_number = 0;

    const auto FinishCurrent = [&]() {
        entries.push_back({current_label, current_text});
        current_label.clear();
        current_text.clear();
        has_current = false;
    };

    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        if (trimmed.empty() || trimmed.rfind("#include", 0) == 0)
            continue;

        if (has_current) {
            std::string literal = trimmed;
            const bool terminated = !literal.empty() && literal.back() == ';';
            if (terminated)
                literal = Trim(literal.substr(0, literal.size() - 1));
            current_text += ParseStringLiteral(literal, line_number);
            if (terminated)
                FinishCurrent();
            continue;
        }

        constexpr char kPrefix[] = "char const gText_ReferenceGuide_";
        if (trimmed.rfind(kPrefix, 0) != 0)
            continue;

        const std::size_t equals = trimmed.find('=');
        if (equals == std::string::npos) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": guide text definition has no initializer");
        }
        const TextDeclarator declarator = ParseTextDeclarator(
            Trim(trimmed.substr(sizeof("char const ") - 1, equals - (sizeof("char const ") - 1))),
            line_number);
        if (declarator.is_fixed_rows) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": guide text catalog does not support fixed-row text objects");
        }
        current_label = declarator.label;
        current_text.clear();
        has_current = true;

        std::string literal = Trim(trimmed.substr(equals + 1));
        if (literal.empty())
            continue;
        const bool terminated = literal.back() == ';';
        if (terminated)
            literal = Trim(literal.substr(0, literal.size() - 1));
        current_text = ParseStringLiteral(literal, line_number);
        if (terminated)
            FinishCurrent();
    }

    if (has_current) {
        throw std::runtime_error("guide text label '" + current_label
            + "' has no terminating semicolon");
    }
    return entries;
}

void AddGuideCatalogText(GuideTextCatalog &catalog, const Charmap &charmap,
    const std::string &text, const std::string &label)
{
    Bytes bytes;
    try {
        bytes = charmap.EncodeText(text);
    } catch (const std::runtime_error &error) {
        throw std::runtime_error("guide text label '" + label + "': " + error.what());
    }
    if (catalog.count(bytes) == 0)
        catalog.emplace(std::move(bytes), label);
}

void AddGuideCatalogSource(GuideTextCatalog &catalog, const std::string &source,
    const Charmap &charmap, const std::string &page_name = "")
{
    if (IsGuidePageSource(source)) {
        if (page_name.empty()) {
            throw std::runtime_error("guide page source requires a generated page name");
        }
        const GuidePageSource page = ParseGuidePageSource(source, page_name);
        for (std::size_t index = 0; index < page.lines.size(); ++index) {
            AddGuideCatalogText(catalog, charmap, page.lines[index],
                GuideLineLabel(page.page, index, page.lines[index], page.has_fixed_title));
        }
        return;
    }

    for (const GuideCatalogEntry &entry : ParseLegacyGuideCatalogEntries(source))
        AddGuideCatalogText(catalog, charmap, entry.text, entry.label);
}

std::vector<std::filesystem::path> ExtractGuideCollectionIncludes(
    const std::filesystem::path &source_path)
{
    std::vector<std::filesystem::path> includes;
    std::istringstream lines(ReadTextFile(source_path));
    std::string line;
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        constexpr char kPrefix[] = "#include \"";
        if (trimmed.rfind(kPrefix, 0) != 0)
            continue;
        const std::size_t close = trimmed.find('"', sizeof(kPrefix) - 1);
        if (close == std::string::npos || !Trim(trimmed.substr(close + 1)).empty()) {
            throw std::runtime_error("invalid #include in guide collection '"
                + source_path.string() + "'");
        }
        const std::filesystem::path include = trimmed.substr(sizeof(kPrefix) - 1,
            close - (sizeof(kPrefix) - 1));
        if (include.extension() == ".cc")
            includes.push_back((source_path.parent_path() / include).lexically_normal());
    }
    return includes;
}

void AppendGuideCatalogSources(const std::filesystem::path &source_path,
    std::vector<std::filesystem::path> &result, std::set<std::filesystem::path> &active,
    std::set<std::filesystem::path> &leaves)
{
    const std::filesystem::path normalized = source_path.lexically_normal();
    if (!active.insert(normalized).second) {
        throw std::runtime_error("recursive guide collection include at '"
            + normalized.string() + "'");
    }
    const std::vector<std::filesystem::path> includes = ExtractGuideCollectionIncludes(normalized);
    if (includes.empty()) {
        if (!leaves.insert(normalized).second) {
            throw std::runtime_error("guide article appears more than once in its collection: '"
                + normalized.string() + "'");
        }
        result.push_back(normalized);
    } else {
        for (const std::filesystem::path &include : includes)
            AppendGuideCatalogSources(include, result, active, leaves);
    }
    active.erase(normalized);
}

std::vector<std::filesystem::path> ExpandGuideCatalogSources(
    const std::vector<std::filesystem::path> &sources)
{
    std::vector<std::filesystem::path> result;
    std::set<std::filesystem::path> active;
    std::set<std::filesystem::path> leaves;
    for (const std::filesystem::path &source : sources)
        AppendGuideCatalogSources(source, result, active, leaves);
    return result;
}

GuideTextCatalog BuildGuideTextCatalog(const Charmap &charmap,
    const std::vector<std::filesystem::path> &sources)
{
    if (sources.empty())
        throw std::runtime_error("guide compilation requires its guide-text catalog sources");

    GuideTextCatalog catalog;
    for (const std::filesystem::path &path : ExpandGuideCatalogSources(sources))
        AddGuideCatalogSource(catalog, ReadTextFile(path), charmap, path.stem().string());
    return catalog;
}

struct GuidePageOutput {
    std::string text;
    std::string table;
};

GuidePageOutput CompileGuidePage(const std::string &source, const std::string &page_name,
    const Charmap &charmap, const GuideTextCatalog &catalog)
{
    const GuidePageSource page = ParseGuidePageSource(source, page_name);
    std::ostringstream text_output;
    std::ostringstream table_output;
    // Guide article inputs are deliberately not C++ translation units.  The
    // generated C++ owns its required declaration header instead.
    text_output << "// Generated by fomt-text.  Do not edit.\n"
                   "#include \"reference_guide.hh\"\n\n";
    table_output << "// Generated by fomt-text.  Do not edit.\n"
                    "#include \"reference_guide.hh\"\n\n";

    std::vector<std::string> pointer_entries;
    const std::string section_stem = GuideSectionStem(page.page);
    std::set<std::string> emitted_labels;
    for (std::size_t index = 0; index < page.lines.size(); ++index) {
        Bytes bytes;
        try {
            bytes = charmap.EncodeText(page.lines[index]);
        } catch (const std::runtime_error &error) {
            throw std::runtime_error("guide page '" + page.page + "' line "
                + std::to_string(index) + ": " + error.what());
        }
        const auto canonical = catalog.find(bytes);
        if (canonical == catalog.end()) {
            throw std::runtime_error("guide page '" + page.page
                + "' is absent from the guide-text catalog");
        }
        const std::string local_label = GuideLineLabel(page.page, index, page.lines[index],
            page.has_fixed_title);
        const auto alignment = page.line_alignments.find(index);
        const auto padding = page.line_paddings.find(index);
        const bool force_local = alignment != page.line_alignments.end()
            || padding != page.line_paddings.end();
        pointer_entries.push_back(force_local ? local_label : canonical->second);
        if ((force_local || canonical->second == local_label)
            && emitted_labels.insert(local_label).second) {
            if (padding != page.line_paddings.end()) {
                EmitGuidePadding(text_output, GuidePaddingLabel(page.page, index,
                    page.lines[index], page.has_fixed_title), padding->second);
            }
            std::string declarator = local_label + "[]";
            if (alignment != page.line_alignments.end())
                declarator += " ALIGN(" + std::to_string(alignment->second) + ')';
            EmitCppString(text_output, declarator, PadGuideTextStorage(bytes), "extern ");
        }
    }

    std::set<std::string> table_labels(pointer_entries.begin(), pointer_entries.end());
    for (const std::string &label : table_labels)
        table_output << "extern char const " << label << "[];\n";
    if (!table_labels.empty())
        table_output << '\n';
    table_output << "extern char const * const gReferenceGuide_" << section_stem
                 << "[] = {\n";
    for (const std::string &entry : pointer_entries)
        table_output << "    " << entry << ",\n";
    table_output << "    nullptr,\n};\n";
    return {text_output.str(), table_output.str()};
}

std::vector<std::string> ResolveGuidePointerEntries(const GuidePageSource &page,
    const Charmap &charmap, const GuideTextCatalog &catalog)
{
    std::vector<std::string> result;
    for (std::size_t index = 0; index < page.lines.size(); ++index) {
        Bytes bytes;
        try {
            bytes = charmap.EncodeText(page.lines[index]);
        } catch (const std::runtime_error &error) {
            throw std::runtime_error("guide page '" + page.page + "' line "
                + std::to_string(index) + ": " + error.what());
        }
        const auto canonical = catalog.find(bytes);
        if (canonical == catalog.end()) {
            throw std::runtime_error("guide page '" + page.page
                + "' is absent from the guide-text catalog");
        }
        if (page.line_alignments.count(index) != 0 || page.line_paddings.count(index) != 0) {
            result.push_back(GuideLineLabel(page.page, index, page.lines[index],
                page.has_fixed_title));
        } else {
            result.push_back(canonical->second);
        }
    }
    return result;
}

struct GuideCollectionOutput {
    std::string source;
};

GuideCollectionOutput CompileGuideCollection(const std::vector<GuideCollectionPage> &pages,
    const Charmap &charmap)
{
    // The manifest source is the runtime-directory order.  Its text ID
    // determines physical order.  A second-page entry is an auxiliary page:
    // it joins the immediately preceding ROM group, so all group text is
    // emitted before that group's line-pointer tables.
    std::vector<std::size_t> physical_indexes;
    physical_indexes.reserve(pages.size());
    for (std::size_t index = 0; index < pages.size(); ++index)
        physical_indexes.push_back(index);
    std::sort(physical_indexes.begin(), physical_indexes.end(),
        [&pages](std::size_t left, std::size_t right) {
            if (pages[left].manifest.text_id != pages[right].manifest.text_id) {
                return pages[left].manifest.text_id < pages[right].manifest.text_id;
            }
            return left < right;
        });

    std::vector<std::vector<std::size_t>> physical_groups;
    std::set<std::size_t> first_page_text_ids;
    for (const std::size_t page_index : physical_indexes) {
        if (pages[page_index].manifest.page_type == GuidePageType::First) {
            if (!first_page_text_ids.insert(pages[page_index].manifest.text_id).second) {
                throw std::runtime_error("Reference Guide first page '"
                    + pages[page_index].manifest.page
                    + "' duplicates an existing text ID");
            }
            physical_groups.push_back({page_index});
            continue;
        }
        if (physical_groups.empty()) {
            throw std::runtime_error("Reference Guide second page '"
                + pages[page_index].manifest.page
                + "' has no preceding ROM group");
        }
        const std::size_t first_page_index = physical_groups.back().front();
        if (pages[first_page_index].manifest.text_id != pages[page_index].manifest.text_id) {
            throw std::runtime_error("Reference Guide second page '"
                + pages[page_index].manifest.page
                + "' must share the preceding first page's text ID");
        }
        physical_groups.back().push_back(page_index);
    }

    GuideTextCatalog catalog;
    for (const std::vector<std::size_t> &group : physical_groups) {
        for (const std::size_t page_index : group) {
            const GuideCollectionPage &page = pages[page_index];
            for (std::size_t index = 0; index < page.source.lines.size(); ++index) {
                AddGuideCatalogText(catalog, charmap, page.source.lines[index],
                    GuideLineLabel(page.source.page, index, page.source.lines[index],
                        page.source.has_fixed_title));
            }
        }
    }

    std::vector<std::vector<std::string>> pointer_entries;
    pointer_entries.reserve(pages.size());
    for (const GuideCollectionPage &page : pages)
        pointer_entries.push_back(ResolveGuidePointerEntries(page.source, charmap, catalog));

    std::ostringstream output;
    output << "// Generated by fomt-text.  Do not edit.\n"
              "#include \"reference_guide.hh\"\n\n"
              "template <unsigned int Size>\n"
              "struct ReferenceGuideTextStorage\n"
              "{\n"
              "    char bytes[Size];\n"
              "};\n\n";
    for (const GuideCollectionPage &page : pages) {
        output << "extern char const * const gReferenceGuide_" << page.manifest.page << "[];\n";
    }
    output << '\n';

    output << "extern char const * const * const gReferenceGuideTables[]"
           << " = {\n";
    for (const GuideCollectionPage &page : pages) {
        if (page.manifest.page_type == GuidePageType::First)
            output << "    gReferenceGuide_" << page.manifest.page << ",\n";
    }
    output << "};\n\n";

    std::set<std::string> emitted_labels;
    for (const std::vector<std::size_t> &group : physical_groups) {
        for (const std::size_t page_index : group) {
            const GuideCollectionPage &page = pages[page_index];
            for (std::size_t line_index = 0; line_index < page.source.lines.size(); ++line_index) {
                const Bytes bytes = charmap.EncodeText(page.source.lines[line_index]);
                const std::string local_label = GuideLineLabel(page.source.page, line_index,
                    page.source.lines[line_index], page.source.has_fixed_title);
                const std::string &canonical = catalog.at(bytes);
                const auto alignment = page.source.line_alignments.find(line_index);
                const auto padding = page.source.line_paddings.find(line_index);
                const bool force_local = alignment != page.source.line_alignments.end()
                    || padding != page.source.line_paddings.end();
                if ((force_local || canonical == local_label)
                    && emitted_labels.insert(local_label).second) {
                    if (padding != page.source.line_paddings.end()) {
                        EmitGuidePadding(output, GuidePaddingLabel(page.source.page, line_index,
                            page.source.lines[line_index], page.source.has_fixed_title),
                            padding->second);
                    }
                    EmitGuideCppString(output, local_label,
                        PadGuideTextStorage(bytes),
                        alignment != page.source.line_alignments.end()
                            ? alignment->second : 0);
                }
            }
        }

        for (const std::size_t page_index : group) {
            const GuideCollectionPage &page = pages[page_index];
            output << "extern char const * const gReferenceGuide_" << page.manifest.page
                   << "[] = {\n";
            for (const std::string &entry : pointer_entries[page_index])
                output << "    " << entry << ".bytes,\n";
            output << "    nullptr,\n};\n\n";
        }
    }
    for (const auto &entry : catalog) {
        if (emitted_labels.count(entry.second) == 0) {
            throw std::runtime_error("guide collection did not emit canonical text object '"
                + entry.second + "'");
        }
    }
    return {output.str()};
}

std::string CompileCppTextInclude(const std::string &source, const Charmap &charmap)
{
    if (IsGuidePageSource(source))
        throw std::runtime_error("guide-page source must be processed with the guide command");
    if (IsStaffCreditsSource(source))
        throw std::runtime_error("staff-credit source must be processed with the staff-credits command");
    ValidatePageBreakLayout(source);
    if (HasStructuredTextInitializer(source))
        return CompileCppStructuredTextSource(source, charmap);

    std::ostringstream output;
    output << "// Generated by fomt-text.  Do not edit.\n\n";
    const std::vector<std::string> includes = ExtractIncludeDirectives(source);
    for (const std::string &include : includes)
        output << include << '\n';
    if (!includes.empty())
        output << '\n';

    std::istringstream lines(source);
    std::string line;
    TextDeclarator current_declarator;
    std::string current_text;
    std::vector<Bytes> current_rows;
    bool has_current_declaration = false;
    bool current_has_string = false;
    bool current_string_emitted = false;
    bool copying_passthrough_declaration = false;
    std::size_t line_number = 0;

    const auto EmitCurrentString = [&]() {
        if (!has_current_declaration || !current_has_string || current_string_emitted)
            return;

        Bytes bytes;
        try {
            bytes = charmap.EncodeText(current_text);
        } catch (const std::runtime_error &error) {
            throw std::runtime_error("text label '" + current_declarator.label + "': " + error.what());
        }
        if (current_declarator.is_fixed_width
            && bytes.size() + 1 > current_declarator.fixed_width) {
            throw std::runtime_error("text label '" + current_declarator.label + "' encodes to "
                + std::to_string(bytes.size() + 1) + " bytes including its terminator; maximum is "
                + std::to_string(current_declarator.fixed_width));
        }
        EmitCppString(output, current_declarator.emitted, bytes,
            current_declarator.storage_class);
        current_string_emitted = true;
    };

    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(line);

        // Text modules may keep a ROM pointer word directly beside the text it
        // references.  It is ordinary C++, not text for the charmap to encode;
        // preserve the complete declaration so the compiler emits its relocation.
        if (copying_passthrough_declaration) {
            output << line << '\n';
            if (line.find(';') != std::string::npos)
                copying_passthrough_declaration = false;
            continue;
        }
        if (trimmed.empty() || trimmed.rfind("//", 0) == 0 || trimmed.front() == '#')
            continue;

        if (has_current_declaration && current_declarator.is_fixed_rows) {
            if (trimmed == "};") {
                if (current_rows.size() != current_declarator.row_count) {
                    throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                        + current_declarator.label + "' has " + std::to_string(current_rows.size())
                        + " rows; expected " + std::to_string(current_declarator.row_count));
                }
                EmitCppStringRows(output, current_declarator.emitted, current_rows,
                    current_declarator.storage_class);
                has_current_declaration = false;
                current_rows.clear();
                continue;
            }

            std::string literal = trimmed;
            if (!literal.empty() && literal.back() == ',')
                literal = Trim(literal.substr(0, literal.size() - 1));
            const std::string text = ParseStringLiteral(literal, line_number);
            Bytes bytes;
            try {
                bytes = charmap.EncodeText(text);
            } catch (const std::runtime_error &error) {
                throw std::runtime_error("text label '" + current_declarator.label + "': " + error.what());
            }
            const bool has_explicit_terminator = std::find(bytes.begin(), bytes.end(), 0) != bytes.end();
            const std::size_t initialized_width = bytes.size() + (has_explicit_terminator ? 0 : 1);
            if (initialized_width > current_declarator.row_width) {
                throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                    + current_declarator.label + "' row encodes to " + std::to_string(bytes.size() + 1)
                    + " bytes including its implicit terminator; maximum is "
                    + std::to_string(current_declarator.row_width));
            }
            if (current_rows.size() == current_declarator.row_count) {
                throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                    + current_declarator.label + "' has more than "
                    + std::to_string(current_declarator.row_count) + " rows");
            }
            current_rows.push_back(std::move(bytes));
            continue;
        }

        constexpr char kDeclaration[] = "char const ";
        std::string declaration_line = trimmed;
        const bool is_extern_definition = declaration_line.rfind("extern ", 0) == 0;
        if (is_extern_definition)
            declaration_line = Trim(declaration_line.substr(sizeof("extern ") - 1));
        if (declaration_line.rfind(kDeclaration, 0) == 0) {
            if (has_current_declaration && !current_string_emitted) {
                throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                    + current_declarator.label + "' has no terminating semicolon");
            }

            const std::string declaration = Trim(declaration_line.substr(sizeof(kDeclaration) - 1));
            const std::size_t equals = declaration.find('=');
            const std::string declarator = Trim(declaration.substr(0, equals));
            if (declarator.find('*') != std::string::npos) {
                output << line << '\n';
                if (line.find(';') == std::string::npos)
                    copying_passthrough_declaration = true;
                continue;
            }
            if (equals == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected '=' in text declaration");
            }
            current_declarator = ParseTextDeclarator(declarator, line_number);
            current_declarator.storage_class = is_extern_definition ? "extern " : "";
            has_current_declaration = true;
            current_has_string = false;
            current_string_emitted = false;
            current_text.clear();
            current_rows.clear();

            const std::string initial_literal = Trim(declaration.substr(equals + 1));
            if (current_declarator.is_fixed_rows) {
                if (initial_literal != "{") {
                    throw std::runtime_error("line " + std::to_string(line_number) + ": fixed-row text label '"
                        + current_declarator.label + "' must begin with '{'");
                }
                continue;
            }
            if (!initial_literal.empty()) {
                bool terminated = false;
                std::string literal = initial_literal;
                if (literal.back() == ';') {
                    terminated = true;
                    literal = Trim(literal.substr(0, literal.size() - 1));
                }
                current_text = ParseStringLiteral(literal, line_number);
                current_has_string = true;
                if (terminated)
                    EmitCurrentString();
            }
            continue;
        }

        if (!trimmed.empty() && trimmed.front() == '"') {
            if (!has_current_declaration || current_string_emitted) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": string literal must follow an unfinished text declaration");
            }
            bool terminated = false;
            std::string literal = trimmed;
            if (literal.back() == ';') {
                terminated = true;
                literal = Trim(literal.substr(0, literal.size() - 1));
            }
            current_text += ParseStringLiteral(literal, line_number);
            current_has_string = true;
            if (terminated)
                EmitCurrentString();
            continue;
        }

        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected a char const text declaration or quoted string continuation");
    }

    if (has_current_declaration && current_declarator.is_fixed_rows) {
        throw std::runtime_error("text label '" + current_declarator.label
            + "' has no closing '};'");
    }
    if (has_current_declaration && !current_string_emitted) {
        if (!current_has_string)
            throw std::runtime_error("label '" + current_declarator.label + "' has no text string");
        throw std::runtime_error("label '" + current_declarator.label + "' has no terminating semicolon");
    }
    EmitCurrentString();
    return output.str();
}

void Require(bool condition, const std::string &message)
{
    if (!condition)
        throw std::runtime_error("self-test failed: " + message);
}

void SelfTest()
{
    const std::string conditional_page =
        "TITLE\n\"Title\"\nMAIN\n#ifdef OPTION\n\"Selected\"\n"
        "#elif defined(REGION_JP)\n\"Regional\"\n#else\n\"Default\"\n"
        "#endif\nEND_FOMT_REFERENCE_GUIDE_PAGE\n";
    Require(SelectGuideSource(conditional_page, {"OPTION"}).find("\"Selected\"") != std::string::npos
        && SelectGuideSource(conditional_page, {"REGION_JP"}).find("\"Regional\"") != std::string::npos
        && SelectGuideSource(conditional_page, {}).find("\"Default\"") != std::string::npos,
        "guide page conditionals selected the wrong branch");
    const std::string map_source = "05={Press}\n0A=\\n\n0C=\\p\n0D=\\r\n20= \n41=A\n42=B\n43=C\n";
    const Charmap map = Charmap::Parse(map_source);
    Require(map.EncodeText("A\\nB\\xFE") == Bytes{0x41, 0x0A, 0x42, 0xFE},
        "named controls and explicit bytes do not encode");
    Require(map.DecodeText(Bytes{0x41, 0x0A, 0xFE}) == "A\\n\\xFE",
        "unknown bytes do not round-trip as escapes");
    const std::string regional_map =
        "# ordinary map comment\n"
        "#if defined(REGION_US) || defined(REGION_EU)\n"
        "B1=U\n"
        "#elif defined(REGION_JP)\n"
        "B1=J\n"
        "#endif\n";
    const Charmap us_map = Charmap::Parse(regional_map, RegionDefines("US"));
    const Charmap jp_map = Charmap::Parse(regional_map, RegionDefines("JP"));
    Require(us_map.EncodeText("U") == Bytes{0xB1}
            && jp_map.EncodeText("J") == Bytes{0xB1},
        "regional charmap conditionals did not select the requested mapping");
    Require(GuideLineLabel("example", 1, "") == "gText_ReferenceGuide_EmptyLine",
        "empty guide text did not use the global layout label");
    Require(GuideLineLabel("example", 1, "\xE3\x80\x80")
            == "gText_ReferenceGuide_IndentedEmptyLine",
        "indented empty guide text did not use the global layout label");
    Require(GuideLineLabel("example", 1, RepeatGuideText("\xEF\xBC\x8D", 14))
            == "gText_ReferenceGuide_SectionDivider",
        "guide divider did not use the global layout label");
    Require(GuideLineLabel("example", 0, "A")
            == "gText_ReferenceGuide_example_Title",
        "guide title did not use the Title label");
    Require(GuideLineLabel("example", 0, "A", false)
            == "gText_ReferenceGuide_example_Line00",
        "guide continuation did not retain the first physical line slot");
    Require(GuideLineLabel("example", 5, "C")
            == "gText_ReferenceGuide_example_Line05",
        "guide line labels did not retain their physical slot number");
    const GuidePageSource continuation_page = ParseGuidePageSource(
        "CONTINUATION\n"
        "\"A\"\n"
        "MAIN\n"
        "\"B\"\n"
        "END_FOMT_REFERENCE_GUIDE_PAGE\n", "continuation_example");
    Require(!continuation_page.has_fixed_title && continuation_page.lines.size() == 2,
        "guide continuation source was not parsed");
    const GuidePageSource aligned_page = ParseGuidePageSource(
        "ALIGN(4)\n"
        "TITLE\n"
        "\"A\"\n"
        "MAIN\n"
        "\"B\"\n"
        "END_FOMT_REFERENCE_GUIDE_PAGE\n", "aligned_example");
    Require(aligned_page.line_alignments.at(0) == 4,
        "guide alignment did not attach to the following text row");
    const GuidePageSource padded_page = ParseGuidePageSource(
        "PAD(4)\n"
        "TITLE\n"
        "\"A\"\n"
        "MAIN\n"
        "\"B\"\n"
        "END_FOMT_REFERENCE_GUIDE_PAGE\n", "padded_example");
    Require(padded_page.line_paddings.at(0) == 4,
        "guide padding did not attach to the following text row");

    const std::string generated = CompileCppTextInclude(
        "char const gText_Test[] =\n"
        "    \"A\\n\"\n"
        "    \"B\";\n", map);
    Require(generated.find("char const gText_Test[]") != std::string::npos,
        "generated C++ text symbol is missing");
    Require(generated.find("\\x41\\x0A\\x42") != std::string::npos,
        "generated C++ text bytes are wrong");
    Require(generated.find(".align") == std::string::npos,
        "generated C++ text must not emit assembler alignment");

    const std::string generated_page_break = CompileCppTextInclude(
        "char const gText_PageBreak[] =\r\n"
        "    \"A{Press}\\p\"\r\n"
        "    \"B\";\r\n", map);
    Require(generated_page_break.find("\\x41\\x05\\x0C\\x42") != std::string::npos,
        "trailing page-break text did not encode");

    const std::string generated_text_reference = CompileCppTextInclude(
        "#include \"test.hh\"\n"
        "char const gText_TestReference[] = \"A\";\n"
        "char const * const gTestTextReference =\n"
        "    gText_TestReference;\n", map);
    Require(generated_text_reference.find("char const * const gTestTextReference =\n"
                                         "    gText_TestReference;") != std::string::npos,
        "text-reference pointer declaration was not preserved");

    const std::string generated_external_text = CompileCppTextInclude(
        "extern char const gText_External[] = \"A\";\n", map);
    Require(generated_external_text.find("extern char const gText_External[]")
            != std::string::npos,
        "external text definition lost its linkage");

    bool rejected_inline_page_break = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_InlinePageBreak[] =\n"
            "    \"\\pA\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_inline_page_break = true;
    }
    Require(rejected_inline_page_break, "inline page-break text was accepted");

    bool rejected_empty_page_break_line = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_EmptyPageBreakLine[] =\n"
            "    \"\\p\"\n"
            "    \"\"\n"
            "    \"A\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_empty_page_break_line = true;
    }
    Require(rejected_empty_page_break_line, "empty text after a page break was accepted");

    bool rejected_unsplit_page_break = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_UnsplitPageBreak[] =\n"
            "    \"A\\p\" \"B\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_unsplit_page_break = true;
    }
    Require(rejected_unsplit_page_break, "text after a page break stayed on the same source line");

    const std::string generated_inline = CompileCppTextInclude(
        "#include \"test.hh\"\n"
        "struct TestEntry { char name[8]; u32 value; };\n"
        "TestEntry const gTestEntries[] SECTION(\".rodata.test\") = {\n"
        "    { \"A\\n\" \"B\", 3 },\n"
        "};\n"
        "char const gText_TestStandalone[] SECTION(\".rodata.test\") = \"C\";\n", map);
    Require(generated_inline.find("TestEntry const gTestEntries[]") != std::string::npos,
        "structured text source did not preserve its C++ table declaration");
    Require(generated_inline.find("SECTION(\".rodata.test\")") != std::string::npos,
        "structured text source did not preserve its section declaration");
    Require(generated_inline.find("\\x41\\x0A") != std::string::npos
            && generated_inline.find("\\x42") != std::string::npos,
        "structured C++ text bytes are wrong");
    Require(generated_inline.find("gText_TestStandalone") != std::string::npos
            && generated_inline.find("\\x43") != std::string::npos,
        "structured source did not encode a direct text declaration");

    const std::string generic_source =
        "#include \"test.hh\"\n"
        "struct TestPointer { char const *text; };\n"
        "char const gText_Generic[] ALIGN(4) = \"A\\p\";\n"
        "TestPointer const gGenericPointers[] = { { gText_Generic } };\n"
        "char const * const gGenericTextReference = gText_Generic;\n";
    const std::string generated_generic = CompileCppSourceText(generic_source, map);
    Require(generated_generic.find("#include \"test.hh\"") != std::string::npos,
        "generic source pass changed a preprocessor directive");
    Require(generated_generic.find("ALIGN(4)") != std::string::npos,
        "generic source pass changed an explicit alignment attribute");
    Require(generated_generic.find("TestPointer const gGenericPointers[]") != std::string::npos,
        "generic source pass changed a non-text structure initializer");
    Require(generated_generic.find("\"\\x41\\x0C\"") != std::string::npos,
        "generic source pass did not encode a text control");

    const std::string generic_linkage_source =
        "extern \"C\" {\n"
        "char const gText_Linkage[] = \"A\";\n"
        "}\n";
    const std::string generated_linkage = CompileCppSourceText(generic_linkage_source, map);
    Require(generated_linkage.find("extern \"C\"") != std::string::npos,
        "generic source pass changed a C++ linkage specifier");
    Require(generated_linkage.find("gText_Linkage[] = \"\\x41\"") != std::string::npos,
        "generic source pass did not encode text inside a C++ linkage block");

    const Charmap glyph_map = Charmap::Parse(
        "20= \n30=0\n824F=\xEF\xBC\x90\n");
    const std::string generated_glyph = CompileCppSourceText(
        "u16 const gGlyph[] = { \"0 \xEF\xBC\x90\", 0 };\n", glyph_map);
    Require(generated_glyph.find("0x0030, 0x0020, 0x824F, 0") != std::string::npos,
        "direct u16 glyph text did not become mapped halfword codes");

    const std::string generated_glyph_sequence = CompileCppSourceText(
        "u16 const gGlyph[] = { \"0 \xEF\xBC\x90\" };\n", glyph_map);
    Require(generated_glyph_sequence.find("0x0030, 0x0020, 0x824F") != std::string::npos
            && generated_glyph_sequence.find("0x0000") == std::string::npos,
        "direct u16 glyph sequence unexpectedly added a terminator");

    const std::string generated_glyph_bytes = CompileCppSourceText(
        "u8 const gGlyphBytes[] = { \"0\\xBF\", 0 };\n", glyph_map);
    Require(generated_glyph_bytes.find("0x30, 0xBF, 0") != std::string::npos,
        "direct u8 glyph text did not become mapped byte codes");

    const std::string generic_section_source =
        "char const gText_Sectioned[] __attribute__((section(\".rodata.example\"))) = \"A\";\n";
    const std::string generated_generic_section =
        CompileCppSourceText(generic_section_source, map);
    Require(generated_generic_section.find("section(\".rodata.example\")") != std::string::npos,
        "generic source pass changed a compiler section name");
    Require(generated_generic_section.find("= \"\\x41\"") != std::string::npos,
        "generic source pass did not encode a sectioned game string");

    const std::string generic_inline_asm =
        "asm(\"    .global \\\\name\\n\");\n";
    Require(CompileCppSourceText(generic_inline_asm, map) == generic_inline_asm,
        "generic source pass changed an inline assembler string");

    const std::string generic_literal_backslash =
        "char const gText_Backslash[] = \"\\\\A\";\n";
    const std::string generated_literal_backslash =
        CompileCppSourceText(generic_literal_backslash, map);
    Require(generated_literal_backslash.find("\"\\x5C\\x41\"") != std::string::npos,
        "generic source pass treated a literal backslash as a text control prefix");

    const std::string guide_source =
        "TITLE\n"
        "\"A\"\n"
        "MAIN\n"
        "\"B\"\n"
        "\"A\"\n"
        "\"\"\n"
        "\"\"\n"
        "\"C\"\n"
        "END_FOMT_REFERENCE_GUIDE_PAGE\n";
    GuideTextCatalog guide_catalog;
    AddGuideCatalogSource(guide_catalog, guide_source, map, "example");
    const GuidePageOutput generated_guide = CompileGuidePage(guide_source, "example", map,
        guide_catalog);
    Require(generated_guide.text.find("gText_ReferenceGuide_example_Title[]") != std::string::npos,
        "generated guide title is missing");
    Require(generated_guide.text.find("gText_ReferenceGuide_example_Line01[]") != std::string::npos,
        "generated guide line is missing");
    Require(generated_guide.text.find("gText_ReferenceGuide_example_Line02[]") == std::string::npos,
        "duplicate guide text was not reused");
    Require(generated_guide.text.find("gText_ReferenceGuide_example_Line05[]") != std::string::npos,
        "layout primitives did not preserve the following guide line number");
    Require(generated_guide.text.find("gText_ReferenceGuide_example_Title[4]") == std::string::npos,
        "generated guide text still contains a source byte capacity");
    Require(generated_guide.table.find("gReferenceGuide_example[]") != std::string::npos,
        "generated guide pointer table is missing");
    const std::size_t first_reference = generated_guide.table.find(
        "    gText_ReferenceGuide_example_Title,");
    Require(first_reference != std::string::npos
            && generated_guide.table.find("    gText_ReferenceGuide_example_Title,",
                   first_reference + 1) != std::string::npos,
        "generated guide table did not reuse the first matching text object");

    const std::vector<GuideCollectionPage> grouped_pages = {
        {{"first", 0, GuidePageType::First}, {"first", {"A", "B"}, {}, {}, true}},
        {{"second", 0, GuidePageType::Second}, {"second", {"C", "A"}, {}, {}, true}},
    };
    const GuideCollectionOutput grouped = CompileGuideCollection(grouped_pages, map);
    const std::size_t master_table = grouped.source.find("gReferenceGuideTables[]");
    const std::size_t first_text = grouped.source.find("gText_ReferenceGuide_first_Title =");
    const std::size_t second_text = grouped.source.find("gText_ReferenceGuide_second_Title =");
    const std::size_t first_table = grouped.source.find("gReferenceGuide_first[] =");
    const std::size_t second_table = grouped.source.find("gReferenceGuide_second[] =");
    Require(master_table != std::string::npos && first_text != std::string::npos
            && second_text != std::string::npos && first_table != std::string::npos
            && second_table != std::string::npos
            && master_table < first_text && first_text < second_text
            && second_text < first_table && first_table < second_table,
        "auxiliary Reference Guide page did not emit text before both pointer tables");
    const std::vector<GuideCollectionPage> padded_pages = {
        {{"padded", 0, GuidePageType::First}, padded_page},
    };
    const GuideCollectionOutput padded = CompileGuideCollection(padded_pages, map);
    const std::size_t padding_object = padded.source.find("gReferenceGuidePadding_padded_example_Title_Before");
    const std::size_t padded_text = padded.source.find("gText_ReferenceGuide_padded_example_Title");
    Require(padding_object != std::string::npos && padded_text != std::string::npos
            && padding_object < padded_text,
        "guide padding did not emit before its local text object");
    const std::string padded_declarator =
        "gText_ReferenceGuide_padded_example_Title";
    Require(padded.source.find(padded_declarator + " ALIGN(") == std::string::npos,
        "guide padding incorrectly produced an alignment attribute for its text object");
    const std::size_t master_end = grouped.source.find("};", master_table);
    Require(master_end != std::string::npos
            && grouped.source.substr(master_table, master_end - master_table)
                   .find("gReferenceGuide_second,") == std::string::npos,
        "auxiliary Reference Guide page leaked into the master directory");

    GuideTextCatalog legacy_guide_catalog;
    AddGuideCatalogSource(legacy_guide_catalog,
        "char const gText_ReferenceGuide_Existing[4] =\n"
        "    \"A\";\n", map);
    Require(legacy_guide_catalog.at(map.EncodeText("A"))
            == "gText_ReferenceGuide_Existing",
        "legacy guide text was not included in the guide catalog");

    const std::string generated_credits = CompileStaffCredits(
        "FOMT_STAFF_CREDITS\n"
        "    \"A\"\n"
        "    \"\"\n"
        "    \"A\"\n"
        "    \"B\"\n"
        "    \"\"\n"
        "END_FOMT_STAFF_CREDITS\n", map);
    const std::size_t credit_first = generated_credits.find("gText_StaffCredits_Line000 __attribute__");
    const std::size_t credit_empty = generated_credits.find("gText_StaffCredits_EmptyLine __attribute__");
    const std::size_t credit_second = generated_credits.find("gText_StaffCredits_Line003 __attribute__");
    Require(credit_first != std::string::npos && credit_empty != std::string::npos
            && credit_second != std::string::npos && credit_first < credit_empty
            && credit_empty < credit_second,
        "staff-credit fields did not follow first appearance order");
    Require(generated_credits.find("StaffCreditsTextStorage<4> const gText_StaffCredits_Line000")
            != std::string::npos,
        "staff-credit field did not include its terminator and four-byte alignment");
    Require(generated_credits.find("gText_StaffCredits_Line002") == std::string::npos
            && generated_credits.find("gText_StaffCredits_Line000.bytes",
                   generated_credits.find("gText_StaffCredits_Line000.bytes") + 1)
                   != std::string::npos,
        "staff-credit duplicate row did not reuse the first text pointer");

    const std::string generated_rows = CompileCppTextInclude(
        "char const gText_TestRows[2][2] = {\n"
        "    \"A\",\n"
        "    \"B\"\n"
        "};\n", map);
    Require(generated_rows.find("char const gText_TestRows[2][2]") != std::string::npos,
        "generated fixed-row C++ text symbol is missing");
    Require(generated_rows.find("\\x41") != std::string::npos
            && generated_rows.find("\\x42") != std::string::npos,
        "generated fixed-row C++ text bytes are wrong");

    const std::string generated_padded_rows = CompileCppTextInclude(
        "char const gText_TestPaddedRows[2][4] = {\n"
        "    \"A\",\n"
        "    \"B\"\n"
        "};\n", map);
    Require(generated_padded_rows.find("char const gText_TestPaddedRows[2][4]")
            != std::string::npos,
        "generated zero-padded fixed-row C++ text symbol is missing");

    const std::string generated_embedded_terminator = CompileCppTextInclude(
        "char const gText_TestEmbeddedTerminator[1][3] = {\n"
        "    \"A\\x00B\"\n"
        "};\n", map);
    Require(generated_embedded_terminator.find("\\x41\\x00\\x42") != std::string::npos,
        "generated fixed-row C++ text lost its explicit terminator");

    const std::string generated_fixed_width = CompileCppTextInclude(
        "char const gText_TestFixed[4] =\n"
        "    \"A\";\n", map);
    Require(generated_fixed_width.find("char const gText_TestFixed[4]") != std::string::npos,
        "generated fixed-width C++ text declaration is missing");

    bool rejected_overflow = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_TestOverflow[2] =\n"
            "    \"AB\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_overflow = true;
    }
    Require(rejected_overflow, "fixed-width text overflow was accepted");

    bool rejected_unmapped = false;
    try {
        static_cast<void>(map.EncodeText("Z"));
    } catch (const std::runtime_error &) {
        rejected_unmapped = true;
    }
    Require(rejected_unmapped, "unmapped text was accepted");

}

const char *Usage()
{
    return "usage:\n"
           "  fomt-text self-test\n"
           "  fomt-text validate CHARMAP REGION\n"
           "  fomt-text encode CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text decode CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text source CHARMAP REGION INPUT OUTPUT [STAFF_CREDITS_SOURCE]\n"
           "  fomt-text cpp CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text guide CHARMAP REGION INPUT TEXT_OUTPUT TABLE_OUTPUT [CATALOG_SOURCE ...]\n"
           "  fomt-text guide-collection CHARMAP REGION MANIFEST OUTPUT [-D NAME ...]\n"
           "  fomt-text staff-credits CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text staff-credits-decode CHARMAP REGION BASEROM OUTPUT\n";
}

int Run(int argc, char **argv)
{
    if (argc < 2)
        throw std::runtime_error(Usage());

    if (argc == 2 && std::string(argv[1]) == "self-test") {
        SelfTest();
        std::cout << "fomt-text: self-test passed\n";
        return 0;
    }
    if (argc == 4 && std::string(argv[1]) == "validate") {
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), RegionDefines(argv[3]));
        std::cout << "fomt-text: " << charmap.EntryCount() << " charmap entries validated\n";
        return 0;
    }
    if (argc >= 6 && std::string(argv[1]) == "guide-collection") {
        std::set<std::string> defines = RegionDefines(argv[3]);
        for (int index = 6; index < argc; index += 2) {
            if (std::string(argv[index]) != "-D" || index + 1 >= argc)
                throw std::runtime_error("expected -D NAME for guide collection");
            const std::string name = argv[index + 1];
            if (name.empty() || !IsMacroNameStart(name.front())
                || !std::all_of(name.begin(), name.end(), IsMacroNameContinue))
                throw std::runtime_error("invalid guide macro name");
            defines.insert(name);
        }
        const std::string region = argv[3];
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), RegionDefines(region));
        const std::filesystem::path manifest = argv[4];
        const std::filesystem::path output = argv[5];
        const GuideCollectionOutput generated = CompileGuideCollection(
            ReadGuideCollectionPages(manifest, region, defines), charmap);
        WriteTextFile(output, generated.source);
        return 0;
    }
    if (argc == 6 && std::string(argv[1]) == "staff-credits") {
        const std::string region = argv[3];
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), RegionDefines(region));
        WriteTextFile(argv[5], CompileStaffCredits(ReadTextFile(argv[4]), charmap));
        return 0;
    }
    if (argc == 6 && std::string(argv[1]) == "staff-credits-decode") {
        const std::string region = argv[3];
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), RegionDefines(region));
        WriteTextFile(argv[5], DecompileStaffCredits(region, ReadBinaryFile(argv[4]), charmap));
        return 0;
    }
    if (argc >= 7 && std::string(argv[1]) == "guide") {
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), RegionDefines(argv[3]));
        const std::filesystem::path input = argv[4];
        const std::filesystem::path text_output = argv[5];
        const std::filesystem::path table_output = argv[6];
        std::vector<std::filesystem::path> catalog_sources;
        for (int index = 7; index < argc; ++index)
            catalog_sources.emplace_back(argv[index]);
        if (catalog_sources.empty())
            catalog_sources.push_back(input);

        const GuideTextCatalog catalog = BuildGuideTextCatalog(charmap, catalog_sources);
        const GuidePageOutput generated = CompileGuidePage(ReadTextFile(input), input.stem().string(),
            charmap, catalog);
        WriteTextFile(text_output, generated.text);
        WriteTextFile(table_output, generated.table);
        return 0;
    }
    const std::string command = argv[1];
    if (argc != 6 && !(argc == 7 && command == "source"))
        throw std::runtime_error(Usage());

    const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), RegionDefines(argv[3]));
    const std::filesystem::path input = argv[4];
    const std::filesystem::path output = argv[5];
    if (command == "encode") {
        std::string text = ReadTextFile(input);
        while (!text.empty() && (text.back() == '\r' || text.back() == '\n'))
            text.pop_back();
        WriteBinaryFile(output, charmap.EncodeText(text));
        return 0;
    }
    if (command == "decode") {
        WriteTextFile(output, charmap.DecodeText(ReadBinaryFile(input)));
        return 0;
    }
    if (command == "source") {
        StaffCreditsInlineInput staff_credits;
        StaffCreditsInlineInput const *staff_credits_input = nullptr;
        if (argc == 7) {
            staff_credits.source = ReadTextFile(argv[6]);
            staff_credits_input = &staff_credits;
        }
        WriteTextFile(output, CompileCppSourceText(ReadTextFile(input), charmap,
            staff_credits_input));
        return 0;
    }
    if (command == "cpp") {
        WriteTextFile(output, CompileCppTextInclude(ReadTextFile(input), charmap));
        return 0;
    }
    throw std::runtime_error(Usage());
}

} // namespace

int main(int argc, char **argv)
{
    try {
        return Run(argc, argv);
    } catch (const std::exception &error) {
        std::cerr << "fomt-text: " << error.what() << '\n';
        return 2;
    }
}
