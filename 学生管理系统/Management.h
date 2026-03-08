#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 密码结构体（用户/教师/管理员）
typedef struct Password {
    char id[20];
    char key[20];
} Password;

// 密码链表节点
typedef struct Node_key {
    Password pas;
    struct Node_key* next;
} Node_key;

// 密码链表
typedef struct List_key {
    Node_key* head_key;
} List_key;

// 学生信息结构体
typedef struct Student {
    unsigned long long number;  // 学号
    char name[32];              // 姓名
    float chinese;              // 语文
    float english;              // 英语
    float math;                 // 数学
} Student;

// 学生链表节点
typedef struct Node {
    Student stu;
    struct Node* next;
} Node;

// 学生链表
typedef struct List {
    Node* head;
    int size;
} List;

// 菜单相关
int teacherMenu();
int studentMenu();
void printFirstmenu();
int manageMenu();
int managerselectId();

// 学生信息操作
void entryStudent(List* list);
void printStudent(List* list);
void saveStudent(List* list);
void readStudent(List* list);
void studentNumber(List* list);
Node* findStudent(List* list);
Node* findStudent1(List* list, char* id);
void alterStudent(List* list);
void deleteStudent(List* list);
void swapNode(Node* a, Node* b);
void sort(List* list);
int scoreRank(List* list);
int scoreRank1(List* list, char* id);

// 分页相关
void printStudentByPage(List* list, int pageNum, int pageSize);
int getTotalPages(List* list, int pageSize);
void studentPageMenu(List* list);

// 用户（学生/教师/管理员）登录/注册
int isUserExist(const char* username);
void registerUser();
int loginUser(char** id);

int is_teacherExist(const char* username);
void registerteacher();
int login_teacher();

int isManagerExist(const char* username);
void registerManager();
int login_manager();

// 密码管理（管理员）
Node_key* createNode_key();
void readKey(List_key* list_key);
void printKey(List_key* list_key);
void fixteacher(List_key* list_key);
void fixuser(List_key* list_key);
void deleteuser(List_key* list_key);
void deleteteacher(List_key* list_key);
void fixmanager(List_key* list_key);

// 操作记录相关函数
void writeAccountLog(const char* op_type, const char* account, const char* operator_id); // 写入账号操作日志
void writeScoreLog(const char* op_type, const char* student_id, const char* operator_id);  // 写入成绩操作日志
void printAllLogs(); // 打印所有操作记录