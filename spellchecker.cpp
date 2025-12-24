#include <iostream>
#include <fstream>
#include <set>
#include <vector>
#include <string>

using namespace std;

string toLower(string s) {
    for (char& c : s)
        c = tolower(static_cast<unsigned char>(c));
    return s;
}


bool isWordChar(char c) {
    return isalnum(static_cast<unsigned char>(c)) || c == '-';
}


vector<string> generateSimilar(const string& word, const set<string>& dict) {
    vector<string> result;
    string w = toLower(word);
    const string alphabet = "abcdefghijklmnopqrstuvwxyz0123456789-";

    // замена
    for (size_t i = 0; i < w.size(); ++i) {
        for (char c : alphabet) {
            if (c == w[i]) continue;
            string tmp = w;
            tmp[i] = c;
            if (dict.count(tmp))
                result.push_back(tmp);
        }
    }

    // удаление
    for (size_t i = 0; i < w.size(); ++i) {
        string tmp = w.substr(0, i) + w.substr(i + 1);
        if (dict.count(tmp))
            result.push_back(tmp);
    }

    // добавление
    for (size_t i = 0; i <= w.size(); ++i) {
        for (char c : alphabet) {
            string tmp = w.substr(0, i) + c + w.substr(i);
            if (dict.count(tmp))
                result.push_back(tmp);
        }
    }

    return result;
}


int main() {
    ifstream dictFile("dictionary.txt");
    ifstream textFile("input.txt");
    ofstream outFile("output.txt");
    ofstream dictAppend("dictionary.txt", ios::app);
    if (!dictAppend) {
        cerr << "Cannot open dictionary for writing\n";
        return 1;
    }
    if (!dictFile || !textFile || !outFile) {
        cerr << "Error opening files\n";
        return 1;
    }

    // читаем словарь
    set<string> dictionary;
    string word;
    while (dictFile >> word)
        dictionary.insert(toLower(word));

    string currentWord;
    char c;

    while (textFile.get(c)) {
        if (isWordChar(c)) {
            currentWord += c;
        }
        else {
            if (!currentWord.empty()) {
                string lw = toLower(currentWord);

                if (dictionary.count(lw)) {
                    outFile << currentWord;
                }
                else {
                    cout << "Unknown word: " << currentWord << "\n";

                    auto variants = generateSimilar(currentWord, dictionary);
                    if (!variants.empty()) {
                        cout << "Similar words:\n";
                        for (size_t i = 0; i < variants.size() && i < 5; ++i)
                            cout << i + 1 << ") " << variants[i] << "\n";
                    }

                    cout << "Choose:\n"
                        << "1 - replace\n"
                        << "2 - add to dictionary\n"
                        << "3 - ignore\n> ";

                    int choice;
                    cin >> choice;

                    if (choice == 1 && !variants.empty()) {
                        int idx;
                        cout << "Enter number: ";
                        cin >> idx;
                        if (idx >= 1 && idx <= (int)variants.size())
                            outFile << variants[idx - 1];
                        else
                            outFile << currentWord;
                    }
                    else if (choice == 2) {
                        dictionary.insert(lw);
                        dictAppend  << lw << '\n';
                        outFile << currentWord;
                    }
                    else {
                        outFile << currentWord;
                    }
                }
                currentWord.clear();
            }
            outFile << c; 
        }
    }

    if (!currentWord.empty())
        outFile << currentWord;

    return 0;
}
