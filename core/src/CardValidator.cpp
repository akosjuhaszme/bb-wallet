// SPDX-License-Identifier: MIT
#include "wallet/CardValidator.h"

#include "wallet/CodabarEncoder.h"
#include "wallet/EanEncoder.h"
#include "wallet/Gs1.h"

namespace wallet {

namespace {

bool isWhitespace(char character)
{
    return character == ' ' || character == '\t' || character == '\n' ||
        character == '\r' || character == '\f' || character == '\v';
}

std::string trim(const std::string &value)
{
    std::string::size_type begin = 0;
    std::string::size_type end = value.size();
    while (begin < end && isWhitespace(value[begin]))
        ++begin;
    while (end > begin && isWhitespace(value[end - 1]))
        --end;
    return value.substr(begin, end - begin);
}

bool isNumericFormat(BarcodeFormat format)
{
    return format == BarcodeEan13 || format == BarcodeEan8 ||
        format == BarcodeUpcA || format == BarcodeUpcE;
}

bool isSupportedFormat(BarcodeFormat format)
{
    return format >= BarcodeEan13 && format <= BarcodeItf;
}

bool isDigits(const std::string &value)
{
    for (std::string::size_type i = 0; i < value.size(); ++i) {
        if (value[i] < '0' || value[i] > '9')
            return false;
    }
    return true;
}

bool isCode39Character(char character)
{
    return (character >= '0' && character <= '9') ||
        (character >= 'A' && character <= 'Z') ||
        character == '-' || character == '.' || character == ' ' ||
        character == '$' || character == '/' || character == '+' ||
        character == '%';
}

bool isPrintableAscii(const std::string &value)
{
    for (std::string::size_type i = 0; i < value.size(); ++i) {
        const unsigned char character = static_cast<unsigned char>(value[i]);
        if (character < 32 || character > 126)
            return false;
    }
    return true;
}

void addError(std::vector<ValidationError> &errors, ValidationError::Field field,
              const std::string &message)
{
    ValidationError error;
    error.field = field;
    error.message = message;
    errors.push_back(error);
}

bool validNumericNumber(const std::string &number, BarcodeFormat format)
{
    if (!isDigits(number))
        return false;
    if (format == BarcodeUpcE) {
        if (number.size() == 6)
            return true;
        if (number.size() == 7)
            return number[0] == '0' || number[0] == '1';
        std::string upcA;
        return upcEToUpcA(number, &upcA);
    }

    std::size_t dataLength = 0;
    std::size_t fullLength = 0;
    if (format == BarcodeEan13) {
        dataLength = 12;
        fullLength = 13;
    } else if (format == BarcodeEan8) {
        dataLength = 7;
        fullLength = 8;
    } else {
        dataLength = 11;
        fullLength = 12;
    }

    if (number.size() == dataLength)
        return true;
    if (number.size() == fullLength)
        return gs1HasValidCheckDigit(number);
    return false;
}

} // namespace

std::string normalizeCardNumber(const std::string &number, BarcodeFormat format)
{
    const std::string trimmed = trim(number);
    std::string normalized;
    normalized.reserve(trimmed.size());

    for (std::string::size_type i = 0; i < trimmed.size(); ++i) {
        const char character = trimmed[i];
        if (isNumericFormat(format) && (character == ' ' || character == '-'))
            continue;
        if (format == BarcodeItf && (character == ' ' || character == '-'))
            continue;
        if ((format == BarcodeCode39 || format == BarcodeCodabar) &&
            character >= 'a' && character <= 'z') {
            normalized += static_cast<char>(character - 'a' + 'A');
        } else {
            normalized += character;
        }
    }
    return normalized;
}

BarcodeFormat guessBarcodeFormat(const std::string &number)
{
    const std::string digits = normalizeCardNumber(number, BarcodeEan13);
    if (isDigits(digits) && !digits.empty()) {
        if (digits.size() == 13 && gs1HasValidCheckDigit(digits))
            return BarcodeEan13;
        if (digits.size() == 8 && gs1HasValidCheckDigit(digits))
            return BarcodeEan8;
        if (digits.size() == 12 && gs1HasValidCheckDigit(digits))
            return BarcodeUpcA;
    }
    if (isPrintableAscii(trim(number)))
        return BarcodeCode128;
    return BarcodeQr;
}

std::vector<ValidationError> validateCard(const Card &card)
{
    std::vector<ValidationError> errors;
    const std::string name = trim(card.name);
    if (name.empty()) {
        addError(errors, ValidationError::Name, "Name is required.");
    } else if (name.size() > 60) {
        addError(errors, ValidationError::Name, "Name must not exceed 60 bytes.");
    }

    const std::string number = normalizeCardNumber(card.number, card.format);
    if (number.empty()) {
        addError(errors, ValidationError::Number, "Number is required.");
    } else if (isSupportedFormat(card.format)) {
        bool valid = false;
        switch (card.format) {
        case BarcodeEan13:
        case BarcodeEan8:
        case BarcodeUpcA:
        case BarcodeUpcE:
            valid = validNumericNumber(number, card.format);
            break;
        case BarcodeCode39:
            valid = true;
            for (std::string::size_type i = 0; i < number.size(); ++i) {
                if (!isCode39Character(number[i])) {
                    valid = false;
                    break;
                }
            }
            break;
        case BarcodeCodabar:
            valid = number.size() <= 80 && isValidCodabar(number);
            break;
        case BarcodeItf:
            valid = number.size() <= 80 && isDigits(number);
            break;
        case BarcodeCode128:
            valid = number.size() <= 80 && isPrintableAscii(number);
            break;
        case BarcodeQr:
            valid = number.size() <= 500;
            break;
        case BarcodeNone:
            valid = true;
            break;
        default:
            break;
        }
        if (!valid)
            addError(errors, ValidationError::Number, "Number is invalid for this format.");
    }

    if (!isSupportedFormat(card.format))
        addError(errors, ValidationError::Format, "Format is required.");

    if (!card.website.empty() && card.website.compare(0, 7, "http://") != 0 &&
        card.website.compare(0, 8, "https://") != 0) {
        addError(errors, ValidationError::Website,
                 "Website must start with http:// or https://.");
    }

    return errors;
}

} // namespace wallet
