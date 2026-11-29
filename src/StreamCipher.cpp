#include <iostream>
#include <string>

using byte = unsigned char;
byte rc4_i = 0;
byte rc4_j = 0;

byte rc4_s[256];
byte rc4_k[256];

byte *get_key(const std::string &password) {
  int j = 0;
  for (int i = 0; j < 256; i++) {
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

void encrypt(const std::string& password, const std::string& plainText, std::string& ciphreText) {
  rc4_init(get_key(password));
  for (int i = 0; i < plainText.size(); ++i) {
    byte p = static_cast<byte>(plainText[i]);
    byte r = rc4_rand();
    byte c = p ^ r;
    ciphreText[i] = static_cast<char>(c);
  }
}

void decrypt(const std::string& password, const std::string& ciphreText, std::string& plainText) {
  encrypt(password, ciphreText, plainText);
}

int main()
{
    std::string password = "123";
    std::string originalText = "Ahoj, toto je tajna sprava!";

    std::string encryptedText;
    encryptedText.resize(originalText.size());

    std::string decryptedText;
    decryptedText.resize(originalText.size());

    encrypt(password, originalText, encryptedText);

    decrypt(password, encryptedText, decryptedText);

    std::cout << "Povodny text: " << originalText << std::endl;
    std::cout << "Rozsifrovany text: " << decryptedText << std::endl;

    return 0;
}
