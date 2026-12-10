#include<iostream>
#include<iomanip>
#include<fstream>
#include<string>
#include<cctype>
#include<cstdlib>
#include<ctime>
using namespace std;
const int maxsize = 1500;
bool loadwords(string& filename, string arr[], int& wordcount) {
	int linenum = 0;
	 wordcount = 0;
	ifstream fin(filename);
	if (!fin.is_open()) {
		cout << "File not opened" << endl;
		return false;
	}
	string line;
	while (getline(fin, line)) {
		linenum++;
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		bool letters = true;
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
bool validanswer(const string& answer, string words[], int wordcount) {
	if (answer.length() != 5) {
		return false;
	}
	for (int i = 0; i < wordcount; i++) {
		if (words[i] == answer) {
			return true;
		}
	}
	return false;
}
string answer_selection(bool testmode, string test_Answer, string words[], int wordcount) {
	if (testmode == true) {
		for (int i = 0; i < test_Answer.length(); i++) {
	     test_Answer[i] = toupper(test_Answer[i]);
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
bool validguess(const string& guess, string words[], int wordcount) {
	if (guess.length() != 5) {
		return false;
	}
	for (int i = 0; i < wordcount; i++) {
		if (words[i] == guess) {
			return true;
		}
	}
	return false;
}
void score(const string& guess, const string& answer, char feedback[5]) {
	const int wordlen = 5;
	bool answerUsed[wordlen] = { false, false, false, false, false };

	for (int i = 0; i < wordlen; i++) {
		feedback[i] = '-';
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
void showHistory(string guesses[], string feedback[], int count) {
	cout << endl;
	cout << "Previous Guesses:" << endl;
	for (int i = 0; i < count; i++) {
		cout << guesses[i] << endl;
		cout << feedback[i] << endl;
	}
}
char keyboard[26];
void resetKeyboard()
{
	for (int i = 0; i < 26; i++)
	{
		keyboard[i] = ' ';
	}
}
void updateKeyboard(string guess, string result)
{
	for (int i = 0; i < 5; i++)
	{
		int index = guess[i] - 'A';

		if (result[i] == 'G')
		{
			keyboard[index] = 'G';
		}
		else if (result[i] == 'Y')
		{
			if (keyboard[index] != 'G')
				keyboard[index] = 'Y';
		}
		else
		{
			if (keyboard[index] == ' ')
				keyboard[index] = 'X';
		}
	}
}

void showKeyboard()
{
	cout << endl << "Alphabet Keyboard:" << endl;
	for (int i = 0; i < 26; i++)
	{
		cout << char('A' + i) << " - ";
		if (keyboard[i] == 'G')
			cout << "Green";
		else if (keyboard[i] == 'Y')
			cout << "Yellow";
		else if (keyboard[i] == 'X')
			cout << "Gray";
		else
			cout << "Unused";
		cout << "   ";
		if ((i + 1) % 5 == 0)
			cout << endl;
	}
}

void gameLoop(string answer, string words[], int wordcount) {
	string guesses[6], feedback[6];
	int count = 0;
	while (count < 6) {
		if (count > 0) {
			showHistory(guesses, feedback, count);
		}
		string guess = guessinput();
		if (!validguess(guess, words, wordcount)) {
			cout << "Invalid guess! Try again." << endl;
			continue; 
		}
		char result[5];
		score(guess, answer, result);
		guesses[count] = guess;
		feedback[count] = string(result, 5); 
		cout << "Feedback:" << feedback[count] << endl;
		count++;
		if (guess == answer) { 
			cout << "You Win! Total guesses:" << count << endl;
			return; 
		}
	}
	cout << "Game Over! Correct answer was:" << answer << endl;
}
int main() {
	srand(static_cast<unsigned int>(time(nullptr)));
	string filename = "words.txt";
	string* words = new string[maxsize];
	int wordcount = 0;
	if (loadwords(filename, words, wordcount) == false) {
		cout << "Could not load words from words.txt." << endl;
		delete[] words;
		return 0;
	}
	int choice;
	cout << "WORDLE GAME" << endl;
	cout << "1. Normal Game" << endl;
	cout << "2. Test Mode" << endl;
	cout << "Enter choice: ";
	cin >> choice;
	bool testmode = false;
	string testAnswer = "";
	if (choice == 2) {
			testmode = true;
			cout << "Enter test answer: ";
			cin >> testAnswer;
			for (int i = 0; i < testAnswer.length(); i++) {
				testAnswer[i] = toupper(testAnswer[i]);
			}
			if (!validanswer(testAnswer, words, wordcount)) {
				cout << "Invalid test answer! Must be a valid 5-letter word." << endl;
				delete[] words;
				return 0;
			}
		}
	else if (choice != 1) {
		cout << "Invalid choice!" << endl;
		delete[] words;
		return 0;
	}
	string answer = answer_selection(testmode, testAnswer, words, wordcount);
	gameLoop(answer, words, wordcount);
	delete[] words;
	return 0;
}