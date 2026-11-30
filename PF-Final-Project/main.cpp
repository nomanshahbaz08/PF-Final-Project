#include<iostream>
#include<iomanip>
#include<fstream>
#include<string>
#include<cctype>
using namespace std;
const int maxsize = 1500;
bool loadwords(string& filename, string arr[], int& wordcount) {
	int linenum = 0;
	int wordcount = 0;
	ifstream fin(filename);
	if (!fin.is_open()) {
		cout << "File not opened" << endl;
	}
	string line;
	while (getline(fin, line)) {
		linenum++;
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty()) {
			continue;
		}
		bool letters = false;
		for (int i = 0; i < static_cast<int>(line.length()); i++) {
			unsigned char ch = static_cast<unsigned char>(line[i]);
			if (!isalpha(ch)) {
				letters = false;
				break;
			}
			line[i] = static_cast<char>(toupper(ch));
		}
		if (line.length() != 5 || !letters) {
			cout << "Line " << linenum << " skipped " << endl;
			continue;
		}
		if (wordcount >= maxsize) {
			cout << "Maximum word capacity reached. Remaining lines ignored." << endl;
			break;
		}

		arr[wordcount] = line;
		wordcount++;
	}
   fin.close();

	if (wordcount == 0) {
		cout << "No valid 5 letter words found" << endl;
		return false;
	}
	return true;
}
string answer_selection(bool testmode, string test_Answer) {
	if (testmode == true) {
		for (int i = 0; i < test_Answer.length(); i++) {
	     test_Answer[i] = to_Upper(test_Answer[i]);
		}
		return test_Answer;
	}
	else {
		int number = rand() % wordcount;
		return words[number];
	}
}

string guessinput() {
	string guess;
	cout << "Enter your guess: ";
	cin >> guess;
	for (int i = 0; i < guess.length(); i++) {
		guess[i] = static_cast<char>(toupper(static_cast<unsigned char>(guess[i])));
	}
	return guess;
}
bool validguess(const string& guess) {
	if (guess.length() != 5) {
		return false;
	}
	for (int i = 0; i < guess.length(); i++) {
		unsigned char ch = static_cast<unsigned char>(guess[i]);
		if (!isalpha(ch)) {
			return false;
		}
	}

	return true;
}
void score(const string& guess, const string& answer, char feedback[5]) {
	const int wordlen = 5;
	bool answerUsed[wordlen] = { false, false, false, false, false };

	for (int i = 0; i < wordlen; i++) {
		feedback[i] = '.';
	}
	for (int i = 0; i < wordlen; i++) {
		if (guess[i] == answer[i]) {
			feedback[i] = 'G';
			answerUsed[i] = true;
		}
	}
	for (int i = 0; i < wordlen; i++) {
		if (feedback[i] == 'G') {
			continue;
		}
		for (int j = 0; j < wordlen; j++) {
			if (!answerUsed[j] && guess[i] == answer[j]) {
				feedback[i] = 'Y';
				answerUsed[j] = true;
				break;
			}
		}
	}
}

int main() {




	return 0;
}