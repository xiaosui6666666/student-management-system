#include <stdio.h>
#include <stdlib.h>
#include "Management.h"
#include <string.h>

Node* createNode() {
	Node* node = (Node*)malloc(sizeof(Node));
	if (!node) {
		perror("创建失败");
		return NULL;
	}
	node->next = NULL;
	return node;
}

int teacherMenu() {
	printf("************************************\n");
	printf("*     学生信息管理系统（教师版）   *\n");
	printf("************************************\n");
	printf("*          请选择功能              *\n");
	printf("*        1. 录入学生信息           *\n");
	printf("*        2. 打印学生信息           *\n");
	/*printf("*        3. 保存学生信息           *\n");*/
	printf("*        3. 统计学生人数           *\n");
	printf("*        4. 查找学生信息           *\n");
	printf("*        5. 修改学生信息           *\n");
	printf("*        6. 删除学生信息           *\n");
	printf("*        0. 返回主页面             *\n");
	printf("************************************\n");
	int select = -1;
	scanf("%d", &select);
	return select;
}

int studentMenu()
{
	printf("************************************\n");
	printf("*     学生信息管理系统（学生版）   *\n");
	printf("************************************\n");
	printf("*          请选择功能              *\n");
	printf("*        1. 查询成绩信息           *\n");
	printf("*        2. 查询成绩排名           *\n");
	printf("*        3. 查询班级成绩           *\n");
	printf("*        0. 返回主菜单             *\n");
	printf("************************************\n");
	int select = -1;
	scanf("%d", &select);
	return select;
}

void entryStudent(List* list)
{
	//初始化
	Node* node = createNode();

	//输入值
	printf("请输入学生学号>");
	scanf("%llu", &(node->stu.number));
	printf("请输入学生姓名>");
	scanf("%s", node->stu.name);
	printf("请输入学生语文成绩>");
	scanf("%f", &(node->stu.chinese));
	printf("请输入学生数学成绩>");
	scanf("%f", &(node->stu.math));
	printf("请输入学生英语成绩>");
	scanf("%f", &(node->stu.english));

	//添加进链表
	node->next = list->head;
	list->head = node;
	(list->size)++;
}

void printStudent(List* list)
{
	printf("* %-10s * %-10s * %-8s * %-8s * %-8s *\n", "学号", "姓名", "语文", "数学", "英语");
	Node* cur = list->head;
	while (cur != NULL) {
		printf("* %-10llu * %-10s * %-8.1f * %-8.1f * %-8.1f *\n", cur->stu.number, cur->stu.name, cur->stu.chinese, cur->stu.math, cur->stu.english);
		cur = cur->next;
	}
	return;
}

void saveStudent(List* list)
{
	//打开文件
	FILE* fp = fopen("学生数据", "w");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//录入数据
	Node* cur = list->head;
	while (cur != NULL) {
		fprintf(fp, "%llu\t%s\t%.1f\t%.1f\t%.1f\n", cur->stu.number, cur->stu.name, cur->stu.chinese, cur->stu.math, cur->stu.english);
		cur = cur->next;                     //读进文件和读取文件对应的格式要对应
	}

	//关闭文件
	fclose(fp);
	return;
}

void readStudent(List* list)
{

	//打开文件
	FILE* fp = fopen("学生数据", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node* node = createNode();
		if (!node) {
			break;
		}

		if (5 != fscanf(fp, "%llu\t%s\t%f\t%f\t%f\n", &node->stu.number, node->stu.name, &node->stu.chinese, &node->stu.math, &node->stu.english)) {
			free(node);
			break;
		}

		/*node->next = list->head;
		list->head = node;*/      //头插法读文件读的是反的
		if (!list->head) {
			list->head = node;
		}
		else {
			Node* cur = list->head;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node;
		}


		(list->size)++;

	}
	//关闭文件
	fclose(fp);
	return;
}

void studentNumber(List* list)
{
	printf("学生的总人数为: %d", list->size);
}

Node* findStudent(List* list)
{
	char buffer[32];
	printf("请输入学号或者姓名>");
	scanf("%s", buffer);

	unsigned long long temp = -1;
	sscanf(buffer, "%llu", &temp);

	Node* cur = list->head;
	while (cur != NULL) {
		if (cur->stu.number == temp || strcmp(cur->stu.name, buffer) == 0) {
			return cur;
		}
		cur = cur->next;
	}

	return NULL;
}

Node* findStudent1(List* list, char* id)
{
	unsigned long long temp = -1;
	sscanf(id, "%llu", &temp);

	Node* cur = list->head;
	while (cur != NULL) {
		if (cur->stu.number == temp) {
			return cur;
		}
		cur = cur->next;
	}

	return NULL;
}

int is_teacherExist(const char* username) {
	FILE* fp = fopen("teacher", "r");
	if (fp == NULL) {
		// 文件不存在（首次注册），直接返回不存在
		return 0;
	}
	// 定义临时变量，存储文件中读取的账号密码
	char id[20], key[20];
	// 逐行读取文件中的账号密码（格式：name pwd）
	while (fscanf(fp, "%s %s", id, key) != EOF) {
		if (strcmp(id, username) == 0) {
			fclose(fp);  // 找到账号，关闭文件，返回存在
			return 1;
		}
	}
	fclose(fp);  // 遍历完文件，未找到账号，返回不存在
	return 0;
}

void registerteacher()
{
	char id[20]; char key[20];
	printf("请输入要注册的教师编号：");
	scanf("%s", id);
	// 检查账号是否已存在
	if (is_teacherExist(id)) {
		printf("错误！该教师账号已存在，无需重复注册！\n");
		return;
	}
	// 输入密码
	printf("请输入要注册的密码：");
	scanf("%s", key);

	// 追加方式打开文件（a+：读+写，不存在则创建，存在则追加到末尾）
	FILE* fp = fopen("teacher", "a+");
	if (fp == NULL) {
		printf("注册失败！文件打开错误！\n");
		return;
	}
	// 将账号密码写入文件，格式：账号 密码（换行分隔）
	fprintf(fp, "%s %s\n", id, key);
	fclose(fp);  // 关闭文件，必须加！
	printf("注册成功！\n");
	return;
}

void alterStudent(List* list)
{
	char buffer[32];
	printf("请输入学号或者姓名>");
	scanf("%s", buffer);

	unsigned long long temp = -1;
	sscanf(buffer, "%llu", &temp);

	Node* cur = list->head;
	while (cur != NULL) {
		if (cur->stu.number == temp || strcmp(cur->stu.name, buffer) == 0) {
			printf("请输入要修改的 语文成绩 数学成绩 英语成绩>");
			scanf("%f %f %f", &cur->stu.chinese, &cur->stu.math, &cur->stu.english);
			printf("修改成功");
			break;
		}
		cur = cur->next;
	}

	if (!cur) {
		printf("没有找到该学生，无法修改，修改失败");
	}

	return;
}

void deleteStudent(List* list)
{
	if (list->size == 0) {
		printf("暂无学生");
		return;
	}

	char buffer[32];
	printf("请输入学号或者姓名>");
	scanf("%s", buffer);

	//寻找
	unsigned long long temp = -1;
	sscanf(buffer, "%llu", &temp);

	Node* cur = list->head;
	Node* prev = NULL;
	while (cur != NULL) {
		if (cur->stu.number == temp || strcmp(cur->stu.name, buffer) == 0) {
			break;
		}
		prev = cur;
		cur = cur->next;
	}

	//删除
	if (cur) {
		if (!prev) {
			list->head = cur->next;//头节点
		}
		else {
			prev->next = cur->next;//后序节点
		}
		free(cur);
		printf("删除成功\n");
		(list->size)--;
	}
	else {
		printf("删除失败\n");
	}

	return;
}

void swapNode(Node* a, Node* b)
{
	unsigned long long number_temp;
	char name_temp[32];
	float chinese_temp;
	float english_temp;
	float math_temp;
	// 交换学号
	number_temp = a->stu.number;
	a->stu.number = b->stu.number;
	b->stu.number = number_temp;
	// 交换姓名*
	strcpy(name_temp, a->stu.name);
	strcpy(a->stu.name, b->stu.name);
	strcpy(b->stu.name, name_temp);
	// 交换语文
	chinese_temp = a->stu.chinese;
	a->stu.chinese = b->stu.chinese;
	b->stu.chinese = chinese_temp;
	//交换数学
	math_temp = a->stu.math;
	a->stu.math = b->stu.math;
	b->stu.math = math_temp;
	//交换英语
	english_temp = a->stu.english;
	a->stu.english = b->stu.english;
	b->stu.english = english_temp;
}

void sort(List* list)
{
	if (list->head == NULL || list->head->next == NULL) {
		return;
	}

	Node* p, * q;// p：外层遍历，q：内层遍历（比较相邻节点）
	int flag;             // 标记：是否发生交换，优化冒泡排序（无交换则提前结束）
	p = list->head;       // p从第一个有效节点开始
	while (p != NULL) {   // 外层：控制排序轮数（类似数组冒泡的n-1轮）
		flag = 0;         // 初始化为无交换
		q = list->head;   // 内层：每次从第一个节点开始比较
		while (q->next != NULL) { // 内层：比较q和q->next的总分
			// 降序：如果前一个总分 < 后一个，交换两者（升序则改>即可）
			float totalQ = q->stu.chinese + q->stu.math + q->stu.english;
			float totalQNext = q->next->stu.chinese + q->next->stu.math + q->next->stu.english;//

			if (totalQ < totalQNext) {
				swapNode(q, q->next); // 交换两个节点的数据
				flag = 1;             // 标记发生了交换
			}
			q = q->next; // 内层指针后移
		}
		if (flag == 0) { // 本轮无交换，说明已有序，直接退出
			break;
		}
		p = p->next;     // 外层指针后移
	}
}

int scoreRank(List* list)
{
	int rank = 1;
	int sign = 0;
	char buffer[32];
	printf("请输入学号或者姓名>");
	scanf("%s", buffer);

	unsigned long long temp = -1;
	sscanf(buffer, "%llu", &temp);

	Node* cur = list->head;
	while (cur != NULL) {
		if (cur->stu.number == temp || strcmp(cur->stu.name, buffer) == 0) {
			sign = 1;
			break;
		}
		cur = cur->next;
		rank++;
	}
	if (!sign) {
		return 0;
	}
	return rank;
}

int scoreRank1(List* list, char* id)
{
	int rank = 1;
	int sign = 0;

	unsigned long long temp = -1;
	sscanf(id, "%llu", &temp);

	Node* cur = list->head;
	while (cur != NULL) {
		if (cur->stu.number == temp) {
			sign = 1;
			break;
		}
		cur = cur->next;
		rank++;
	}
	if (!sign) {
		return 0;
	}
	return rank;
}

int isUserExist(const char* username) {
	FILE* fp = fopen("user", "r");
	if (fp == NULL) {
		// 文件不存在（首次注册），直接返回不存在
		return 0;
	}
	// 定义临时变量，存储文件中读取的账号密码
	char id[20], key[20];
	// 逐行读取文件中的账号密码（格式：name pwd）
	while (fscanf(fp, "%s %s", id, key) != EOF) {
		if (strcmp(id, username) == 0) {
			fclose(fp);  // 找到账号，关闭文件，返回存在
			return 1;
		}
	}
	fclose(fp);  // 遍历完文件，未找到账号，返回不存在
	return 0;
}

void printFirstmenu()
{
	printf("************************************\n");
	printf("*        学生信息管理系统          *\n");
	printf("************请选择身份**************\n");
	printf("************1.学生******************\n");
	printf("************2.老师******************\n");
	printf("************3.管理员****************\n");
}

void registerUser() {
	char id[20]; char key[20];
	printf("请输入要注册的学号：");
	scanf("%s", id);
	// 检查账号是否已存在
	if (isUserExist(id)) {
		printf("错误！该学号账号已存在，无需重复注册！\n");
		return;
	}
	// 输入密码
	printf("请输入要注册的密码：");
	scanf("%s", key);

	// 追加方式打开文件（a+：读+写，不存在则创建，存在则追加到末尾）
	FILE* fp = fopen("user", "a+");
	if (fp == NULL) {
		printf("注册失败！文件打开错误！\n");
		return;
	}
	// 将账号密码写入文件，格式：账号 密码（换行分隔）
	fprintf(fp, "%s %s\n", id, key);
	fclose(fp);  // 关闭文件，必须加！
	printf("注册成功！\n");
	return;
}

int loginUser(char** id) {
	*id = (char*)malloc(sizeof(char) * 20);
	char key[20];
	char file_id[20], file_key[20];
	int isLogin = 0;  // 登录标记：0失败，1成功

	// 输入登录账号和密码
	printf("请输入登录账号：");
	scanf("%s", *id);
	printf("请输入登录密码：");
	scanf("%s", key);

	// 只读方式打开文件
	FILE* fp = fopen("user", "r");
	if (fp == NULL) {
		printf("登录失败！暂无任何注册账号！\n");
		return;
	}
	// 逐行读取文件，匹配账号和密码
	while (fscanf(fp, "%s %s", file_id, file_key) != EOF) {
		// 账号和密码都一致，才登录成功
		if (strcmp(file_id, *id) == 0 && strcmp(file_key, key) == 0) {
			isLogin = 1;
			break;
		}
	}
	fclose(fp);

	// 根据标记输出结果

	return isLogin;
}

int login_teacher() {
	char id[20];
	char key[20];
	char file_id[20], file_key[20];
	int isLogin = 0;  // 登录标记：0失败，1成功

	// 输入登录账号和密码
	printf("请输入登录账号：");
	scanf("%s", id);
	printf("请输入登录密码：");
	scanf("%s", key);

	// 只读方式打开文件
	FILE* fp = fopen("teacher", "r");
	if (fp == NULL) {
		printf("登录失败！暂无任何注册账号！\n");
		return;
	}

	while (fscanf(fp, "%s %s", file_id, file_key) != EOF) {
		if (strcmp(file_id, id) == 0 && strcmp(file_key, key) == 0) {
			isLogin = 1;
			break;
		}
	}
	fclose(fp);

	return isLogin;
}

int isManagerExist(const char* username) {
	FILE* fp = fopen("manager", "r");
	if (fp == NULL) {
		// 文件不存在（首次注册），直接返回不存在
		return 0;
	}
	// 定义临时变量，存储文件中读取的账号密码
	char id[20], key[20];
	// 逐行读取文件中的账号密码（格式：name pwd）
	while (fscanf(fp, "%s %s", id, key) != EOF) {
		if (strcmp(id, username) == 0) {
			fclose(fp);  // 找到账号，关闭文件，返回存在
			return 1;
		}
	}
	fclose(fp);  // 遍历完文件，未找到账号，返回不存在
	return 0;
}

void registerManager()
{
	char id[20]; char key[20];
	printf("请输入要注册的管理员编号：");
	scanf("%s", id);
	// 检查账号是否已存在
	if (isManagerExist(id)) {
		printf("错误！该管理员账号已存在，无需重复注册！\n");
		return;
	}
	// 输入密码
	printf("请输入要注册的密码：");
	scanf("%s", key);

	// 追加方式打开文件（a+：读+写，不存在则创建，存在则追加到末尾）
	FILE* fp = fopen("manager", "a+");
	if (fp == NULL) {
		printf("注册失败！文件打开错误！\n");
		return;
	}
	// 将账号密码写入文件，格式：账号 密码（换行分隔）
	fprintf(fp, "%s %s\n", id, key);
	fclose(fp);  // 关闭文件，必须加！
	printf("注册成功！\n");
	return;
}

int login_manager() {
	char id[20];
	char key[20];
	char file_id[20], file_key[20];
	int isLogin = 0;  // 登录标记：0失败，1成功

	// 输入登录账号和密码
	printf("请输入登录账号：");
	scanf("%s", id);
	printf("请输入登录密码：");
	scanf("%s", key);

	// 只读方式打开文件
	FILE* fp = fopen("manager", "r");
	if (fp == NULL) {
		printf("登录失败！暂无任何注册账号！\n");
		return;
	}
	// 逐行读取文件，匹配账号和密码
	while (fscanf(fp, "%s %s", file_id, file_key) != EOF) {
		// 账号和密码都一致，才登录成功
		if (strcmp(file_id, id) == 0 && strcmp(file_key, key) == 0) {
			isLogin = 1;
			break;
		}
	}
	fclose(fp);

	// 根据标记输出结果

	return isLogin;
}

Node_key* createNode_key() {
	Node_key* node_key = (Node_key*)malloc(sizeof(Node_key));
	if (!node_key) {
		perror("创建失败");
		return NULL;
	}
	node_key->next = NULL;
	return node_key;
}

void readKey(List_key* list_key)
{
	//学生
	FILE* fp = fopen("user", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	//关闭文件
	fclose(fp);

	//老师
	FILE* fp1 = fopen("teacher", "r");
	if (!fp1) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp1)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp1, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	//关闭文件
	fclose(fp1);
	return;
}

void printKey(List_key* list_key)
{
	printf("*********************************\n");
	printf("*      账号       *      密码       *\n");
	Node_key* cur = list_key->head_key;
	while (cur != NULL) {
		printf("*    %s      *    %s    *\n", cur->pas.id, cur->pas.key);
		cur = cur->next;
	}
	return;
}

int manageMenu() {
	printf("************************************\n");
	printf("*    学生信息管理系统（管理员版）  *\n");
	printf("************************************\n");
	printf("*          请选择功能              *\n");
	printf("*        1. 添加账号密码           *\n");
	printf("*        2. 修改账号密码           *\n");
	printf("*        3. 删除账号密码           *\n");
	printf("*        4. 查看账号密码           *\n");
	printf("*        5. 进入教师系统           *\n");
	printf("*        0. 返回主页面             *\n");
	printf("************************************\n");
	int select = -1;
	scanf("%d", &select);
	system("cls");
	return select;
}

int managerselectId() {
	printf("添加1. 学生账号   2. 老师账号\n");
	printf("请选择> ");
	int select = -1;
	scanf("%d", &select);
	system("cls");
	return select;
}

void fixteacher(List_key* list_key) {
	// 学生
	FILE* fp = fopen("teacher", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	//关闭文件
	fclose(fp);

	//修改
	char buffer[32];
	printf("请输入账号>");
	scanf("%s", buffer);

	unsigned long long temp = -1;
	sscanf(buffer, "%llu", &temp);

	Node_key* cur = list_key->head_key;
	while (cur != NULL) {
		if (strcmp(buffer, cur->pas.id) == 0) {
			printf("请输入新密码>");
			scanf("%s", cur->pas.key);
			printf("修改成功");
			break;
		}
		cur = cur->next;
	}

	if (!cur) {
		printf("没有找到该教师，无法修改，修改失败");
		return;
	}

	//保存进文件
	Node_key* cur1 = list_key->head_key;
	fp = fopen("teacher", "w");
	if (fp == NULL) {
		printf("文件打开错误！\n");
		return;
	}
	while (cur1 != NULL) {
		fprintf(fp, "%s %s\n", cur1->pas.id, cur1->pas.key);
		cur1 = cur1->next;
	}
	fclose(fp);  // 关闭文件，必须加！
}

void fixuser(List_key* list_key) {
	//学生
	FILE* fp = fopen("user", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	fclose(fp);

	//修改
	char buffer[32];
	printf("请输入账号>");
	scanf("%s", buffer);

	Node_key* cur = list_key->head_key;
	while (cur != NULL) {
		if (strcmp(buffer, cur->pas.id) == 0) {
			printf("请输入新密码>");
			scanf("%s", cur->pas.key);
			printf("修改成功");
			break;
		}
		cur = cur->next;
	}

	if (!cur) {
		printf("没有找到该学生，无法修改，修改失败");
		return;
	}

	//保存进文件
	Node_key* cur1 = list_key->head_key;
	FILE* fp1 = fopen("user", "w");
	if (fp1 == NULL) {
		printf("文件打开错误！\n");
		return;
	}
	while (cur1 != NULL) {
		fprintf(fp1, "%s %s\n", cur1->pas.id, cur1->pas.key);
		cur1 = cur1->next;
	}
	fclose(fp1);
}

void deleteuser(List_key* list_key) {
	//学生
	FILE* fp = fopen("user", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	fclose(fp);

	//删除
	char buffer[32];
	printf("请输入账号>");
	scanf("%s", buffer);


	Node_key* cur = list_key->head_key;
	Node_key* prev = NULL;
	while (cur != NULL) {
		if (strcmp(cur->pas.id, buffer) == 0) {
			break;
		}
		prev = cur;
		cur = cur->next;
	}

	if (cur) {
		if (!prev) {
			list_key->head_key = cur->next;//头节点
		}
		else {
			prev->next = cur->next;//后序节点
		}
		free(cur);
	}

	//保存
	Node_key* cur1 = list_key->head_key;
	FILE* fp1 = fopen("user", "w");
	if (fp1 == NULL) {
		printf("文件打开错误！\n");
		return;
	}
	while (cur1 != NULL) {
		fprintf(fp1, "%s %s\n", cur1->pas.id, cur1->pas.key);
		cur1 = cur1->next;
	}
	fclose(fp1);
}

void deleteteacher(List_key* list_key) {
	//教师
	FILE* fp = fopen("teacher", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	fclose(fp);

	//删除
	char buffer[32];
	printf("请输入账号>");
	scanf("%s", buffer);


	Node_key* cur = list_key->head_key;
	Node_key* prev = NULL;
	while (cur != NULL) {
		if (strcmp(cur->pas.id, buffer) == 0) {
			break;
		}
		prev = cur;
		cur = cur->next;
	}

	if (cur) {
		if (!prev) {
			list_key->head_key = cur->next;//头节点
		}
		else {
			prev->next = cur->next;//后序节点
		}
		free(cur);
	}

	//保存
	Node_key* cur1 = list_key->head_key;
	FILE* fp1 = fopen("teacher", "w");
	if (fp1 == NULL) {
		printf("文件打开错误！\n");
		return;
	}
	while (cur1 != NULL) {
		fprintf(fp1, "%s %s\n", cur1->pas.id, cur1->pas.key);
		cur1 = cur1->next;
	}
	fclose(fp1);
}

void fixmanager(List_key* list_key) {
	//管理员
	FILE* fp = fopen("manager", "r");
	if (!fp) {
		perror("打开失败");
		return;
	}

	//读取文件
	while (!feof(fp)) {
		Node_key* node_key = createNode_key();
		if (!node_key) {
			break;
		}

		if (2 != fscanf(fp, "%s %s\n", node_key->pas.id, node_key->pas.key)) {
			free(node_key);
			break;
		}


		if (!list_key->head_key) {
			list_key->head_key = node_key;
		}
		else {
			Node_key* cur = list_key->head_key;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			cur->next = node_key;
		}


	}
	fclose(fp);

	fp = fopen("user", "w");
	if (fp != NULL) fclose(fp);

	//修改
	char buffer[32];
	printf("请输入账号>");
	scanf("%s", buffer);

	Node_key* cur = list_key->head_key;
	while (cur != NULL) {
		if (strcmp(buffer, cur->pas.id) == 0) {
			printf("请输入新密码>");
			scanf("%s", cur->pas.key);
			printf("修改成功");
			break;
		}
		cur = cur->next;
	}

	if (!cur) {
		printf("没有找到该学生，无法修改，修改失败");
		return;
	}

	//保存进文件
	Node_key* cur1 = list_key->head_key;
	FILE* fp1 = fopen("manager", "w");
	if (fp1 == NULL) {
		printf("文件打开错误！\n");
		return;
	}
	while (cur1 != NULL) {
		fprintf(fp1, "%s %s\n", cur1->pas.id, cur1->pas.key);
		cur1 = cur1->next;
	}
	fclose(fp1);  // 关闭文件，必须加！
}

// 计算总页数
int getTotalPages(List* list, int pageSize) {
	if (list->size == 0 || pageSize <= 0) return 0;
	int totalPages = list->size / pageSize;
	if (list->size % pageSize != 0) {
		totalPages++;
	}
	return totalPages;
}

// 分页打印学生信息
void printStudentByPage(List* list, int pageNum, int pageSize) {
	if (list->head == NULL || pageNum <= 0 || pageSize <= 0) {
		printf("无学生信息可展示！\n");
		return;
	}

	int totalPages = getTotalPages(list, pageSize);
	if (pageNum > totalPages) {
		printf("页码超出范围！总页数：%d\n", totalPages);
		return;
	}

	// 计算当前页起始/结束位置
	int start = (pageNum - 1) * pageSize;
	int end = pageNum * pageSize;
	int currentIndex = 0;

	printf("---------- 第 %d 页 / 总 %d 页 (每页 %d 条) ----------\n", pageNum, totalPages, pageSize);
	printf("* %-10s * %-10s * %-8s * %-8s * %-8s *\n", "学号", "姓名", "语文", "数学", "英语");

	Node* cur = list->head;
	while (cur != NULL) {
		if (currentIndex >= start && currentIndex < end) {
			printf("* %-10llu * %-10s * %-8.1f * %-8.1f * %-8.1f *\n",
				cur->stu.number, cur->stu.name, cur->stu.chinese,
				cur->stu.math, cur->stu.english);
		}
		currentIndex++;
		cur = cur->next;
	}
	printf("---------------------------------------------\n");
}

// 分页交互菜单（处理翻页逻辑）
void studentPageMenu(List* list) {
	int pageSize = 5; // 每页默认展示5条，可自定义
	int totalPages = getTotalPages(list, pageSize);
	if (totalPages == 0) {
		printf("暂无学生信息！\n");
		return;
	}

	int currentPage = 1;
	int choice;
	while (1) {
		system("cls");
		printStudentByPage(list, currentPage, pageSize);
		printf("分页操作：\n");
		printf("1. 上一页\n2. 下一页\n3. 跳转到指定页码\n0. 退出分页\n请选择：");
		scanf("%d", &choice);

		switch (choice) {
		case 1: // 上一页
			if (currentPage > 1) {
				currentPage--;
			}
			else {
				printf("已是第一页！\n");
				system("pause");
			}
			break;
		case 2: // 下一页
			if (currentPage < totalPages) {
				currentPage++;
			}
			else {
				printf("已是最后一页！\n");
				system("pause");
			}
			break;
		case 3: // 跳转指定页码
			printf("请输入要跳转的页码（1-%d）：", totalPages);
			scanf("%d", &currentPage);
			if (currentPage < 1 || currentPage > totalPages) {
				printf("页码无效！\n");
				currentPage = 1; // 重置为第一页
				system("pause");
			}
			break;
		case 0: // 退出
			return;
		default:
			printf("输入错误，请重新选择！\n");
			system("pause");
			break;
		}
	}
}