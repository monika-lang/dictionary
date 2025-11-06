#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <map>

using namespace std;

class Dictionary
{
	map<std::string, std::string> dictionary;
public:
	Dictionary() {};

	void Search() {
		cout << "Enter the keyword for the pair you are looking for: " << endl;
		string temp;
		cin.ignore();
		getline(cin, temp);
		map<string, string>::iterator it = dictionary.begin();
		for (it; it != dictionary.end(); it++) {
			if (it->first == temp) {
				break;
			}
		}
		if (it == dictionary.end()) {
			cout << "Key and word pair not found." << endl;
		}
		else {
			cout << "{ " << it->first << " : " << it->second << " }" << endl;
		}
	}

	void AddPair() {
		cout << "Enter the new key: " << endl;
		string temp;
		cin.ignore();
		getline(cin, temp);

		cout << "Enter the new word: " << endl;
		string word;
		getline(cin, word);

		dictionary[temp] = word;
	}

	void PrintAllPairs() {
		for (auto l_it = dictionary.begin(); l_it != dictionary.end(); l_it++) {
			cout << "{ " << l_it->first << " : " << l_it->second << " } ";
		}
		cout << endl;
	}

	void EditPair() {
		PrintAllPairs();
		cout << "Enter the key of the pair you wish to edit: ";
		string temp;
		cin.ignore();
		getline(cin, temp);

		string og_key, og_word;
		for (auto l_it = dictionary.begin(); l_it != dictionary.end(); l_it++) {
			if (l_it->first == temp) {
				og_key = l_it->first;
				og_word = l_it->second;
				dictionary.erase(l_it);
				break;
			}
		}
		cout << "Original key and word pair: { " << og_key << " : " << og_word << " } " << endl;
		AddPair();
	}

	void DeletePair() {
		PrintAllPairs();
		cout << "Enter the key of the pair you wish to delete: ";
		string temp;
		cin.ignore();
		getline(cin, temp);
		for (auto l_it = dictionary.begin(); l_it != dictionary.end(); l_it++) {
			if (l_it->first == temp) {
				dictionary.erase(l_it);
				break;
			}
		}
	}

	void SaveFile() {
		ofstream file("Dictionary.bin", ios::out | ios::binary);

		if (!file.is_open()) {
			cerr << "Error: could not open file for saving.\n"; // cerr - error displayer in consoles
			return;
		}

		size_t count = dictionary.size();
		file.write(reinterpret_cast<const char*>(&count), sizeof(count));

		for (auto it : dictionary) {
			size_t key_length = it.first.size();
			size_t word_length = it.second.size();

			file.write(reinterpret_cast<const char*>(&key_length), sizeof(key_length));
			file.write(it.first.c_str(), key_length);
			file.write(reinterpret_cast<const char*>(&word_length), sizeof(word_length));
			file.write(it.second.c_str(), word_length);
		}
	}

	void LoadFile() {
		ifstream file("Dictionary.bin", ios::in | ios::binary);

		if (!file.is_open()) {
			cerr << "Error: could not open file for loading.\n";
			return;
		}

		dictionary.clear();
		size_t count;
		file.read(reinterpret_cast<char*>(&count), sizeof(count));

		for (size_t i = 0; i < count; ++i) {
			size_t key_length, word_length;
			file.read(reinterpret_cast<char*>(&key_length), sizeof(key_length));
			string key(key_length, '\0');
			file.read(&key[0], key_length);

			file.read(reinterpret_cast<char*>(&word_length), sizeof(word_length));
			string word(word_length, '\0');
			file.read(&word[0], word_length);

			dictionary[key] = word;
		}
	}
};

