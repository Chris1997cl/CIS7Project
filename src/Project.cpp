#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string buildKey(const string& text, const string& keyword) {
    string key;
    key.reserve(text.size());

    int k = 0;
    for (char ch : text) {
        if (isalpha(static_cast<unsigned char>(ch))) {
            char baseK = toupper(static_cast<unsigned char>(keyword[k % keyword.size()]));
            key += baseK;
            k++;
        } else {
            key += ch;
        }
    }
    return key;
}

string encryptVigenere(const string& plaintext, const string& key) {
    string cipher = plaintext;

    for (int i = 0; i < (int)plaintext.size(); i++) {
        char p = plaintext[i];
        char k = key[i];

        if (isalpha(static_cast<unsigned char>(p))) {
            char base = isupper(static_cast<unsigned char>(p)) ? 'A' : 'a';
            int Pi = toupper(static_cast<unsigned char>(p)) - 'A';
            int Ki = toupper(static_cast<unsigned char>(k)) - 'A';
            int Ei = (Pi + Ki) % 26;
            cipher[i] = char(Ei + base);
        }
    }
    return cipher;
}

string decryptVigenere(const string& ciphertext, const string& key) {
    string plain = ciphertext;

    for (int i = 0; i < (int)ciphertext.size(); i++) {
        char e = ciphertext[i];
        char k = key[i];

        if (isalpha(static_cast<unsigned char>(e))) {
            char base = isupper(static_cast<unsigned char>(e)) ? 'A' : 'a';
            int Ei = toupper(static_cast<unsigned char>(e)) - 'A';
            int Ki = toupper(static_cast<unsigned char>(k)) - 'A';
            int Pi = (Ei - Ki + 26) % 26;
            plain[i] = char(Pi + base);
        }
    }
    return plain;
}

int main() {
    cout << "Vigenere Cipher (Encrypt/Decrypt)\n";
    cout << "1) Encrypt\n2) Decrypt\nChoose: ";

    int choice;
    cin >> choice;
    cin.ignore();

    string text, keyword;

    cout << "Enter message: ";
    getline(cin, text);

    cout << "Enter keyword (letters only): ";
    getline(cin, keyword);

    string cleanKey;
    for (char c : keyword) {
        if (isalpha(static_cast<unsigned char>(c))) {
            cleanKey += c;
        }
    }

    if (cleanKey.empty()) {
        cout << "Keyword must contain letters.\n";
        return 0;
    }

    string key = buildKey(text, cleanKey);

    if (choice == 1) {
        string cipher = encryptVigenere(text, key);
        cout << "Ciphertext: " << cipher << endl;
    } 
    else if (choice == 2) {
        string plain = decryptVigenere(text, key);
        cout << "Plaintext: " << plain << endl;
    } 
    else {
        cout << "Invalid choice.\n";
    }

    return 0;
}
