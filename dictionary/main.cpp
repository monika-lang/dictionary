#include <iostream>
#include <string>
#include <map>
#include"Dictionary.h"
using namespace std;

int Menu() {

	cout << "1. Find a word by its keyword." << endl;
	cout << "2. Add key and word pair to the dictionary." << endl;
	cout << "3. Edit a key and word pair in the dictionary." << endl;
	cout << "4. Delete a key and word pair in the dictionary." << endl;
	cout << "5. Save the dictionary to a file." << endl;
	cout << "6. Load the dictionary from a file." << endl;
	cout << "7. Print the dictionary." << endl;
	cout << "8. Exit." << endl;
	int a;

	cin >> a;

	return a;

};



int main() {
	Dictionary dic;

	bool isExit = false;

	while (!isExit) {
		system("cls");
		int select = Menu();

		if (select == 1) {
			system("cls");
			dic.Search();
			system("pause");
		}
		else if (select == 2) {
			system("cls");
			dic.AddPair();
			cout << "Pair added." << endl;
			system("pause");
		}
		else if (select == 3) {
			system("cls");
			dic.EditPair();
			cout << "Pair inserted successfuly :D" << endl;
			system("pause");
		}
		else if (select == 4) {
			system("cls");
			dic.DeletePair();
			cout << "Pair deleted successfuly :D" << endl;
			system("pause");
		}
		else if (select == 5) {
			system("cls");
			dic.SaveFile();
			cout << "Dictionary Saved successfully :D" << endl;
			system("pause");
		}
		else if (select == 6) {
			system("cls");
			dic.LoadFile();
			cout << "Dictionary Loaded successfully :D" << endl;
			system("pause");
		}
		else if (select == 7) {
			system("cls");
			
			dic.PrintAllPairs();
			
			system("pause");
		}
		else if (select == 8) {
			system("cls");

			cout << "Thank you for using this program :D" << endl;

			system("pause");

			isExit = true;
		}
		else {
			system("cls");
			cout << "Wrong number :(" << endl;
			system("pause");
		}

	}
}