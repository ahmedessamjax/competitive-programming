#include <bits/stdc++.h>
using namespace std;

#define ln cout << '\n'

const string questionFileName{"Questions.txt"};
const string usersFileName{"users.txt"};

struct User {
	string name;
	string username;
	string password;
	string email;
	int id;
	bool allow_anonymous_questions;
	User() {
		name = username = password = email = "";
		id = -1;
		allow_anonymous_questions = false;
	}
	User(vector<string> tokens) {
		id = stoi(tokens[0]);
		username = tokens[1];
		password = tokens[2];
		name = tokens[3];
		email = tokens[4];
		allow_anonymous_questions = stoi(tokens[5]);
	}
	User& operator=(const User& other) {
		id = other.id;
		username = other.username;
		password = other.password;
		email = other.email;
		allow_anonymous_questions = other.allow_anonymous_questions;
		return *this;
	}
};
struct Question {
	int id, parentId, order, from, to;
	bool anonymous_question;
	string body, ans;
	Question() {
		id = from = to = parentId = -1;
		order = 0;
		body = ans = " ";
		anonymous_question = false;
		order = 0;
	}

	Question(int _parentId, int _id, int _from, int _to, string _body,
		 string _ans, bool _anonymous_question) {
		id = _id;
		from = _from;
		to = _to;
		body = _body;
		ans = _ans;
		parentId = _parentId;
		anonymous_question = _anonymous_question;
		order = 0;
	}
	Question(vector<string>& tokens) {
		parentId = stoi(tokens[0]);
		id = stoi(tokens[1]);
		from = stoi(tokens[2]);
		to = stoi(tokens[3]);
		body = tokens[4];
		ans = tokens[5];
		anonymous_question = (tokens[6] != "0") ? true : false;
		order = stoi(tokens[7]);
	}
	Question& operator=(const Question& other) {
		parentId = other.parentId;
		id = other.id;
		from = other.from;
		to = other.to;
		body = other.body;
		ans = other.ans;
		anonymous_question = other.anonymous_question;
		order = other.order;
		return *this;
	}
	bool operator<(Question q) const { return id < q.id; }
	ofstream openQuestionFileWrite(ios::openmode mode = ios::app) {
		ofstream questionWriter(questionFileName, mode);
		if (!questionWriter.is_open()) {
			questionWriter << "Can't Open Questions File\n";
		}
		return questionWriter;
	}
	ifstream openQuestionFileRead() {
		ifstream questionReader(questionFileName, ios::in);
		if (!questionReader.is_open()) {
			cout << "Can't Open Questions File\n";
		}
		return questionReader;
	}
	void print(bool thread = false) {
		string from_str =
		    (anonymous_question == 1) ? "ANONYMOUS" : to_string(from);
		string threadString1 =
		    (thread) ? string(10, ' ') + "Thread: " : "";
		string threadString2 =
		    (thread) ? string(10, ' ') + "Thread: " : "       ";
		string tmp_ans = (ans == " ") ? "(NOT ANSWERED YET)" : ans;
		printf(
		    "%s Question Id(%d) from User (%s) Question: %s\n %s "
		    "Answer: "
		    "%s\n",
		    threadString1.c_str(), id, from_str.c_str(), body.c_str(),
		    threadString2.c_str(), tmp_ans.c_str());
	}
	const char delimter = ';';
	void add() {
		ofstream writer = openQuestionFileWrite();
		writer << parentId << delimter << id << delimter << from
		       << delimter << to << delimter << body << delimter << ans
		       << delimter << anonymous_question << delimter << order
		       << '\n';
		writer.close();
	}
	vector<string> splitStringStream(stringstream& ss) {
		string token;
		char delimiter = ';';
		vector<string> tokens;
		while (getline(ss, token, delimiter)) {
			tokens.push_back(token);
		}
		return tokens;
	}
	void remove(int questionId, int userId) {
		ifstream reader = openQuestionFileRead();
		vector<string> lines;
		string currentLine;
		while (getline(reader, currentLine)) {
			stringstream ss(currentLine);
			vector<string> tokens = splitStringStream(ss);
			Question q(tokens);
			if ((q.id == questionId && q.from == userId) ||
			    q.parentId == questionId) {
				continue;
			}
			lines.push_back(currentLine);
		}
		reader.close();
		ofstream writer = openQuestionFileWrite(ios::trunc);
		for (auto line : lines) {
			writer << line << '\n';
		}
		writer.close();
	}
};
struct System {
	int usersCount = 0;
	int questionCount = 0;
	const string usersCountFile = "number_of_users.txt";
	const string questionCountFile = "number_of_questions.txt";
	ifstream OpenUsersCountFileRead() {
		ifstream reader(usersCountFile, ios::in);
		if (!reader.is_open()) {
			cout << "Can't Open Users Count File\n";
		}
		return reader;
	}
	void getNumberOfUsers() {
		ifstream numberOfUsersReader = OpenUsersCountFileRead();
		string line;
		getline(numberOfUsersReader, line);
		stringstream ss(line);
		ss >> usersCount;
		numberOfUsersReader.close();
	}

	ifstream OpenQuestionCountFileRead() {
		ifstream reader(questionCountFile, ios::in);
		if (!reader.is_open()) {
			cout << "Can't Open Users Count File\n";
		}
		return reader;
	}
	void getNumberOfQuestions() {
		ifstream numberOfQuestionsReader = OpenQuestionCountFileRead();
		string line;
		getline(numberOfQuestionsReader, line);
		stringstream ss(line);
		ss >> questionCount;
		numberOfQuestionsReader.close();
	}

	void addNumberOfUsers() {
		ofstream numberOfUsersWriter(usersCountFile, ios::trunc);
		numberOfUsersWriter << usersCount;
	}
	void addNumberOfQuestions() {
		ofstream numberOfUsersWriter(questionCountFile, ios::trunc);
		numberOfUsersWriter << questionCount;
	}

	void printLoginMenu() {
		string indent(10, ' ');
		cout << "Menu:\n";
		vector<string> logins = {"1: Login", "2: Sign Up"};
		for (auto line : logins) {
			cout << indent << line << '\n';
		}
		cout << "Enter number in range [1-2]: ";
	}

	void print_menu() {
		vector<string> menu = {"1: Print Questions to Me",
				       "2: Print Questions From Me",
				       "3: Answer Question",
				       "4: Delete Question",
				       "5: Ask Question",
				       "6: List System Users",
				       "7: Feed",
				       "8: Logout"};
		for (string s : menu) cout << s << '\n';
		cout << "Enter number in range [1-8]: ";
	}

	void menu(User user, bool& end) {
		int choice;
		print_menu();
		cin >> choice;
		if (!(choice >= 1 and choice <= 8)) {
			cout << "ERROR: Invalid number... Try again\n";
		}
		if (choice == 1) {
			printQuestionsToUser(user);
		}
		if (choice == 2) {
			printQuestionsFromUser(user);
		}
		if (choice == 3) {
			answerQuestion();
		}
		if (choice == 4) {
			deleteQuestion(user);
		}
		if (choice == 5) {
			askQuestion(user);
		}
		if (choice == 6) {
			listAllUsers();
		}
		if (choice == 7) {
			printQuestionsFeed();
		}
		if (choice == 8) {
			end = false;
			return;
		}
	}

	void start(bool& end) {
		printLoginMenu();
		getNumberOfUsers();
		getNumberOfQuestions();
		int choice;
		cin >> choice;
		if (!(choice >= 1 and choice <= 2)) {
			cout << "Wrong choice... Try again\n";
			return;
		}
		User user;
		if (choice == 1) {
			if (login(user))
				while (end) menu(user, end);
		} else {
			signUp();
		}
		return;
	}
	ifstream UsersFileReader() {
		ifstream usersReader(usersFileName, ios::in);
		if (!usersReader.is_open()) {
			cout << "Can't Open Users file\n";
		}
		return usersReader;
	}
	bool checkUserExsist(User& _user) {
		ifstream usersReader = UsersFileReader();
		string line;
		while (getline(usersReader, line)) {
			stringstream ss(line);
			vector<string> tokens = splitString(ss, ';');
			User user(tokens);
			if (user.username == _user.username &&
			    user.password == _user.password) {
				_user = user;
				return true;
			}
		}
		return false;
	}

	bool login(User& user) {
		cout << "Enter username & password: ";
		cin >> user.username;
		cin >> user.password;
		return checkUserExsist(user);
	}
	ofstream UsersFileWriter() {
		ofstream writer(usersFileName, ios::app);
		if (!writer.is_open()) {
			cout << "Can't Open Users file\n";
		}
		return writer;
	}

	void signUp() {
		User user;
		user.id = ++usersCount;
		cout << "Enter username. (No spaces): ";
		cin >> user.username;
		cout << "Enter password: ";
		cin >> user.password;
		cout << "Enter Name: ";
		cin >> user.name;
		cout << "Enter email: ";
		cin >> user.email;
		cout << "Allow Anonymous Questions? (y/n): ";
		char anonymous_question;
		cin >> anonymous_question;
		user.allow_anonymous_questions =
		    (anonymous_question == 'y') ? 1 : 0;

		ofstream writer = UsersFileWriter();
		writer << user.id << ";" << user.username << ";"
		       << user.password << ";" << user.name << ";" << user.email
		       << ";" << user.allow_anonymous_questions << '\n';
		writer.close();
		addNumberOfUsers();
		return;
	}

	void listAllUsers() {
		ifstream reader = UsersFileReader();
		string line;
		while (getline(reader, line)) {
			stringstream ss(line);
			vector<string> tokens = splitString(ss, ';');
			User user(tokens);
			cout << "ID: " << user.id << setw(7) << string(7, ' ')
			     << "Name: " << user.name << '\n';
		}
		reader.close();
	}
	map<int, vector<Question>> listOfQuestionToUser(User user) {
		vector<Question> ans;
		Question q;
		ifstream reader = q.openQuestionFileRead();
		string line;
		while (getline(reader, line)) {
			stringstream ss(line);
			vector<string> tokens = splitString(ss, ';');
			if (stoi(tokens[3]) != user.id) continue;
			Question q(tokens);
			ans.push_back(q);
		}
		reader.close();
		sort(ans.begin(), ans.end());
		map<int, vector<Question>> questions;
		for (auto question : ans) {
			if (question.parentId != -1)
				questions[question.parentId].push_back(
				    question);
			else
				questions[question.id].push_back(question);
		}
		return questions;
	}

	map<int, vector<Question>> listOfQuestionFromUser(User user) {
		vector<Question> ans;
		Question q;
		ifstream reader = q.openQuestionFileRead();
		string line;
		while (getline(reader, line)) {
			stringstream ss(line);
			vector<string> tokens = splitString(ss, ';');
			if (stoi(tokens[2]) != user.id) continue;
			Question q(tokens);
			ans.push_back(q);
		}
		reader.close();
		sort(ans.begin(), ans.end());
		map<int, vector<Question>> questions;
		for (auto question : ans) {
			if (question.parentId != -1)
				questions[question.parentId].push_back(
				    question);
			else
				questions[question.id].push_back(question);
		}
		return questions;
	}

	map<int, vector<Question>> listOfAllQuestion() {
		vector<Question> ans;
		Question q;
		ifstream reader = q.openQuestionFileRead();
		string line;
		while (getline(reader, line)) {
			stringstream ss(line);
			vector<string> tokens = splitString(ss, ';');
			Question q(tokens);
			ans.push_back(q);
		}
		reader.close();
		sort(ans.begin(), ans.end());
		map<int, vector<Question>> questions;
		for (auto question : ans) {
			if (question.parentId != -1)
				questions[question.parentId].push_back(
				    question);
			else
				questions[question.id].push_back(question);
		}
		return questions;
	}
	void printQuestionsFeed() {
		auto questions = listOfAllQuestion();
		for (auto [id, list] : questions) {
			for (int i = 0; i < list.size(); i++) {
				list[i].print(i > 0);
			}
			ln;
		}
	}

	void printQuestionsToUser(User user) {
		auto questions = listOfQuestionToUser(user);
		for (auto [id, list] : questions) {
			for (int i = 0; i < list.size(); i++) {
				list[i].print(i > 0);
			}
			ln;
		}
	}
	void printQuestionsFromUser(User user) {
		auto questions = listOfQuestionFromUser(user);
		for (auto [id, list] : questions) {
			for (int i = 0; i < list.size(); i++) {
				list[i].print(i > 0);
			}
			ln;
		}
	}
	vector<string> splitString(stringstream& ss, char delimiter) {
		string token;
		vector<string> tokens;
		while (getline(ss, token, delimiter)) {
			tokens.push_back(token);
		}
		return tokens;
	}
	void deleteQuestion(User user) {
		cout << "Enter Question ID or -1 to Cancel: ";
		Question question;
		cin >> question.id;
		if (question.id == -1) return;
		question.remove(question.id, user.id);
	}
	void answerQuestion() {
		Question q;
		cout << "Enter Question ID or -1 to cancel: ";
		int question_id;
		cin >> question_id;
		if (question_id == -1) return;
		ifstream reader = q.openQuestionFileRead();
		string line;
		while (getline(reader, line)) {
			stringstream ss(line);
			vector<string> tokens = splitString(ss, ';');
			Question question(tokens);
			if (question.id == question_id) {
				question.print();
				q = question;
				break;
			}
		}
		if (q.ans != " ") {
			cout << "Already answered. Answer will be updated\n";
		}
		cout << "Enter Answer: ";
		getline(cin >> ws, q.ans);
		q.remove(q.id, q.from);
		q.add();
	}
	void askQuestion(User user) {
		cout << "Enter User ID or -1 to cancel: ";
		Question q;
		cin >> q.to;
		q.from = user.id;
		if (!user.allow_anonymous_questions) {
			cout << "Note anonymous questions are not allowed for "
				"this user\n";
		} else {
			cout << "would you like to ask your question "
				"anonymously: (y/n): ";
			char choice;
			cin >> choice;
			q.anonymous_question = (choice == 'y') ? 1 : 0;
		}
		cout
		    << "For thread Question: Enter Question ID or -1 for a New "
		       "Question: ";
		cin >> q.parentId;
		q.id = ++questionCount;
		cout << "Enter Question text: ";
		getline(cin >> ws, q.body);
		q.add();
		addNumberOfQuestions();
	}
};

void solve() {
	System s;
	bool end = true;
	while (end) {
		s.start(end);
	}
}

int main() { solve(); }
