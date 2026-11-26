#include <UnitTest++/UnitTest++.h>
#include <locale>
#include "TableCipher.h"

namespace {
void initLocale() {
    static bool initialized = false;
    if (!initialized) {
        std::setlocale(LC_ALL, "");
        std::locale::global(std::locale(""));
        initialized = true;
    }
}
}

SUITE(TableKeyTest)
{
    TEST(ValidKey) {
        initLocale();
        TableCipher cp(3);
        CHECK(L"ВЕБДАГ" == cp.encrypt(L"АБВГДЕ"));
    }
    TEST(KeyLargerThanText) {
        initLocale();
        TableCipher cp(10);
        CHECK(L"ТЕВИРП" == cp.encrypt(L"ПРИВЕТ"));
    }
    TEST(KeyEqualOne) {
        initLocale();
        TableCipher cp(1);
        CHECK(L"ПРИВЕТ" == cp.encrypt(L"ПРИВЕТ"));
    }
    TEST(ZeroKey) {
        initLocale();
        CHECK_THROW(TableCipher cp(0), cipher_error);
    }
    TEST(NegativeKey) {
        initLocale();
        CHECK_THROW(TableCipher cp(-4), cipher_error);
    }
}

struct Key3_fixture {
    TableCipher* p;
    Key3_fixture() {
        initLocale();
        p = new TableCipher(3);
    }
    ~Key3_fixture() {
        delete p;
    }
};

SUITE(TableEncryptTest)
{
    TEST_FIXTURE(Key3_fixture, UpCaseString) {
        CHECK(L"ВЕБДАГ" == p->encrypt(L"АБВГДЕ"));
    }
    TEST_FIXTURE(Key3_fixture, LowCaseString) {
        CHECK(L"ВЕБДАГ" == p->encrypt(L"абвгде"));
    }
    TEST_FIXTURE(Key3_fixture, IncompleteLastRow) {
        CHECK(L"ВБДАГ" == p->encrypt(L"АБВГД"));
    }
    TEST_FIXTURE(Key3_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(Key3_fixture, InvalidCharsString) {
        CHECK_THROW(p->encrypt(L"АБ 123!"), cipher_error);
    }
}

SUITE(TableDecryptTest)
{
    TEST_FIXTURE(Key3_fixture, UpCaseString) {
        CHECK(L"АБВГДЕ" == p->decrypt(L"ВЕБДАГ"));
    }
    TEST_FIXTURE(Key3_fixture, LowCaseString) {
        CHECK_THROW(p->decrypt(L"вебдаг"), cipher_error);
    }
    TEST_FIXTURE(Key3_fixture, WhitespaceString) {
        CHECK_THROW(p->decrypt(L"ВЕБ ДАГ"), cipher_error);
    }
    TEST_FIXTURE(Key3_fixture, DigitsString) {
        CHECK_THROW(p->decrypt(L"ВЕБ1ДАГ"), cipher_error);
    }
    TEST_FIXTURE(Key3_fixture, PunctString) {
        CHECK_THROW(p->decrypt(L"ВЕБ,ДАГ"), cipher_error);
    }
    TEST_FIXTURE(Key3_fixture, EmptyString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
}

int main() {
    return UnitTest::RunAllTests();
}
