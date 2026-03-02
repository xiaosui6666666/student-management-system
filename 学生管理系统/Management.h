#pragma once

int teacherMenu();

int studentMenu();

typedef struct Password {
	char id[20];
	char key[20];
}Password;

typedef struct Node_key {
	Password pas;
	struct Node_key* next;
}Node_key;

typedef struct List_key {
	Node_key* head_key;
}List_key;

typedef struct Student {
	unsigned long long number;
	char name[32];
	float chinese;
	float english;
	float math;
}Student;

typedef struct Node {
	Student stu;
	struct Node* next;
}Node;

typedef struct List {
	Node* head;
	int size;
}List;

void entryStudent(List* list);

void printStudent(List* list);

void saveStudent(List* list);

void readStudent(List* list);

void studentNumber(List* list);

Node* findStudent(List* list);

void alterStudent(List* list);

void deleteStudent(List* list);

void swapNode(List* list);

void sort(List* list);

int scoreRank(List* list);

int loginUser(char* id);

int isUserExist(const char* username);

void printFirstmenu();

Node* findStudent1(List* list, char* id);

int login_teacher();

void registerteacher();

void registerManager();

int login_manager();

void readKey(List* list);

void printKey(List_key* list_key);

int manageMenu();

int managerselectId();

void fixteacher(List_key* list_key);

void fixuser(List_key* list_key);

void deleteuser(List_key* list_key);

void deleteteacher(List_key* list_key);

void fixmanager(List_key* list_key);

// 分页打印学生信息（新增）
void printStudentByPage(List* list, int pageNum, int pageSize);
// 计算总页数（新增）
int getTotalPages(List* list, int pageSize);
// 分页交互菜单（新增）
void studentPageMenu(List* list);