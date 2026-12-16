#include<iostream>
#include<iomanip>
#include<fstream>
#include<string>
#include<cctype>
#include<cstdlib>
#include<ctime>
using namespace std;
const int maxsize = 1500;
int gamesPlayed = 0;
int gamesWon = 0;
int currentStreak = 0;
int bestStreak = 0;
int guessDist[6] = { 0, 0, 0, 0, 0, 0 };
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

bool guessinput(string& guess) {
	cout << "Enter your guess: ";
	if (!(cin >> guess)) {
		cin.clear();
		cin.ignore(1000, '\n');
		return false;
	}
	for (int i = 0; i < guess.length(); i++) {
		guess[i] = toupper(guess[i]);
	}
	return true;
}
bool validguess(string guess, string words[], int wordcount) {
	if (guess.length() != 5) {
		return false;
	}
	for (int i = 0; i < guess.length(); i++) {
		if (!isalpha(guess[i])) {
			return false;
		}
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

char keyboard[26];
void setTileColor(char state) {
	if (state == 'G') {
		cout << "\033[42;97;1m";       // Green background, bold white text
	}
	else if (state == 'Y') {
		cout << "\033[43;30;1m";       // Yellow background, bold dark text
	}
	else if (state == 'X') {
		cout << "\033[48;5;239;97m";   // Dark grey background, white text
	}
	else {
		cout << "\033[48;5;250;30m";   // Soft dim-white / light-grey unused tile
	}
}

void resetColor() {
	cout << "\033[0m";
}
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
void drawBoard(string guesses[], string feedback[], int count) {
	cout << endl << "=== WORDLE BOARD ===" << endl << endl;
	for (int row = 0; row < 6; row++) {
		for (int col = 0; col < 5; col++) {
			char letter = ' ';
			char state = 'U';
			if (row < count && col < static_cast<int>(guesses[row].length())) {
				letter = guesses[row][col];
				if (col < static_cast<int>(feedback[row].length())) {
					state = feedback[row][col];
				}
			}
			setTileColor(state);
			cout << " " << letter << " ";
			resetColor();
			cout << " ";
		}
		cout << endl << endl;
	}
}
void showKeyboard() {
	cout << endl << "=== KEYBOARD ===" << endl;
	const char* rows[3] = { "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM" };
	const char* indents[3] = { "", " ", "  " };

	for (int r = 0; r < 3; r++) {
		cout << indents[r];
		for (int i = 0; rows[r][i] != '\0'; i++) {
			char ch = rows[r][i];
			int index = ch - 'A';
			char state = keyboard[index];
			setTileColor(state);
			cout << " " << ch << " ";
			resetColor();
			cout << " ";
		}
		cout << endl;
	}
	cout << endl << "Legend: ";
	setTileColor('G'); cout << " G "; resetColor(); cout << " Correct spot   ";
	setTileColor('Y'); cout << " Y "; resetColor(); cout << " Wrong spot   ";
	setTileColor('X'); cout << " X "; resetColor(); cout << " Not in word   ";
	setTileColor('U'); cout << "   "; resetColor(); cout << " Unused" << endl;
}
void resetStats() {
	gamesPlayed = 0;
	gamesWon = 0;
	currentStreak = 0;
	bestStreak = 0;
	for (int i = 0; i < 6; i++) {
		guessDist[i] = 0;
	}
}

void loadStats(const string& filename) {
	resetStats();
	ifstream fin(filename);
	if (!fin.is_open()) {
		return;
	}

	int play, win, current, best;
	int dist[6];
	fin >> play >> win >> current >> best;
	for (int i = 0; i < 6; i++) {
		fin >> dist[i];
	}

	int distsum = 0;
	for (int i = 0; i < 6; i++) {
		if (dist[i] < 0) {
			resetStats();
			return;
		}
		distsum += dist[i];
	}

	if (play < 0 || win < 0 || current < 0 || best < 0 || win > play || current > best || distsum != win) {
		resetStats();
		return;
	}

	gamesPlayed = play;
	gamesWon = win;
	currentStreak = current;
	bestStreak = best;
	for (int i = 0; i < 6; i++) {
		guessDist[i] = dist[i];
	}
}

bool saveStats(const string& filename) {
	ofstream fout(filename);
	if (!fout.is_open()) {
		cout << "Could not open " << filename << " for writing." << endl;
		return false;
	}

	fout << gamesPlayed << " " << gamesWon << " " << currentStreak << " " << bestStreak << endl;
	for (int i = 0; i < 6; i++) {
		fout << guessDist[i] << (i < 5 ? " " : "");
	}
	fout << endl;
	return true;
}

void printStats() {
	double winRate = (gamesPlayed > 0) ? double(gamesWon) * 100.0 / gamesPlayed : 0.0;
	cout << endl << "STATISTICS" << endl;
	cout << "Games Played: " << gamesPlayed << endl;
	cout << "Win Percentage: " << fixed << setprecision(1) << winRate << "%" << endl;
	cout << "Current Streak: " << currentStreak << endl;
	cout << "Best Streak: " << bestStreak << endl;
	cout << "Guess Distribution:" << endl;
	for (int i = 0; i < 6; i++) {
		cout << "  " << (i + 1) << ": " << guessDist[i] << endl;
	}
}
void hint(const string& answer, string guesses[], int count) {
	int index = -1;

	for (int i = 0; i < 5; i++) {
		bool matched = false;
		for (int j = 0; j < count; j++) {
			if (guesses[j][i] == answer[i]) {
				matched = true;
				break;
			}
		}
		if (!matched) {
			index = i;
			break;
		}
	}

	if (index == -1) {
		index = rand() % 5;
	}

	cout << endl << "HINT" << endl;
	cout << "Letter '" << answer[index] << "' belongs in position " << (index + 1) << endl;
}
bool hardMode = false;
bool checkHardMode(string guess, string guesses[],
	string feedback[], int count){
	for (int i = 0; i < count; i++){
		for (int j = 0; j < 5; j++){
			if (feedback[i][j] == 'G'){
				if (guess[j] != guesses[i][j]){
					cout << "Green letter must stay in same position!" << endl;
					return false;
				}
			}
			if (feedback[i][j] == 'Y'){
				int found = 0;
				for (int k = 0; k < 5; k++){
					if (guess[k] == guesses[i][j] && k != j){
						found = 1;
					}
				}
				if (found == 0){
					cout << "Yellow letter must be used in another position!" << endl;
					return false;
				}
			}
		}
	}

	return true;
}
void showHistory(string guesses[], string feedback[], int count){
	cout << endl << "Previous Guesses:" << endl;
	for (int i = 0; i < count; i++){
		cout << guesses[i] << " - " << feedback[i] << endl;
	}
}
void gameLoop(string answer, string words[], int wordcount) {
	string guesses[6], feedback[6];
	int count = 0;
	resetKeyboard();
	while (count < 6) {
		drawBoard(guesses, feedback, count);
		showKeyboard();
		string guess;
		if (!guessinput(guess)) {
			cout << "Invalid input!" << endl;
			continue;
		}
		if (guess == "HINT") {
		    hint(answer, guesses, count);
			continue;
		}
		if (!validguess(guess, words, wordcount)) {
			cout << "Invalid guess! Try again." << endl;
			continue;
		}
		if (hardMode == true)
		{
			if (!checkHardMode(guess, guesses, feedback, count)){
				continue;
			}
		}
		char result[5];
		score(guess, answer, result);
		guesses[count] = guess;
		feedback[count] = string(result, 5); 
		cout << "Feedback:" << feedback[count] << endl;
		updateKeyboard(guess, feedback[count]);
		showKeyboard();
		count++;
		if (guess == answer) { 
			drawBoard(guesses, feedback, count);
			showKeyboard();
			cout << "You Win! Total guesses:" << count << endl;
			gamesPlayed++;
			gamesWon++;
			currentStreak++;
			if (currentStreak > bestStreak) {
				bestStreak = currentStreak;
			}
			if (count >= 1 && count <= 6) {
				guessDist[count - 1]++;
			}
			saveStats("stats.txt");
			printStats();
			return; 
		}
	}
	drawBoard(guesses, feedback, count);
	showKeyboard();
	cout << "Game Over! Correct answer was:" << answer << endl;
	gamesPlayed++;
	currentStreak = 0;
	saveStats("stats.txt");
	printStats();
}
void demoMode(string words[], int wordcount)
{
	string answer = words[rand() % wordcount];
	string guesses[6], feedback[6];
	int count = 0;
	resetKeyboard();

	cout << endl << "=== DEMO MODE ===" << endl;
	for (int i = 0; i < 6; i++)
	{
		string guess = words[rand() % wordcount];
		char result[5];
		score(guess, answer, result);

		guesses[count] = guess;
		feedback[count] = string(result, 5);
		updateKeyboard(guess, feedback[count]);
		count++;

		cout << endl << "Guess " << count << ": " << guess << endl;
		drawBoard(guesses, feedback, count);
		showKeyboard();

		if (guess == answer)
		{
			cout << "Computer Won!" << endl;
			return;
		}
	}
	cout << "Computer Lost! Answer: " << answer << endl;
}
int main() {
		srand(time(nullptr));
		string filename = "words.txt";
		string* words = new string[maxsize];
		int wordcount = 0;
		int choice=0;
		if (loadwords(filename, words, wordcount) == false){
		cout << "Could not load words from words.txt." << endl;
		delete[] words;
		return 0;
		}
		loadStats("stats.txt");
		do{
			cout << endl;
			cout << "1. Normal Game" << endl;
			cout << "2. Test Mode" << endl;
			cout << "3. Hard Mode ON/OFF" << endl;
			cout << "4. Statistics" << endl;
			cout << "5. Demo Mode" << endl;
			cout << "6. Quit" << endl;
			cout << "Enter choice:";
			cin >> choice;
			if (cin.fail()){
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input!" << endl;
			continue;
			}
			if (choice == 1){
			string answer = answer_selection(false, "", words, wordcount);
			gameLoop(answer, words, wordcount);
			}
			else if (choice == 2){
				string testAnswer;
				cout << "Enter test answer: ";
				if (!(cin >> testAnswer)) {
					cin.clear();
					cin.ignore(1000, '\n');
					cout << "Invalid input!" << endl;
					continue;
				}
				for (int i = 0; i < testAnswer.length(); i++){
				testAnswer[i] = toupper(testAnswer[i]);
				}
				if (validanswer(testAnswer, words, wordcount)){
				string answer = answer_selection(true, testAnswer, words, wordcount);
				gameLoop(answer, words, wordcount);
				}
				else{
					cout << "Invalid test answer!" << endl;
				}
			}
			else if (choice == 3){
				hardMode = !hardMode;
				if (hardMode)
					cout << "Hard Mode ON" << endl;
				else
					cout << "Hard Mode OFF" << endl;
			}
			else if (choice == 4){
				printStats();
			}
			else if (choice == 5) {
				demoMode(words, wordcount);
			}
			else if (choice == 6) {
				if (saveStats("stats.txt")) {
					cout << "Stats saved successfully!" << endl;
				}
				cout << "Game ended!" << endl;
			}
			else {
				cout << "Invalid choice!" << endl;
			}
		} 
		while (choice != 6);
		delete[] words;
		return 0;
	}
