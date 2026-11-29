#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

using byte = unsigned char;

byte rc4_i = 0;
byte rc4_j = 0;
byte rc4_s[256];

// Inicializacia RC4
void rc4_init(const std::string& password) {
    for (int i = 0; i < 256; ++i) {
        rc4_s[i] = static_cast<byte>(i);
    }

    int j = 0;

    for (int i = 0; i < 256; ++i) {
        byte keyByte = static_cast<byte>(
            password[i % password.size()]
        );

        j = (j + rc4_s[i] + keyByte) % 256;

        byte temp = rc4_s[i];
        rc4_s[i] = rc4_s[j];
        rc4_s[j] = temp;
    }

    rc4_i = 0;
    rc4_j = 0;
}

// Generovanie dalsieho bajtu RC4
byte rc4_rand() {
    rc4_i = (rc4_i + 1) % 256;
    rc4_j = (rc4_j + rc4_s[rc4_i]) % 256;

    byte temp = rc4_s[rc4_i];
    rc4_s[rc4_i] = rc4_s[rc4_j];
    rc4_s[rc4_j] = temp;

    byte t = (rc4_s[rc4_i] + rc4_s[rc4_j]) % 256;

    return rc4_s[t];
}

// Dešifrovanie textu
std::string decrypt(const std::string& password,
                    const std::string& cipherText) {
    rc4_init(password);

    std::string plainText(cipherText.size(), '\0');

    for (std::size_t i = 0; i < cipherText.size(); ++i) {
        plainText[i] = static_cast<char>(
            static_cast<byte>(cipherText[i]) ^ rc4_rand()
        );
    }

    return plainText;
}

// Nacitanie binarneho suboru
std::string readFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Nepodarilo sa otvorit vstupny subor!");
    }

    return std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

// Zapisanie suboru
void writeFile(const std::string& filename, const std::string& content) {
    std::ofstream file(filename, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Nepodarilo sa vytvorit vystupny subor!");
    }

    file.write(content.data(), content.size());

    if (!file) {
        throw std::runtime_error("Chyba pri zapisovani suboru!");
    }
}

// Kontrola, ci je text platny UTF-8
bool isValidUtf8(const std::string& text, bool allowIncomplete = false) {
    std::size_t i = 0;

    while (i < text.size()) {
        byte c = static_cast<byte>(text[i]);

        if (c <= 0x7F) {
            ++i;
            continue;
        }

        std::size_t length;
        std::uint32_t codePoint;
        std::uint32_t minimum;

        if ((c & 0xE0) == 0xC0) {
            length = 2;
            codePoint = c & 0x1F;
            minimum = 0x80;
        }
        else if ((c & 0xF0) == 0xE0) {
            length = 3;
            codePoint = c & 0x0F;
            minimum = 0x800;
        }
        else if ((c & 0xF8) == 0xF0) {
            length = 4;
            codePoint = c & 0x07;
            minimum = 0x10000;
        }
        else {
            return false;
        }

        if (i + length > text.size()) {
            return allowIncomplete;
        }

        for (std::size_t j = 1; j < length; ++j) {
            byte next = static_cast<byte>(text[i + j]);

            if ((next & 0xC0) != 0x80) {
                return false;
            }

            codePoint = (codePoint << 6) | (next & 0x3F);
        }

        if (codePoint < minimum ||
            codePoint > 0x10FFFF ||
            (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
            return false;
        }

        i += length;
    }

    return true;
}

// Rychla kontrola prvych 64 bajtov
bool looksLikeUtf8(const std::string& cipherText,
                   const std::string& password) {
    rc4_init(password);

    std::string prefix;
    std::size_t count = std::min<std::size_t>(64, cipherText.size());

    for (std::size_t i = 0; i < count; ++i) {
        byte c = static_cast<byte>(cipherText[i]) ^ rc4_rand();
        prefix.push_back(static_cast<char>(c));
    }

    return isValidUtf8(prefix, true);
}

// Brute-force hladanie hesla
void bruteForceFile(const std::string& inputFilename,
                    const std::string& outputFilename) {
    std::string cipherText = readFile(inputFilename);

    std::cout << "\nLuskanie suboru: " << inputFilename << '\n';

    auto start = std::chrono::steady_clock::now();

    for (std::uint32_t candidate = 10000000;
         candidate <= 99999999;
         ++candidate) {

        std::string password = std::to_string(candidate);

        if (looksLikeUtf8(cipherText, password)) {
            std::string plainText = decrypt(password, cipherText);

            if (isValidUtf8(plainText)) {
                auto end = std::chrono::steady_clock::now();

                double seconds =
                    std::chrono::duration<double>(end - start).count();

                writeFile(outputFilename, plainText);

                std::cout << "\nHESLO NAJDENE!\n";
                std::cout << "Heslo: " << password << '\n';
                std::cout << "Cas: " << seconds << " sekund\n";
                std::cout << "Vystup: " << outputFilename << '\n';

                return;
            }
        }

        if (candidate % 1000000 == 0) {
            std::cout << "Skontrolovane po: "
                      << candidate << '\n';
        }
    }

    std::cout << "Heslo sa nenaslo.\n";
}

int main() {
    bruteForceFile("../data/text1_enc.bin", "../data/text1_dec.txt");
    bruteForceFile("../data/text2_enc.bin", "../data/text2_dec.txt");
    bruteForceFile("../data/text3_enc.bin", "../data/text3_dec.txt");
    bruteForceFile("../data/text4_enc.bin", "../data/text4_dec.txt");

    return 0;
}
