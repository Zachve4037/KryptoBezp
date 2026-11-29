#include <chrono>
#include <fstream>
#include <iostream>
#include <string>

using byte = unsigned char;
byte rc4_i = 0;
byte rc4_j = 0;

byte rc4_s[256];
byte rc4_k[256];

byte *get_key(const std::string &password) {
  int j = 0;
  for (int i = 0; i < 256; i++) {
    if (j == password.size()) {
      j = 0;
    }
    rc4_k[i] = static_cast<byte>(password[j]);
    ++j;
  }
  return rc4_k;
}

void rc4_init(const byte *key) {
  for (int i = 0; i < 256; ++i) {
    rc4_s[i] = i;
  }

  int j = 0;
  for (int i = 0; i < 256; ++i) {
    j = (j + rc4_s[i] + key[i]) % 256;

    byte temp = rc4_s[i];
    rc4_s[i] = rc4_s[j];
    rc4_s[j] = temp;
  }
  rc4_i = 0;
  rc4_j = 0;
}

byte rc4_rand() {
  rc4_i = (rc4_i + 1) % 256;
  rc4_j = (rc4_j + rc4_s[rc4_i]) % 256;

  byte temp = rc4_s[rc4_i];
  rc4_s[rc4_i] = rc4_s[rc4_j];
  rc4_s[rc4_j] = temp;

  byte t = (rc4_s[rc4_i] + rc4_s[rc4_j]) % 256;

  return rc4_s[t];
}

void encrypt(const std::string &password, const std::string &plainText,
             std::string &cipherText) {
  cipherText.resize(plainText.size());

  rc4_init(get_key(password));

  for (std::size_t i = 0; i < plainText.size(); ++i) {
    byte p = static_cast<byte>(plainText[i]);
    byte r = rc4_rand();
    byte c = p ^ r;

    cipherText[i] = static_cast<char>(c);
  }
}

void decrypt(const std::string &password, const std::string &ciphreText,
             std::string &plainText) {
  encrypt(password, ciphreText, plainText);
}

std::string readFile(const std::string &filename) {
  std::ifstream file(filename, std::ios::binary);
  if (!file) {
    throw std::runtime_error("neplatny vstupny subor!");
  }
  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}

void writeFile(const std::string &filename, const std::string &content) {
  std::ofstream file(filename, std::ios::binary);
  if (!file) {
    throw std::runtime_error("neplatny vystupny subor!");
  }
  file.write(content.data(), content.size());
}

void decryptFile(const std::string &inputFilename,
                 const std::string &outputFilename,
                 const std::string &password) {
  std::string cipherText = readFile(inputFilename);
  std::string plainText;

  decrypt(password, cipherText, plainText);

  writeFile(outputFilename, plainText);
}

void printBytes(const std::string &text) {
  for (unsigned char c : text) {
    std::cout << static_cast<int>(c) << " ";
  }
  std::cout << std::endl;
}

bool isValidUtf8(const std::string &text, bool allowIncomplete = false) {
  std::size_t i = 0;

  while (i < text.size()) {
    auto c = static_cast<unsigned char>(text[i]);

    // ASCII: 0xxxxxxx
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
    } else if ((c & 0xF0) == 0xE0) {
      length = 3;
      codePoint = c & 0x0F;
      minimum = 0x800;
    } else if ((c & 0xF8) == 0xF0) {
      length = 4;
      codePoint = c & 0x07;
      minimum = 0x10000;
    } else {
      return false;
    }

    if (i + length > text.size()) {
      return allowIncomplete;
    }

    for (std::size_t j = 1; j < length; ++j) {
      auto next = static_cast<unsigned char>(text[i + j]);

      if ((next & 0xC0) != 0x80) {
        return false;
      }

      codePoint = (codePoint << 6) | (next & 0x3F);
    }

    if (codePoint < minimum || codePoint > 0x10FFFF ||
        (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
      return false;
    }

    i += length;
  }

  return true;
}

bool looksLikeUtf8(const std::string &cipherText, const std::string &password) {
  rc4_init(get_key(password));

  std::string prefix;

  std::size_t count = std::min<std::size_t>(64, cipherText.size());

  prefix.reserve(count);

  for (std::size_t i = 0; i < count; ++i) {
    byte decrypted = static_cast<byte>(cipherText[i]) ^ rc4_rand();

    prefix.push_back(static_cast<char>(decrypted));
  }

  return isValidUtf8(prefix, true);
}

void bruteForceFile(const std::string &inputFilename,
                    const std::string &outputFilename) {
  std::string cipherText = readFile(inputFilename);

  std::cout << "\nLuskanie suboru: " << inputFilename << '\n';

  auto start = std::chrono::steady_clock::now();

  for (std::uint32_t candidate = 10000000; candidate <= 99999999; ++candidate) {
    std::string password = std::to_string(candidate);

    if (looksLikeUtf8(cipherText, password)) {
      std::string plainText;

      decrypt(password, cipherText, plainText);

      if (isValidUtf8(plainText)) {
        auto end = std::chrono::steady_clock::now();

        double seconds = std::chrono::duration<double>(end - start).count();

        writeFile(outputFilename, plainText);

        std::cout << "\nHESLO NAJDENE!\n";
        std::cout << "Heslo: " << password << '\n';
        std::cout << "Cas: " << seconds << " sekund\n";
        std::cout << "Vystup: " << outputFilename << '\n';

        return;
      }
    }

    if (candidate % 1000000 == 0) {
      std::cout << "Skontrolovane po: " << candidate << '\n';
    }
  }

  std::cout << "Heslo sa nenaslo.\n";
}

int main() {
  {
    bruteForceFile("../data/text1_enc.bin", "../data/text1_dec.txt");
     bruteForceFile("../data/text2_enc.bin", "../data/text2_dec.txt");
    bruteForceFile("../data/text3_enc.bin", "../data/text3_dec.txt");
   bruteForceFile("../data/text4_enc.bin", "../data/text4_dec.txt");
    return 0;
  }
}
