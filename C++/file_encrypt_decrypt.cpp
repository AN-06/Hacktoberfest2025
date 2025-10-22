// Simple XOR file encryptor / decryptor
// Usage: program <encrypt|decrypt> <input_file> <output_file> <key_string>

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

bool process_file(const string &inPath, const string &outPath, const string &key) {
    if (key.empty()) {
        cerr << "Error: Key must not be empty.\n";
        return false;
    }

    ifstream in(inPath, ios::binary);
    if (!in) {
        cerr << "Error: Could not open input file: " << inPath << "\n";
        return false;
    }

    ofstream out(outPath, ios::binary);
    if (!out) {
        cerr << "Error: Could not create output file: " << outPath << "\n";
        return false;
    }

    size_t keyLen = key.size();
    size_t i = 0;
    char ch;
    while (in.get(ch)) {
        char outCh = ch ^ key[i % keyLen];
        out.put(outCh);
        ++i;
    }

    in.close();
    out.close();
    return true;
}

int main(int argc, char** argv) {
    if (argc != 5) {
        cout << "Usage: " << argv[0] << " <encrypt|decrypt> <input_file> <output_file> <key_string>\n";
        return 1;
    }

    string mode = argv[1];
    string inputFile = argv[2];
    string outputFile = argv[3];
    string key = argv[4];

    if (mode != "encrypt" && mode != "decrypt") {
        cerr << "First argument must be 'encrypt' or 'decrypt'.\n";
        return 1;
    }

    // XOR encryption is symmetric: encrypt and decrypt are the same operation
    bool ok = process_file(inputFile, outputFile, key);
    if (!ok) return 1;

    cout << (mode == "encrypt" ? "Encryption" : "Decryption") << " completed: " << outputFile << "\n";
    return 0;
}
