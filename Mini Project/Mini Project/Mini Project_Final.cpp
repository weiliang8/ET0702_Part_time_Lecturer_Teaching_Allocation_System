#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

bool check_number(string str) {
	bool num = false;
	int count = 0;
	for (int i = 0; i < str.length(); i++) {
		if (isdigit(int(str[i])))
			num = true;
		else if ((char(str[i]) == 46)&&(count==0)) {
			num = true;
			count++;
		}
		else {
			num = false;
			break;
		}
	}
	if (num) return true; //if is a number return true
	return false; //else return false
}

bool check_character(string str) {
	for (int i = 0; i < str.length(); i++)
		if (isalpha(str[i]) == true) //if is a letter return true
			return true;
	return false; //else return false
}
class ListLecturer {
public:
	string name;
	double rating;
	vector<char>choices;
	void insertchoices(char);
	vector<char> getchoices_vec();
	int getChoiceRanking(char modulecode);
	int quota;
	ListLecturer* next = NULL;
};

class ListModule {
public:
	string name;
	char code;
	int availiability;
	ListModule* next = NULL;
};

class ListAllocated {
public:
	char modulecode;
	vector<string>lecturernames;
	ListAllocated* next = NULL;
	int num_Allocated(string name);
	void allocated_newlect(vector<string> names);
};

int ListLecturer::getChoiceRanking(char modulecode) {
	vector<char>::iterator pos;
	int index;
	pos = find(choices.begin(), choices.end(), modulecode);//return iterator of the element
	index = distance(choices.begin(), pos);//distance between iterator element and begin
	return(index + 1);
}

void ListLecturer::insertchoices(char modulecode) {
	choices.push_back(modulecode);
}

vector<char> ListLecturer::getchoices_vec() {
	return choices;
}

int ListAllocated::num_Allocated(string name) {
	return(count(lecturernames.begin(), lecturernames.end(), name));
}

void ListAllocated::allocated_newlect(vector<string> names) {
	vector<string>::iterator pos;
	vector<string>::iterator it;
	for (it = names.begin(); it != names.end(); it++) {
		if (*it == "")return;
		pos = find(lecturernames.begin(), lecturernames.end(), *it);
		lecturernames.insert(pos, *it);
	}
	return;
}

int ExtractData_Lecturer(ListLecturer*&, string);
int ExtractData_Module(ListModule*&, string);
bool compare_modcode(ListLecturer*, ListModule*, vector<char>, string);
template <typename T>
void GetVector_Module(string, vector<T>&, ListModule*);
template <typename T>
void GetVector_Lecturer(string, vector<T>&, ListLecturer*);
template <typename T>
void SortLecturername_ranked(vector<T>, vector<string>&, ListLecturer*);

void SortLecturername_choicesranked(vector<string>, vector<string>&);
int GetAvailiability_Module(char, ListModule*);
string GetName_Module(char, ListModule*);
void StoreAllocated(vector<string>, char, ListAllocated*&, ListAllocated*&);
vector<int>GetLecturers_quota(vector<string>, ListLecturer*);
int GetLect_TotalAllocated(ListAllocated*&, string);
int GetLect_quota(string, ListLecturer*);
void output(int, ListAllocated*, ListModule*, ListLecturer*);


int main()
{
	ListLecturer* lecturerHead = NULL;
	ListLecturer* lecturer = NULL;
	ListModule* moduleHead = NULL;
	ListModule* module = NULL;
	ListAllocated* allocatedHead = NULL;
	ListAllocated* allocated = NULL;
	ListAllocated* allocatedPreitr = NULL;
	ListAllocated* allocated2 = NULL;
	ListAllocated* allocatedPreitr2 = NULL;

	vector<char> modulecode;
	vector<char>choices;
	vector<double> lecturerRating_ranked;
	vector<string> lecturerName_ranked;
	vector<string> lecturerName_temp;
	vector<string> lecturerName_temp2;
	vector<string> lecturerName_choices;

	vector<int> lecturer_quota;
	vector<int> retrievequota;

	vector<char>::iterator vect_ModCodeIt;
	vector<char>::iterator vect_ModCodeIt2;

	vector<char>::iterator vect_choiceIt;
	vector<int>::iterator vect_intIt;
	vector<string>::iterator vect_strIt;
	vector<string>::iterator vect_lecturernamesIt;
	vector<string>::iterator iter;

	int choice = 0;// choice1=0,choice2=1,choice3=2
	int availiability = 0;
	int allocate, itcount;
	string modulename = "";
	string modFilename = "", lectFilename = "";

	cout << "Enter Module File name with .txt extension: ";//Module File.txt
	getline(cin, modFilename);

	cout << "Enter Lecturer Info File name with .txt extension: ";//Lecturer Info File.txt
	getline(cin, lectFilename);
	cout << endl;
	
	if (!ExtractData_Module(moduleHead, modFilename))
		return 0;
	if (!ExtractData_Lecturer(lecturerHead, lectFilename))
		return 0;
	GetVector_Module("code", modulecode, moduleHead);//retrieve vect of module code from ListAllocated and store in modulecode
	if (!compare_modcode(lecturerHead, moduleHead, modulecode, lectFilename))
		return 0;
	GetVector_Lecturer("rating", lecturerRating_ranked, lecturerHead); //retrieve vect of rating from ListLecturer and store in lecturerRating_ranked
	sort(lecturerRating_ranked.begin(), lecturerRating_ranked.end(), greater<>());//sort lecturer rating in descending order
	SortLecturername_ranked(lecturerRating_ranked, lecturerName_ranked, lecturerHead);//Retrieve vect of lecturer name based on lecturerRating_ranked
	for (vect_ModCodeIt = modulecode.begin(); vect_ModCodeIt != modulecode.end(); vect_ModCodeIt++) {//Check 1 module at a time
		while (choice >= 0) { // choice1=0,choice2=1,choice3=2.....
			lecturer = lecturerHead;
			while (lecturer != NULL)//loop through all the lecturers
			{
				choices = lecturer->getchoices_vec();//retrieve and check vect of choices of 1 lecturer at a time 
				vect_choiceIt = choices.begin() + choice;//check 1 choice at a time in order
				if (*vect_choiceIt == *vect_ModCodeIt)
					lecturerName_temp.push_back(lecturer->name);//if mod appear in choice, insert lecturer name into lecturerName_temp
				lecturer = lecturer->next;
			}
			SortLecturername_choicesranked(lecturerName_ranked, lecturerName_temp);//sort lecturerName_temp based on lecturerRating_ranked
			availiability = GetAvailiability_Module(*vect_ModCodeIt, moduleHead);//retrieve avaliability of the current module that are checking
			modulename = GetName_Module(*vect_ModCodeIt, moduleHead);//retrieve current module name that are checking
			//checking against quota below to remove lecturer name that are over quota from lecturerName_temp
			lecturer_quota = GetLecturers_quota(lecturerName_temp, lecturerHead);//retrieve vect of quota of lecturers based on lecturerName_temp
			allocate = 0, itcount = 0;

			vect_intIt = lecturer_quota.begin();
			lecturerName_temp2 = lecturerName_temp;
			for (vect_strIt = lecturerName_temp.begin(); vect_strIt != lecturerName_temp.end(); vect_strIt++) {//loop through lecturer name in lecturerName_temp
				allocated = allocatedHead;
				allocate = count(lecturerName_choices.begin(), lecturerName_choices.end(), *vect_strIt);//count num of lecturer name appear in lecturerName_choices that already confirmed in previous choice
				while (allocated != NULL)
				{
					allocate += (allocated->num_Allocated(*vect_strIt));//count the num of lecturer name already assigned to all mod in ListAllocated
					allocated = allocated->next;
				}
				if (allocate >= *(vect_intIt + itcount)) {//if num of times going to be allocate is more than quota
					iter = find(lecturerName_temp2.begin(), lecturerName_temp2.end(), *vect_strIt);//find position of the lecturer name
					if (iter != lecturerName_temp2.end())//if == mean element not found
						lecturerName_temp2.erase(iter);//remove lecturer name if over quota
				};
				itcount++;//used to loop through quota
			}
			lecturerName_temp = lecturerName_temp2;
			if ((lecturerName_temp.size() + lecturerName_choices.size()) >= availiability) {//if current choice of lecturers + previous choice of lecturer>=availiability
				lecturerName_temp.resize(availiability - lecturerName_choices.size());//resize the lecturername_temp to remaining num of avaliability
				lecturerName_choices.insert(lecturerName_choices.end(), lecturerName_temp.begin(), lecturerName_temp.end());//add lecturername to lecturername_choices
				choice = -1;//-1 to break the loop
			}
			else {//if not over availiability, module still got spaces
				choice++;//go to next choice
				lecturerName_choices.insert(lecturerName_choices.end(), lecturerName_temp.begin(), lecturerName_temp.end());// add lecturerName_temp to lecturerName_choices
				lecturerName_temp.clear();
				if (choice >= choices.size())choice = -1;//-1 to break the loop; check if max num of choices reached, if yes break;
			}
		}
		SortLecturername_choicesranked(lecturerName_ranked, lecturerName_choices);//sort the lecturerName_choices based on ranked, in descending order
		StoreAllocated(lecturerName_choices, *vect_ModCodeIt, allocatedHead, allocatedPreitr);//store their lecturer name in ListAllocated
		lecturerName_temp.clear();
		lecturerName_choices.clear();
		choice = 0;
	}
	output(1, allocatedHead, moduleHead, lecturerHead);//cout Round1
	//Round2
	lecturerName_temp.clear();
	allocated = allocatedHead;
	while (allocated != NULL)//loop through all the module in ListAllocated
	{
		availiability = GetAvailiability_Module((allocated->modulecode), moduleHead);//get the avaliability of the module
		if ((allocated->lecturernames).size() - availiability != 0) { //check module with extra slots
			lecturerName_temp = (allocated->lecturernames);//retrieve all the lecturer names already allocated
			lecturerName_temp2 = lecturerName_temp;
			for (vect_strIt = lecturerName_temp.begin(); vect_strIt != lecturerName_temp.end(); vect_strIt++) {//loop through the lecturer name
				if (!(GetLect_TotalAllocated(allocatedHead, *vect_strIt) < GetLect_quota(*vect_strIt, lecturerHead))) {//check if over quota
					iter = find(lecturerName_temp2.begin(), lecturerName_temp2.end(), *vect_strIt);//if over quota remove
					lecturerName_temp2.erase(iter);
				}
			}
			lecturerName_temp = lecturerName_temp2;
			SortLecturername_choicesranked(lecturerName_ranked, lecturerName_temp);//sort lecturername according to rating
			lecturerName_temp.resize(availiability - (allocated->lecturernames).size());//resize lecturername_temp based of remaining avaliability
			allocated->allocated_newlect(lecturerName_temp);//store new lecturers for Round2
		}
		allocated = allocated->next;
		lecturerName_temp.clear();
	}
	output(2, allocatedHead, moduleHead, lecturerHead);//cout round 2
	output(0, allocatedHead, moduleHead, lecturerHead);//cout additional info

	return 0;
}
int ExtractData_Lecturer(ListLecturer*& head, string lectfile) {
	ListLecturer* preitr = NULL;
	ListLecturer* lecturer = NULL;
	string fname, lname, choice1, choice2, choice3, errormsg;
	string rating;
	string quota;

	ifstream infile;
	infile.open(lectfile);

	if (infile.is_open())
	{
		while (!infile.eof()) {

			infile >> lname;
			getline(infile, fname);          //Lecturer name
			fname = lname + fname;
			if (!check_character(fname)) //check if lecturer name is alphabetic
				errormsg += "INVALID LECTURER NAME\n";

			infile >> rating;               //Feedback rating
			if (!check_number(rating)) //check if lecturer rating is digit
				errormsg += "INVALID LECTURER RATING\n";

			infile >> choice1;              //First module choice
			if (!check_character(choice1)) //check if first module choice is alphabetic
				errormsg += "INVALID FIRST MODULE CHOICE\n";

			infile >> choice2;               //Second module choice
			if (!check_character(choice2)) //check if second module choice is alphabetic
				errormsg += "INVALID SECOND MODULE CHOICE\n";

			infile >> choice3;              //Third module choice
			if (!check_character(choice3)) //check if third module choice is alphabetic
				errormsg += "INVALID THIRD MODULE CHOICE\n";

			infile >> quota;
			if (!check_number(quota)) //check if lecturer quota is digit
				errormsg += "INVALID LECTURER QUOTA\n";

			if (errormsg != "") {
				cout << "Error(s) found in \"" << lectfile << "\" :\n" << errormsg;
				return 0;
			}
			lecturer = new ListLecturer;
			if (head == NULL)
				head = lecturer;
			else
				preitr->next = lecturer;
			lecturer->name = fname;
			lecturer->rating = stod(rating);
			lecturer->insertchoices(choice1[0]);
			lecturer->insertchoices(choice2[0]);
			lecturer->insertchoices(choice3[0]);
			lecturer->quota = stoi(quota);
			preitr = lecturer;
		}
		return 1;
	}
	else
	{
		cout << "ERROR! Lecturer Info File \"" << lectfile << "\" NOT FOUND!" << endl;
		return 0;
	}
}
int ExtractData_Module(ListModule*& head, string modFile) {
	ifstream infile;
	infile.open(modFile);
	string errormsg = "";

	ListModule* preitr = NULL;
	ListModule* module = NULL;

	if (infile.is_open())
	{
		string content, mod, code, quotastr;

		while (!infile.eof()) {


			getline(infile, content);

			mod = content.substr(0, content.find('(') - 1); //get module name from "Module File.txt"
			if (!(check_character(mod)) || (mod == "") || mod[0] == '(') //check if module name is alphabetic
				errormsg += "INVALID MODULE NAME\n";

			code = content.substr(content.find('(') + 1, (content.find(')') - content.find('(') - 1)); //get module code from "Module File.txt"
			if (check_number(code) || !check_character(code) || (code == "")) //check if module code is alphabetic and non digit and empty
				errormsg += "INVALID MODULE CODE\n";

			quotastr = content.substr(content.find(':') + 2); //get module quota from "Module File.txt"
			if (!(check_number(quotastr) && !check_character(quotastr))) //check if module quota is digit and non alphabetic
				errormsg += "INVALID MODULE QUOTA\n";

			if (errormsg != "") {
				cout << "Error(s) found in \"" << modFile << "\" :\n" << errormsg;
				return 0;
			}

			module = new ListModule;
			if (head == NULL)
				head = module;
			else
				preitr->next = module;
			module->name = mod;
			module->code = code[0];
			module->availiability = stoi(quotastr);
			preitr = module;
		}

		infile.close();
		return 1;
	}
	else
	{
		cout << "ERROR! Module File \"" <<modFile<< "\" NOT FOUND!" << endl;
		return 0;
	}
}


template <typename T>
void GetVector_Module(string info, vector<T>& vec, ListModule* head) {
	ListModule* module = head;
	if (info == "code") {
		while (module != NULL)
		{
			vec.push_back(module->code);
			module = module->next;
		}
	}
}

template <typename T>
void GetVector_Lecturer(string info, vector<T>& vec, ListLecturer* head) {
	ListLecturer* lecturer = head;
	if (info == "rating") {
		while (lecturer != NULL)
		{
			vec.push_back(lecturer->rating);
			lecturer = lecturer->next;
		}
	}
}

vector<int>GetLecturers_quota(vector<string> vec, ListLecturer* head) {
	vector<int>vec_quota;
	vector<string>::iterator it;

	for (it = vec.begin(); it != vec.end(); it++) {
		ListLecturer* lecturer = head;
		while (lecturer != NULL)
		{
			if (*it == lecturer->name)
				vec_quota.push_back(lecturer->quota);
			lecturer = lecturer->next;
		}
	}
	return (vec_quota);
}

template <typename T>
void SortLecturername_ranked(vector<T>rating_ranked, vector<string>& name_ranked, ListLecturer* head) {
	ListLecturer* lecturer = head;
	typename vector<T>::iterator vect_It = rating_ranked.begin();
	string previous_name = "";
	for (vect_It; vect_It != rating_ranked.end(); vect_It++) {
		lecturer = head;
		while (lecturer != NULL)
		{
			if (*vect_It == (lecturer->rating)) {
				if (find(name_ranked.begin(),name_ranked.end(), lecturer->name) != name_ranked.end())break;
				name_ranked.push_back(lecturer->name);
				previous_name = lecturer->name;
			};
			lecturer = lecturer->next;
		}
	}
}

void SortLecturername_choicesranked(vector<string>lecturername_ranked, vector<string>& lecturername_choice_ranked) {
	vector<string>::iterator vect_It1;
	vector<string>::iterator vect_It2;
	vector<string>ranked_lectname;

	for (vect_It1 = lecturername_ranked.begin(); vect_It1 != lecturername_ranked.end(); vect_It1++) {
		for (vect_It2 = lecturername_choice_ranked.begin(); vect_It2 != lecturername_choice_ranked.end(); vect_It2++) {
			if (*vect_It1 == *vect_It2) {
				ranked_lectname.push_back(*vect_It2);
				break;
			}
		}
	}
	lecturername_choice_ranked = ranked_lectname;
}

int GetAvailiability_Module(char modulecode, ListModule* head) {
	ListModule* module = head;
	while (module != NULL)
	{
		if (modulecode == module->code)
			return(module->availiability);
		module = module->next;
	}
	return(0);
}

int Getquota_lecturer(string name, ListLecturer* head) {
	ListLecturer* lecturer = head;
	while (lecturer != NULL)
	{
		if (name == lecturer->name)
			return(lecturer->quota);
		lecturer = lecturer->next;
	}
	return(0);
}

string GetName_Module(char modulecode, ListModule* head) {
	ListModule* module = head;
	while (module != NULL)
	{
		if (modulecode == module->code)
			return(module->name);
		module = module->next;
	}
	return("0");
}

void StoreAllocated(vector<string>LecturerNames, char modulecode, ListAllocated*& head, ListAllocated*& preitr) {
	ListAllocated* allocated = new ListAllocated;
	if (head == NULL)
		head = allocated;
	else
		preitr->next = allocated;
	allocated->lecturernames = LecturerNames;
	allocated->modulecode = modulecode;
	preitr = allocated;
}

void output(int round, ListAllocated* allocatedhead, ListModule* modhead, ListLecturer* lecthead) {
	ListAllocated* allocated = allocatedhead;
	vector<string>lectnames;
	vector<string>::iterator it;
	if (round > 0) {


		cout << "===================================================" << endl << "Round " << round << endl << "===================================================" << endl;
		while (allocated != NULL)
		{
			cout << GetName_Module(allocated->modulecode, modhead) << endl;
			lectnames = allocated->lecturernames;
			for (it = lectnames.end() - 1; it != lectnames.begin(); it--) {
				ListLecturer* lecturer = lecthead;
				while (lecturer != NULL)
				{
					if (*it == lecturer->name) {
						cout << (lecturer->name) << " " << (lecturer->rating) << " Choice " << (lecturer->getChoiceRanking(allocated->modulecode)) << endl;
					}
					lecturer = lecturer->next;
				}
			}
			ListLecturer* lecturer = lecthead;
			while (lecturer != NULL)
			{
				if (*it == lecturer->name) {
					cout << (lecturer->name) << " " << (lecturer->rating) << " Choice " << (lecturer->getChoiceRanking(allocated->modulecode)) << endl;
				}
				lecturer = lecturer->next;
			}
			cout << "Balance: " << (GetAvailiability_Module(allocated->modulecode, modhead) - (allocated->lecturernames).size()) << "\n" << endl;
			allocated = allocated->next;
		}

	}
	else if (round == 0) {
		ListLecturer* lecturer = lecthead;
		cout << "===================================================" << endl << "More Information" << endl << "===================================================" << endl;

		while (lecturer != NULL)
		{
			cout << (lecturer->name) << " remaining quota: " << ((lecturer->quota) - GetLect_TotalAllocated(allocatedhead, (lecturer->name))) << endl;

			//	(availiability - lecturerName_choices.size());
			lecturer = lecturer->next;

		}
	}
}

int GetLect_TotalAllocated(ListAllocated*& head, string lectname) {
	ListAllocated* allocated = head;
	int allocated_times = 0;
	while (allocated != NULL)
	{
		allocated_times += (allocated->num_Allocated(lectname));
		allocated = allocated->next;
	}
	return allocated_times;
}

int GetLect_quota(string name, ListLecturer* head) {
	ListLecturer* lecturer = head;
	while (lecturer != NULL)
	{
		if (name == lecturer->name)
			return lecturer->quota;
		lecturer = lecturer->next;
	}
	return (0);
}

bool compare_modcode(ListLecturer* lecthead, ListModule* modhead, vector<char>modcode, string lectfile) {
	ListModule* module = modhead;
	ListLecturer* lecturer = lecthead;
	vector<char>::iterator it;
	vector<char> vec;
	while (lecturer != NULL)
	{
		vec = lecturer->choices;
		for (it = vec.begin(); it != vec.end(); it++) {
			if (find(modcode.begin(), modcode.end(), *it) == modcode.end()) {
				cout << "Error(s) found in \"" << lectfile << "\" :\n" << "MISMATCH MODULE CODE";
				return false;
			}
		}

		lecturer = lecturer->next;
	}

	return true;
}

