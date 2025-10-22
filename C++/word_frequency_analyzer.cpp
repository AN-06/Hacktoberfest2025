
// Counts and ranks the frequency of words in a given text file.


#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <sstream>
#include <cctype>
using namespace std;

// Helper function to clean punctuation from a word
string cleanWord(const string& word) {
    string cleaned;
    for (char c : word) {
        if (isalpha(c) || c == '\'')
            cleaned += tolower(c);
    }
    return cleaned;
}

int main() {
    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file.\n";
        return 1;
    }

    unordered_map<string, int> freq;
    string line, word;

    while (getline(file, line)) {
        stringstream ss(line);
        while (ss >> word) {
            string cleaned = cleanWord(word);
            if (!cleaned.empty())
                freq[cleaned]++;
        }
    }
    file.close();

    vector<pair<string, int>> sortedWords(freq.begin(), freq.end());
    sort(sortedWords.begin(), sortedWords.end(),
         [](auto &a, auto &b) { return b.second < a.second; });

    cout << "\n📊 Word Frequency Analysis:\n";
    for (int i = 0; i < min(10, (int)sortedWords.size()); i++) {
        cout << sortedWords[i].first << " : " << sortedWords[i].second << endl;
    }

    cout << "\n✅ Analysis complete. Found " << freq.size() << " unique words.\n";
    return 0;
}
