#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include <string>

using namespace std;

class Encryptor {
private:
    unordered_map<char, char> encryptMap;
    unordered_map<char, char> decryptMap;
    const string keyFile = "key.txt";
    vector<string> encryptedFiles;
    string password;
    bool keepKey = false;

public:
    Encryptor() {
        vector<char> plaintextChars;
        for (char c = 32; c <= 126; ++c) {
            plaintextChars.push_back(c);
        }

        vector<char> encryptedChars = plaintextChars;
        mt19937 rng(static_cast<unsigned int>(time(nullptr)));
        shuffle(encryptedChars.begin(), encryptedChars.end(), rng);

        for (size_t i = 0; i < plaintextChars.size(); ++i) {
            encryptMap[plaintextChars[i]] = encryptedChars[i];
            decryptMap[encryptedChars[i]] = plaintextChars[i];
        }

        ofstream keyOut(keyFile);
        for (auto& pair : encryptMap) {
            keyOut << pair.first << ' ' << pair.second << '\n';
        }
        keyOut.close();

        cout << "\nSet a password for decryption: ";
        getline(cin, password);
        cout << "[OK] Password set successfully.\n";

        string choice;
        cout << "\nWould you like to save the encryption key permanently? (y/n): ";
        getline(cin, choice);

        if (choice == "y" || choice == "Y") {
            keepKey = true;
            cout << "WARNING: Keep your key secure. Anyone with this file can decrypt your messages.\n";
            cout << "[OK] Key will be saved to: " << keyFile << "\n";
        } else {
            keepKey = false;
            cout << "[INFO] Key will be securely deleted when program exits.\n";
        }
    }

    ~Encryptor() {
        for (const auto& file : encryptedFiles) {
            remove(file.c_str());
        }
        if (!keepKey) {
            remove(keyFile.c_str());
            cout << "\n[INFO] Key file deleted for your security.\n";
        } else {
            cout << "\n[INFO] Key file retained at '" << keyFile << "'\n";
        }
        cout << "[INFO] Temporary encrypted files cleaned up.\n";
    }

    void saveKeyPermanently() {
        if (keepKey) {
            cout << "[INFO] Key is already set to be saved permanently.\n";
        } else {
            keepKey = true;
            cout << "WARNING: Anyone with access to '" << keyFile << "' can decrypt your messages.\n";
            cout << "[OK] Key will now be saved permanently at: " << keyFile << "\n";
        }
    }

    string encrypt(const string& message) {
        string encrypted;
        for (char c : message) {
            if (encryptMap.count(c)) encrypted += encryptMap[c];
            else encrypted += c;
        }
        return encrypted;
    }

    string decrypt(const string& message) {
        string decrypted;
        for (char c : message) {
            if (decryptMap.count(c)) decrypted += decryptMap[c];
            else decrypted += c;
        }
        return decrypted;
    }

    void encryptToFile(const string& message, const string& filename) {
        string encrypted = encrypt(message);
        ofstream out(filename);
        out << encrypted;
        out.close();
        encryptedFiles.push_back(filename);
        cout << "[OK] Message encrypted and saved to '" << filename << "'\n";
    }

    void decryptFromChosenFile() {
        if (encryptedFiles.empty()) {
            cout << "[!] No encrypted files found.\n";
            return;
        }

        cout << "\nAvailable Encrypted Files:\n";
        for (size_t i = 0; i < encryptedFiles.size(); ++i) {
            cout << "  " << (i + 1) << ". " << encryptedFiles[i] << '\n';
        }

        cout << "Select file number to decrypt: ";
        int choice;
        cin >> choice;
        cin.ignore();

        if (choice < 1 || choice > static_cast<int>(encryptedFiles.size())) {
            cout << "[!] Invalid selection.\n";
            return;
        }

        string selectedFile = encryptedFiles[choice - 1];
        string inputPassword;
        cout << "Enter password to decrypt: ";
        getline(cin, inputPassword);

        if (inputPassword != password) {
            cout << "[!] Incorrect password. Access denied.\n";
            return;
        }

        ifstream in(selectedFile);
        if (!in.is_open()) {
            cout << "[!] Could not open '" << selectedFile << "'\n";
            return;
        }

        string encrypted, line;
        while (getline(in, line)) {
            encrypted += line;
        }
        in.close();

        cout << "\nDecrypted Message:\n" << decrypt(encrypted) << '\n';
    }

    void viewEncryptedFiles() {
        if (encryptedFiles.empty()) {
            cout << "[!] No encrypted files available.\n";
            return;
        }

        cout << "\nEncrypted Files:\n";
        for (size_t i = 0; i < encryptedFiles.size(); ++i) {
            cout << "  " << (i + 1) << ". " << encryptedFiles[i] << '\n';
        }

        cout << "Select file number to view: ";
        int choice;
        cin >> choice;
        cin.ignore();

        if (choice < 1 || choice > static_cast<int>(encryptedFiles.size())) {
            cout << "[!] Invalid selection.\n";
            return;
        }

        ifstream in(encryptedFiles[choice - 1]);
        if (!in.is_open()) {
            cout << "[!] Could not open file.\n";
            return;
        }

        string line;
        cout << "\nContents of '" << encryptedFiles[choice - 1] << "':\n";
        while (getline(in, line)) {
            cout << line << '\n';
        }
        in.close();
    }

    void deleteEncryptedFile() {
        if (encryptedFiles.empty()) {
            cout << "[!] No encrypted files to delete.\n";
            return;
        }

        cout << "\nSelect a file to delete:\n";
        for (size_t i = 0; i < encryptedFiles.size(); ++i) {
            cout << "  " << (i + 1) << ". " << encryptedFiles[i] << '\n';
        }

        cout << "Enter file number to delete: ";
        int choice;
        cin >> choice;
        cin.ignore();

        if (choice < 1 || choice > static_cast<int>(encryptedFiles.size())) {
            cout << "[!] Invalid selection.\n";
            return;
        }

        string fileToDelete = encryptedFiles[choice - 1];

        if (fileToDelete == keyFile) {
            cout << "[!] You cannot delete the encryption key file.\n";
            return;
        }

        if (remove(fileToDelete.c_str()) == 0) {
            encryptedFiles.erase(encryptedFiles.begin() + (choice - 1));
            cout << "[OK] File '" << fileToDelete << "' deleted successfully.\n";
        } else {
            cout << "[!] Failed to delete '" << fileToDelete << "'.\n";
        }
    }

    void showKeyPreview() const {
        cout << "\nEncryption Key Mapping:\n";
        cout << left << setw(12) << "Plain" << setw(12) << "Encrypted"
             << " | " << left << setw(12) << "Encrypted" << setw(12) << "Decrypted" << '\n';
        cout << string(52, '-') << '\n';

        for (char c = 32; c <= 126; ++c) {
            char e = encryptMap.at(c);
            char d = decryptMap.at(e);
            cout << "'" << c << "'" << setw(9) << " " << "'" << e << "'" << setw(9) << " "
                 << " | "
                 << "'" << e << "'" << setw(9) << " " << "'" << d << "'" << '\n';
        }
    }

    void showWarning() const {
        cout << "\nSECURITY NOTICE:\n"
             << "All encrypted files and the key will be deleted automatically upon exit,\n"
             << "unless you chose to save the key. Store the key file securely.\n";
    }
};

void showMenu() {
    cout << "\n========= ENCRYPTION TOOL MENU =========\n"
         << "1. Encrypt message and print\n"
         << "2. Encrypt message and save to file\n"
         << "3. View an encrypted file\n"
         << "4. Decrypt a selected file (password required)\n"
         << "5. Delete an encrypted file\n"
         << "6. Show key mapping\n"
         << "7. Exit\n"
         << "8. Save key file permanently\n"
         << "========================================\n"
         << "Choose an option: ";
}

int main() {
    Encryptor enc;
    enc.showWarning();

    int choice;
    string input, filename;

    do {
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "\nEnter message to encrypt: ";
                getline(cin, input);
                cout << "\n[Encrypted]: " << enc.encrypt(input) << '\n';
                break;

            case 2:
                cout << "\nEnter message to encrypt: ";
                getline(cin, input);
                cout << "Enter filename to save encrypted message (e.g., secret1.txt): ";
                getline(cin, filename);
                enc.encryptToFile(input, filename);
                break;

            case 3:
                enc.viewEncryptedFiles();
                break;

            case 4:
                enc.decryptFromChosenFile();
                break;

            case 5:
                enc.deleteEncryptedFile();
                break;

            case 6:
                enc.showKeyPreview();
                break;

            case 7:
                cout << "\nExiting securely...\n";
                break;

            case 8:
                enc.saveKeyPermanently();
                break;

            default:
                cout << "[!] Invalid option. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}

