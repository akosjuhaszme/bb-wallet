#include "doctest.h"
#include "wallet/CardValidator.h"

using namespace wallet;

namespace {

Card validCard(BarcodeFormat format, const std::string &number)
{
    Card card;
    card.name = "Coffee Club";
    card.number = number;
    card.format = format;
    return card;
}

bool hasError(const std::vector<ValidationError> &errors, ValidationError::Field field)
{
    for (std::size_t i = 0; i < errors.size(); ++i) {
        if (errors[i].field == field)
            return true;
    }
    return false;
}

} // namespace

TEST_CASE("Card number normalization trims and formats supported values")
{
    CHECK(normalizeCardNumber(" \t 400 638-133393 \n", BarcodeEan13) == "400638133393");
    CHECK(normalizeCardNumber("  code 39 \t", BarcodeCode39) == "CODE 39");
    CHECK(normalizeCardNumber("  abc-123 \t", BarcodeCode128) == "abc-123");
    CHECK(normalizeCardNumber(" \t QR value \n", BarcodeQr) == "QR value");
}

TEST_CASE("Card name and number are required after trimming")
{
    Card card = validCard(BarcodeNone, "  text  ");
    CHECK(validateCard(card).empty());

    card.name = " \t\n";
    CHECK(hasError(validateCard(card), ValidationError::Name));
    card.name = "Coffee Club";
    card.number = " \t\n";
    CHECK(hasError(validateCard(card), ValidationError::Number));
}

TEST_CASE("Card name is limited to 60 trimmed bytes")
{
    Card card = validCard(BarcodeNone, "number");
    card.name = std::string(60, 'N');
    CHECK(validateCard(card).empty());
    card.name = std::string(61, 'N');
    CHECK(hasError(validateCard(card), ValidationError::Name));
    card.name = std::string(59, 'N') + " \t";
    CHECK(validateCard(card).empty());
}

TEST_CASE("EAN and UPC numbers accept data-only or valid check digits")
{
    CHECK(validateCard(validCard(BarcodeEan13, "400638133393")).empty());
    CHECK(validateCard(validCard(BarcodeEan13, "4006381333931")).empty());
    CHECK(validateCard(validCard(BarcodeEan8, "9638507")).empty());
    CHECK(validateCard(validCard(BarcodeEan8, "96385074")).empty());
    CHECK(validateCard(validCard(BarcodeUpcA, "03600029145")).empty());
    CHECK(validateCard(validCard(BarcodeUpcA, "036000291452")).empty());

    CHECK(hasError(validateCard(validCard(BarcodeEan13, "4006381333932")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeEan8, "96385075")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeUpcA, "036000291453")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeEan13, "40063813339a")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeEan8, "963850")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeUpcA, "0360002914")),
                   ValidationError::Number));
    CHECK(validateCard(validCard(BarcodeEan13, "400 638-1333931")).empty());
}

TEST_CASE("UPC-E accepts supported lengths and validates full check digits")
{
    CHECK(validateCard(validCard(BarcodeUpcE, "123456")).empty());
    CHECK(validateCard(validCard(BarcodeUpcE, "0123456")).empty());
    CHECK(validateCard(validCard(BarcodeUpcE, "01234565")).empty());
    CHECK(hasError(validateCard(validCard(BarcodeUpcE, "2123456")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeUpcE, "01234564")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeUpcE, "12345")),
                   ValidationError::Number));
}

TEST_CASE("Code 39 uses its character set and normalized case")
{
    CHECK(validateCard(validCard(BarcodeCode39, "code 39 -.$/+%")).empty());
    CHECK(hasError(validateCard(validCard(BarcodeCode39, "CODE*39")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeCode39, "CODE?39")),
                   ValidationError::Number));
}

TEST_CASE("Code 128 accepts printable ASCII up to 80 bytes")
{
    CHECK(validateCard(validCard(BarcodeCode128, "  ~  ")).empty());
    CHECK(validateCard(validCard(BarcodeCode128, std::string(80, 'A'))).empty());
    CHECK(hasError(validateCard(validCard(BarcodeCode128, std::string(81, 'A'))),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeCode128, "A\nB")),
                   ValidationError::Number));
    CHECK(hasError(validateCard(validCard(BarcodeCode128, "A\x7f")),
                   ValidationError::Number));
}

TEST_CASE("QR and text-only numbers have their respective limits")
{
    CHECK(validateCard(validCard(BarcodeQr, std::string(500, 'Q'))).empty());
    CHECK(hasError(validateCard(validCard(BarcodeQr, std::string(501, 'Q'))),
                   ValidationError::Number));
    CHECK(validateCard(validCard(BarcodeNone, "text with any characters !\n")).empty());
}

TEST_CASE("Card format and website are validated independently")
{
    Card card = validCard(BarcodeUnknown, "number");
    CHECK(hasError(validateCard(card), ValidationError::Format));

    card.format = BarcodeNone;
    card.website = "http://example.com";
    CHECK(validateCard(card).empty());
    card.website = "https://example.com";
    CHECK(validateCard(card).empty());
    card.website.clear();
    CHECK(validateCard(card).empty());
    card.website = "ftp://example.com";
    CHECK(hasError(validateCard(card), ValidationError::Website));
}

TEST_CASE("guessBarcodeFormat picks GS1 formats only for valid check digits")
{
    CHECK(wallet::guessBarcodeFormat("5901234123457") == wallet::BarcodeEan13);
    CHECK(wallet::guessBarcodeFormat(" 590-1234-123457 ") == wallet::BarcodeEan13);
    CHECK(wallet::guessBarcodeFormat("96385074") == wallet::BarcodeEan8);
    CHECK(wallet::guessBarcodeFormat("036000291452") == wallet::BarcodeUpcA);
    // Wrong check digit: still a valid Code 128 number.
    CHECK(wallet::guessBarcodeFormat("5901234123458") == wallet::BarcodeCode128);
    CHECK(wallet::guessBarcodeFormat("123456") == wallet::BarcodeCode128);
    CHECK(wallet::guessBarcodeFormat("ABC-123") == wallet::BarcodeCode128);
    CHECK(wallet::guessBarcodeFormat("\xC3\x81rp\xC3\xA1""d") == wallet::BarcodeQr);
    CHECK(wallet::guessBarcodeFormat("") == wallet::BarcodeCode128);
}
