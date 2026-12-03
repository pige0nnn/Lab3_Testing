#include <UnitTest++/UnitTest++.h>
#include "modeAlphaCipher/modAlphaCipher.h"
#include "modeBetaCipher/RouteCipher.h"
#include "cipher_error.h"

struct KeyFixtureGronsfeld {
    modAlphaCipher * p;
    KeyFixtureGronsfeld() { p = new modAlphaCipher(L"КЛЮЧ"); }
    ~KeyFixtureGronsfeld() { delete p; }
};

SUITE(Gronsfeld_KeyTest) {
    TEST(ValidKeyUpper) { try { modAlphaCipher cipher(L"ПРИВЕТ"); CHECK(true); } catch (...) { CHECK(false); } }
    TEST(ValidKeyLower) { try { modAlphaCipher cipher(L"привет"); CHECK(true); } catch (...) { CHECK(false); } }
    TEST(KeyWithDigits) { CHECK_THROW(modAlphaCipher(L"КЛЮЧ1"), cipher_error); }
    TEST(KeyWithLatin)  { CHECK_THROW(modAlphaCipher(L"KEY"), cipher_error); }
    TEST(KeyWithPunct)  { CHECK_THROW(modAlphaCipher(L"КЛЮЧ!"), cipher_error); }
    TEST(KeyWithSpace)  { CHECK_THROW(modAlphaCipher(L"КЛЮЧ Ч"), cipher_error); }
    TEST(EmptyKey)      { CHECK_THROW(modAlphaCipher(L""), cipher_error); }
}

SUITE(Gronsfeld_EncryptTest) {
    TEST_FIXTURE(KeyFixtureGronsfeld, UpperCaseString) {
        std::wstring openText = L"ПРИВЕТ";
        std::wstring cipherText = p->encrypt(openText);
        CHECK(cipherText.length() == openText.length());
        CHECK(cipherText != openText);
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, LowerCaseString) {
        CHECK(p->encrypt(L"ПРИВЕТ") == p->encrypt(L"привет"));
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, StringWithPunctAndSpaces) {
        CHECK(p->encrypt(L"ПРИВЕТМИР") == p->encrypt(L"ПРИВЕТ, МИР!"));
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, StringWithNumbers) {
        CHECK(p->encrypt(L"ТЕСТ") == p->encrypt(L"ТЕСТ123"));
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, NoRussianLetters) {
        CHECK_THROW(p->encrypt(L"Hello World"), cipher_error);
    }
}

SUITE(Gronsfeld_DecryptTest) {
    TEST_FIXTURE(KeyFixtureGronsfeld, ValidDecrypt) {
        std::wstring original = L"ПРИВЕТ";
        CHECK(original == p->decrypt(p->encrypt(original)));
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, LowCaseCipher) {
        CHECK_THROW(p->decrypt(L"абвгд"), cipher_error);
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, DigitsInCipher) {
        CHECK_THROW(p->decrypt(L"ШЬЦ1"), cipher_error);
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, LatinInCipher) {
        CHECK_THROW(p->decrypt(L"ABC"), cipher_error);
    }
    TEST_FIXTURE(KeyFixtureGronsfeld, EmptyCipher) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
}

struct KeyFixtureRoute {
    RouteCipher * c;
    KeyFixtureRoute() { c = new RouteCipher(L"3"); }
    ~KeyFixtureRoute() { delete c; }
};

SUITE(Route_KeyTest) {
    TEST(ValidKey) { try { RouteCipher c(L"3"); CHECK(true); } catch (...) { CHECK(false); } }
    TEST(EmptyKey) { CHECK_THROW(RouteCipher(L""), cipher_error); }
    TEST(KeyWithLetters) { CHECK_THROW(RouteCipher(L"abc"), cipher_error); }
    TEST(KeyZero) { CHECK_THROW(RouteCipher(L"0"), cipher_error); }
    TEST(KeyNegative) { CHECK_THROW(RouteCipher(L"-5"), cipher_error); }
}

SUITE(Route_EncryptTest) {
    TEST_FIXTURE(KeyFixtureRoute, ValidEncrypt) {
        CHECK(c->encrypt(L"ПРИВЕТ") == L"ИТРЕПВ");
    }
    TEST_FIXTURE(KeyFixtureRoute, LowerCaseString) {
        CHECK(c->encrypt(L"ПРИВЕТ") == c->encrypt(L"привет"));
    }
    TEST_FIXTURE(KeyFixtureRoute, WithSpacesAndPunct) {
        CHECK(c->encrypt(L"ПРИВЕТМИР") == c->encrypt(L"ПРИВЕТ, МИР!"));
    }
    TEST_FIXTURE(KeyFixtureRoute, EmptyString) {
        CHECK_THROW(c->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(KeyFixtureRoute, NoRussianLetters) {
        CHECK_THROW(c->encrypt(L"Hello"), cipher_error);
    }
}

SUITE(Route_DecryptTest) {
    TEST_FIXTURE(KeyFixtureRoute, ValidDecrypt) {
        CHECK(c->decrypt(L"ИТРЕПВ") == L"ПРИВЕТ");
    }
    TEST_FIXTURE(KeyFixtureRoute, LowCaseCipher) {
        CHECK_THROW(c->decrypt(L"итрепв"), cipher_error);
    }
    TEST_FIXTURE(KeyFixtureRoute, EmptyCipher) {
        CHECK_THROW(c->decrypt(L""), cipher_error);
    }
}

int main(int argc, char **argv) {
    return UnitTest::RunAllTests();
}
