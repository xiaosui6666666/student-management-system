#include "Management.h"

// 创建学生链表节点
Node* createNode() {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        perror("内存分配失败");
        return NULL;
    }
    node->next = NULL;
    return node;
}

// 教师菜单
int teacherMenu() {
    printf("************************************\n");
    printf("*     学生信息管理系统(教师端)     *\n");
    printf("************************************\n");
    printf("*          功能选择                *\n");
    printf("*        1. 录入学生信息           *\n");
    printf("*        2. 打印学生信息           *\n");
    printf("*        3. 统计学生人数           *\n");
    printf("*        4. 查询学生信息           *\n");
    printf("*        5. 修改学生信息           *\n");
    printf("*        6. 删除学生信息           *\n");
    printf("*        0. 返回主页面             *\n");
    printf("************************************\n");
    int select = -1;
    scanf("%d", &select);
    return select;
}

// 学生菜单
int studentMenu() {
    printf("************************************\n");
    printf("*     学生信息管理系统(学生端)     *\n");
    printf("************************************\n");
    printf("*          功能选择                *\n");
    printf("*        1. 查询个人成绩           *\n");
    printf("*        2. 查询个人排名           *\n");
    printf("*        3. 查询班级成绩           *\n");
    printf("*        0. 返回上一级             *\n");
    printf("************************************\n");
    int select = -1;
    scanf("%d", &select);
    return select;
}

// 录入学生信息（Bug：姓名输入无长度限制，超长输入会溢出）
void entryStudent(List* list) {
    Node* node = createNode();
    if (!node) return;

    printf("请输入学生学号>");
    scanf("%llu", &(node->stu.number));
    printf("请输入学生姓名>");
    // Bug点1：%s无长度限制，输入超过32字符会溢出name缓冲区，导致程序卡死
    scanf("%s", node->stu.name);
    printf("请输入学生语文成绩>");
    scanf("%f", &(node->stu.chinese));
    printf("请输入学生数学成绩>");
    scanf("%f", &(node->stu.math));
    printf("请输入学生英语成绩>");
    scanf("%f", &(node->stu.english));

    node->next = list->head;
    list->head = node;
    (list->size)++;
    char number_str[20];
    sprintf(number_str, "%llu", node->stu.number);
    writeScoreLog("添加成绩", number_str, "teacher"); // teacher为默认教师账号
}

// 打印所有学生信息
void printStudent(List* list) {
    printf("* %-10s * %-10s * %-8s * %-8s * %-8s *\n", "学号", "姓名", "语文", "数学", "英语");
    Node* cur = list->head;
    while (cur != NULL) {
        printf("* %-10llu * %-10s * %-8.1f * %-8.1f * %-8.1f *\n",
            cur->stu.number, cur->stu.name, cur->stu.chinese, cur->stu.math, cur->stu.english);
        cur = cur->next;
    }
    return;
}

// 保存学生信息到文件
void saveStudent(List* list) {
    FILE* fp = fopen("学生信息.txt", "w");
    if (!fp) {
        perror("文件打开失败");
        return;
    }

    Node* cur = list->head;
    while (cur != NULL) {
        fprintf(fp, "%llu\t%s\t%.1f\t%.1f\t%.1f\n",
            cur->stu.number, cur->stu.name, cur->stu.chinese, cur->stu.math, cur->stu.english);
        cur = cur->next;
    }

    fclose(fp);
    return;
}

// 从文件读取学生信息
void readStudent(List* list) {
    // 先尝试以"r"模式打开文件
    FILE* fp = fopen("学生信息.txt", "r");
    if (fp == NULL) {
        // 如果文件不存在，直接返回，不打印错误
        return;
    }

    // 如果文件存在，继续读取数据
    while (!feof(fp)) {
        Node* node = createNode();
        if (!node) break;

        if (5 != fscanf(fp, "%llu\t%s\t%f\t%f\t%f\n",
            &node->stu.number, node->stu.name, &node->stu.chinese, &node->stu.math, &node->stu.english)) {
            free(node);
            break;
        }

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
    fclose(fp);
    return;
}

// 统计学生人数
void studentNumber(List* list) {
    printf("学生总人数为: %d\n", list->size);
}

// 根据姓名/学号查找学生
Node* findStudent(List* list) {
    char buffer[32];
    printf("请输入学生姓名或学号>");
    // Bug点2：buffer[32]，但scanf无长度限制，超长输入溢出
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

// 根据学号查找学生
Node* findStudent1(List* list, char* id) {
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

// 检查教师账号是否存在
int is_teacherExist(const char* username) {
    FILE* fp = fopen("teacher.txt", "r");
    if (fp == NULL) {
        return 0;
    }
    char id[20], key[20];
    while (fscanf(fp, "%s %s", id, key) != EOF) {
        if (strcmp(id, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// 教师注册（Bug：账号/密码无长度限制）
void registerteacher() {
    char id[20]; char key[20];
    printf("请输入要注册的教师账号:");
    // Bug点3：id[20]，scanf无长度限制，超长输入溢出
    scanf("%s", id);
    if (is_teacherExist(id)) {
        printf("错误！该教师账号已存在，不可重复注册！\n");
        return;
    }
    printf("请输入要注册的密码:");
    // Bug点4：key[20]，scanf无长度限制，超长输入溢出
    scanf("%s", key);

    FILE* fp = fopen("teacher.txt", "a+");
    if (fp == NULL) {
        printf("注册失败，文件打开错误！\n");
        return;
    }
    fprintf(fp, "%s %s\n", id, key);
    fclose(fp);
    writeAccountLog("添加教师账号", id, "admin");
    printf("注册成功！\n");
    return;
}

// 修改学生信息
void alterStudent(List* list) {
    char buffer[32];
    printf("请输入学生姓名或学号>");
    // Bug点5：buffer[32]，scanf无长度限制，超长输入溢出
    scanf("%s", buffer);

    unsigned long long temp = -1;
    sscanf(buffer, "%llu", &temp);

    Node* cur = list->head;
    while (cur != NULL) {
        if (cur->stu.number == temp || strcmp(cur->stu.name, buffer) == 0) {
            printf("请输入要修改的 语文成绩 数学成绩 英语成绩>");
            scanf("%f %f %f", &cur->stu.chinese, &cur->stu.math, &cur->stu.english);
            char number_str[20];
            sprintf(number_str, "%llu", cur->stu.number);
            writeScoreLog("修改成绩", number_str, "teacher");
            printf("修改成功\n");
            break;
        }
        cur = cur->next;
    }

    if (!cur) {
        printf("未找到该学生，无法修改，修改失败\n");
    }
    return;
}

// 删除学生信息
void deleteStudent(List* list) {
    if (list->size == 0) {
        printf("暂无学生\n");
        return;
    }

    char buffer[32];
    printf("请输入学生姓名或学号>");
    // Bug点6：buffer[32]，scanf无长度限制，超长输入溢出
    scanf("%s", buffer);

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

    if (cur) {
        if (!prev) {
            list->head = cur->next;
        }
        else {
            prev->next = cur->next;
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

// 交换两个节点的学生信息
void swapNode(Node* a, Node* b) {
    unsigned long long number_temp;
    char name_temp[32];
    float chinese_temp;
    float english_temp;
    float math_temp;

    number_temp = a->stu.number;
    a->stu.number = b->stu.number;
    b->stu.number = number_temp;

    strcpy(name_temp, a->stu.name);
    strcpy(a->stu.name, b->stu.name);
    strcpy(b->stu.name, name_temp);

    chinese_temp = a->stu.chinese;
    a->stu.chinese = b->stu.chinese;
    b->stu.chinese = chinese_temp;

    math_temp = a->stu.math;
    a->stu.math = b->stu.math;
    b->stu.math = math_temp;

    english_temp = a->stu.english;
    a->stu.english = b->stu.english;
    b->stu.english = english_temp;
}

// 按总分排序（降序）
void sort(List* list) {
    if (list->head == NULL || list->head->next == NULL) {
        return;
    }

    Node* p, * q;
    int flag;
    p = list->head;
    while (p != NULL) {
        flag = 0;
        q = list->head;
        while (q->next != NULL) {
            float totalQ = q->stu.chinese + q->stu.math + q->stu.english;
            float totalQNext = q->next->stu.chinese + q->next->stu.math + q->next->stu.english;

            if (totalQ < totalQNext) {
                swapNode(q, q->next);
                flag = 1;
            }
            q = q->next;
        }
        if (flag == 0) {
            break;
        }
        p = p->next;
    }
}

// 查询学生排名
int scoreRank(List* list) {
    int rank = 1;
    int sign = 0;
    char buffer[32];
    printf("请输入学生姓名或学号>");
    // Bug点7：buffer[32]，scanf无长度限制，超长输入溢出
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

// 根据学号查询排名
int scoreRank1(List* list, char* id) {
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

// 检查学生账号是否存在
int isUserExist(const char* username) {
    FILE* fp = fopen("user.txt", "r");
    if (fp == NULL) {
        return 0;
    }
    char id[20], key[20];
    while (fscanf(fp, "%s %s", id, key) != EOF) {
        if (strcmp(id, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// 打印主菜单
void printFirstmenu() {
    printf("************************************\n");
    printf("*        学生信息管理系统          *\n");
    printf("************功能选择**************\n");
    printf("************1.学生******************\n");
    printf("************2.教师******************\n");
    printf("************3.管理员****************\n");
    printf("************************************\n");
    printf("请选择（1/2/3，输入0退出）：");
}

// 学生注册（Bug：账号/密码无长度限制）
void registerUser() {
    char id[20]; char key[20];
    printf("请输入要注册的学号:");
    // Bug点8：id[20]，scanf无长度限制，超长输入溢出导致卡死
    scanf("%s", id);
    if (isUserExist(id)) {
        printf("错误！该学号已存在，不可重复注册！\n");
        return;
    }
    printf("请输入要注册的密码:");
    // Bug点9：key[20]，scanf无长度限制，超长输入溢出导致卡死
    scanf("%s", key);

    FILE* fp = fopen("user.txt", "a+");
    if (fp == NULL) {
        printf("注册失败，文件打开错误！\n");
        return;
    }
    fprintf(fp, "%s %s\n", id, key);
    fclose(fp);
    // 新增：写入账号添加记录（管理员操作时）
    writeAccountLog("添加学生账号", id, "admin"); // admin为默认管理员账号，可根据实际修改
    printf("注册成功！\n");
    return;
}

// 学生登录（Bug：账号/密码无长度限制）
int loginUser(char** id) {
    *id = (char*)malloc(sizeof(char) * 20);
    char key[20];
    char file_id[20], file_key[20];
    int isLogin = 0;

    printf("请输入登录账号:");
    // Bug点10：malloc的20字节缓冲区，scanf无长度限制，超长输入溢出
    scanf("%s", *id);
    printf("请输入登录密码:");
    // Bug点11：key[20]，scanf无长度限制，超长输入溢出
    scanf("%s", key);

    FILE* fp = fopen("user.txt", "r");
    if (fp == NULL) {
        printf("登录失败，无任何注册账号！\n");
        return 0;
    }
    while (fscanf(fp, "%s %s", file_id, file_key) != EOF) {
        if (strcmp(file_id, *id) == 0 && strcmp(file_key, key) == 0) {
            isLogin = 1;
            break;
        }
    }
    fclose(fp);
    return isLogin;
}

// 教师登录（Bug：账号/密码无长度限制）
int login_teacher() {
    char id[20];
    char key[20];
    char file_id[20], file_key[20];
    int isLogin = 0;

    printf("请输入登录账号:");
    // Bug点12：id[20]，scanf无长度限制，超长输入溢出
    scanf("%s", id);
    printf("请输入登录密码:");
    // Bug点13：key[20]，scanf无长度限制，超长输入溢出
    scanf("%s", key);

    FILE* fp = fopen("teacher.txt", "r");
    if (fp == NULL) {
        printf("登录失败，无任何注册账号！\n");
        return 0;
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

// 检查管理员账号是否存在
int isManagerExist(const char* username) {
    FILE* fp = fopen("manager.txt", "r");
    if (fp == NULL) {
        return 0;
    }
    char id[20], key[20];
    while (fscanf(fp, "%s %s", id, key) != EOF) {
        if (strcmp(id, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// 管理员注册（Bug：账号/密码无长度限制）
void registerManager() {
    char id[20]; char key[20];
    printf("请输入要注册的管理员账号:");
    // Bug点14：id[20]，scanf无长度限制，超长输入溢出
    scanf("%s", id);
    if (isManagerExist(id)) {
        printf("错误！该管理员账号已存在，不可重复注册！\n");
        return;
    }
    printf("请输入要注册的密码:");
    // Bug点15：key[20]，scanf无长度限制，超长输入溢出
    scanf("%s", key);

    FILE* fp = fopen("manager.txt", "a+");
    if (fp == NULL) {
        printf("注册失败，文件打开错误！\n");
        return;
    }
    fprintf(fp, "%s %s\n", id, key);
    fclose(fp);
    printf("注册成功！\n");
    return;
}

// 管理员登录（Bug：账号/密码无长度限制）
int login_manager() {
    char id[20];
    char key[20];
    char file_id[20], file_key[20];
    int isLogin = 0;

    printf("请输入登录账号:");
    // Bug点16：id[20]，scanf无长度限制，超长输入溢出
    scanf("%s", id);
    printf("请输入登录密码:");
    // Bug点17：key[20]，scanf无长度限制，超长输入溢出
    scanf("%s", key);

    FILE* fp = fopen("manager.txt", "r");
    if (fp == NULL) {
        printf("登录失败，无任何注册账号！\n");
        return 0;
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

// 创建密码链表节点
Node_key* createNode_key() {
    Node_key* node_key = (Node_key*)malloc(sizeof(Node_key));
    if (!node_key) {
        perror("内存分配失败");
        return NULL;
    }
    node_key->next = NULL;
    return node_key;
}

// 读取所有账号密码（学生+教师）
// 读取所有账号密码（拆分学生/教师，存入同一个链表，用特殊标记区分）
void readKey(List_key* list_key) {
    // 先清空链表，避免重复读取
    Node_key* temp = list_key->head_key;
    while (temp != NULL) {
        Node_key* next = temp->next;
        free(temp);
        temp = next;
    }
    list_key->head_key = NULL;

    // 读取学生账号（在id前加"[学生]"标记，方便后续区分）
    FILE* fp = fopen("user.txt", "r");
    if (fp != NULL) {
        while (!feof(fp)) {
            Node_key* node_key = createNode_key();
            if (!node_key) break;
            char raw_id[20], raw_key[20];
            if (2 != fscanf(fp, "%s %s\n", raw_id, raw_key)) {
                free(node_key);
                break;
            }
            // 拼接标记，格式：[学生] + 原账号
            sprintf(node_key->pas.id, "[学生] %s", raw_id);
            strcpy(node_key->pas.key, raw_key);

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
    }

    // 读取教师账号（在id前加"[教师]"标记）
    FILE* fp1 = fopen("teacher.txt", "r");
    if (fp1 != NULL) {
        while (!feof(fp1)) {
            Node_key* node_key = createNode_key();
            if (!node_key) break;
            char raw_id[20], raw_key[20];
            if (2 != fscanf(fp1, "%s %s\n", raw_id, raw_key)) {
                free(node_key);
                break;
            }
            // 拼接标记，格式：[教师] + 原账号
            sprintf(node_key->pas.id, "[教师] %s", raw_id);
            strcpy(node_key->pas.key, raw_key);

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
        fclose(fp1);
    }
    return;
}

// 打印所有账号密码
void printKey(List_key* list_key) {
    printf("\n=========================================\n");
    printf("**********      学生账号列表      **********\n");
    printf("*          账号          *    密码    *\n");
    printf("-----------------------------------------\n");

    // 先打印学生账号
    Node_key* cur = list_key->head_key;
    int has_student = 0; // 标记是否有学生账号
    while (cur != NULL) {
        // 判断是否是学生账号（包含"[学生]"标记）
        if (strstr(cur->pas.id, "[学生]") != NULL) {
            has_student = 1;
            printf("* %-20s * %-8s *\n", cur->pas.id, cur->pas.key);
        }
        cur = cur->next;
    }
    if (!has_student) {
        printf("*            暂无学生账号            *\n");
    }

    printf("=========================================\n");
    printf("**********      教师账号列表      **********\n");
    printf("*          账号          *    密码    *\n");
    printf("-----------------------------------------\n");

    // 再打印教师账号
    cur = list_key->head_key;
    int has_teacher = 0; // 标记是否有教师账号
    while (cur != NULL) {
        // 判断是否是教师账号（包含"[教师]"标记）
        if (strstr(cur->pas.id, "[教师]") != NULL) {
            has_teacher = 1;
            printf("* %-20s * %-8s *\n", cur->pas.id, cur->pas.key);
        }
        cur = cur->next;
    }
    if (!has_teacher) {
        printf("*            暂无教师账号            *\n");
    }
    printf("=========================================\n");
    return;
}

// 管理员菜单
int manageMenu() {
    printf("************************************\n");
    printf("*    学生信息管理系统(管理员端)  *\n");
    printf("************************************\n");
    printf("*          功能选择                *\n");
    printf("*        1. 添加账号密码           *\n");
    printf("*        2. 修改账号密码           *\n");
    printf("*        3. 删除账号密码           *\n");
    printf("*        4. 查看账号密码           *\n");
    printf("*        5. 进入教师系统           *\n");
    printf("*        6. 查看操作记录           *\n");
    printf("*        0. 返回主页面             *\n");
    printf("************************************\n");
    int select = -1;
    scanf("%d", &select);
    system("cls");
    return select;
}

// 管理员选择账号类型（学生/教师）
int managerselectId() {
    printf("请选择：1. 学生账号   2. 教师账号\n");
    printf("选择> ");
    int select = -1;
    scanf("%d", &select);
    system("cls");
    return select;
}

// 修改教师密码（Bug：账号/密码无长度限制）
void fixteacher(List_key* list_key) {
    FILE* fp = fopen("teacher.txt", "r");
    if (!fp) {
        perror("文件打开失败");
        return;
    }
    while (!feof(fp)) {
        Node_key* node_key = createNode_key();
        if (!node_key) break;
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

    char buffer[32];
    printf("请输入账号>");
    // Bug点18：buffer[32]，scanf无长度限制，超长输入溢出
    scanf("%s", buffer);

    Node_key* cur = list_key->head_key;
    while (cur != NULL) {
        if (strcmp(buffer, cur->pas.id) == 0) {
            printf("请输入新密码>");
            // Bug点19：密码无长度限制，超长输入溢出
            scanf("%s", cur->pas.key);
            writeAccountLog("修改教师密码", buffer, "admin");
            printf("修改成功\n");
            break;
        }
        cur = cur->next;
    }
    if (!cur) {
        printf("未找到该教师，无法修改，修改失败\n");
        return;
    }

    Node_key* cur1 = list_key->head_key;
    fp = fopen("teacher.txt", "w");
    if (fp == NULL) {
        printf("文件打开错误！\n");
        return;
    }
    while (cur1 != NULL) {
        fprintf(fp, "%s %s\n", cur1->pas.id, cur1->pas.key);
        cur1 = cur1->next;
    }
    fclose(fp);
}

// 修改学生密码（Bug：账号/密码无长度限制）
void fixuser(List_key* list_key) {
    FILE* fp = fopen("user.txt", "r");
    if (!fp) {
        perror("文件打开失败");
        return;
    }
    while (!feof(fp)) {
        Node_key* node_key = createNode_key();
        if (!node_key) break;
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

    char buffer[32];
    printf("请输入账号>");
    // Bug点20：buffer[32]，scanf无长度限制，超长输入溢出
    scanf("%s", buffer);

    Node_key* cur = list_key->head_key;
    while (cur != NULL) {
        if (strcmp(buffer, cur->pas.id) == 0) {
            printf("请输入新密码>");
            // Bug点21：密码无长度限制，超长输入溢出
            scanf("%s", cur->pas.key);
            writeAccountLog("修改学生密码", buffer, "admin");
            printf("修改成功\n");
            break;
        }
        cur = cur->next;
    }
    if (!cur) {
        printf("未找到该学生，无法修改，修改失败\n");
        return;
    }

    Node_key* cur1 = list_key->head_key;
    FILE* fp1 = fopen("user.txt", "w");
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

// 删除学生账号（Bug：账号无长度限制）
void deleteuser(List_key* list_key) {
    // 先清空链表
    Node_key* temp_key = list_key->head_key;
    while (temp_key != NULL) {
        Node_key* next = temp_key->next;
        free(temp_key);
        temp_key = next;
    }
    list_key->head_key = NULL;

    // 读取user.txt到链表
    FILE* fp = fopen("user.txt", "r");
    if (!fp) {
        perror("文件打开失败");
        return;
    }
    while (!feof(fp)) {
        Node_key* node_key = createNode_key();
        if (!node_key) break;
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

    // 输入要删除的账号
    char buffer[32];
    printf("请输入要删除的学生账号>");
    scanf("%19s", buffer);
    while (getchar() != '\n');

    // 查找并删除目标节点
    Node_key* cur = list_key->head_key;
    Node_key* prev = NULL;
    int is_deleted = 0;
    while (cur != NULL) {
        if (strcmp(cur->pas.id, buffer) == 0) {
            is_deleted = 1;
            if (!prev) {
                list_key->head_key = cur->next;
            }
            else {
                prev->next = cur->next;
            }
            free(cur);
            break;
        }
        prev = cur;
        cur = cur->next;
    }

    if (!is_deleted) {
        printf("未找到该学生账号，删除失败！\n");
        return;
    }

    // 写入剩余账号到文件
    FILE* fp1 = fopen("user.txt", "w");
    if (fp1 == NULL) {
        printf("文件打开错误！\n");
        return;
    }
    Node_key* cur1 = list_key->head_key;
    while (cur1 != NULL) {
        fprintf(fp1, "%s %s\n", cur1->pas.id, cur1->pas.key);
        cur1 = cur1->next;
    }
    fclose(fp1);
    writeAccountLog("删除学生账号", buffer, "admin");
    printf("学生账号 %s 删除成功！\n", buffer);
}

// 删除教师账号（Bug：账号无长度限制）
void deleteteacher(List_key* list_key) {
    // 修复1：先清空链表，避免重复读取导致数据混乱
    Node_key* temp_key = list_key->head_key;
    while (temp_key != NULL) {
        Node_key* next = temp_key->next;
        free(temp_key);
        temp_key = next;
    }
    list_key->head_key = NULL;

    // 读取teacher.txt到链表
    FILE* fp = fopen("teacher.txt", "r");
    if (!fp) {
        perror("文件打开失败");
        return;
    }
    while (!feof(fp)) {
        Node_key* node_key = createNode_key();
        if (!node_key) break;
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

    // 输入要删除的账号
    char buffer[32];
    printf("请输入要删除的教师账号>");
    scanf("%19s", buffer); // 限制输入长度，避免溢出
    while (getchar() != '\n'); // 清理缓冲区

    // 查找并删除目标节点
    Node_key* cur = list_key->head_key;
    Node_key* prev = NULL;
    int is_deleted = 0; // 标记是否找到并删除目标
    while (cur != NULL) {
        if (strcmp(cur->pas.id, buffer) == 0) {
            is_deleted = 1;
            // 移除目标节点
            if (!prev) {
                list_key->head_key = cur->next;
            }
            else {
                prev->next = cur->next;
            }
            free(cur); // 释放目标节点内存
            break; // 找到并删除后立即退出循环，避免删多
        }
        prev = cur;
        cur = cur->next;
    }

    if (!is_deleted) {
        printf("未找到该教师账号，删除失败！\n");
        return;
    }

    // 修复2：用正确的链表头指针遍历，写入剩余账号
    FILE* fp1 = fopen("teacher.txt", "w");
    if (fp1 == NULL) {
        printf("文件打开错误！\n");
        return;
    }
    Node_key* cur1 = list_key->head_key; // 用链表头指针，而非已释放的cur
    while (cur1 != NULL) {
        fprintf(fp1, "%s %s\n", cur1->pas.id, cur1->pas.key);
        cur1 = cur1->next;
    }
    fclose(fp1);
    writeAccountLog("删除教师账号", buffer, "admin");
    printf("教师账号 %s 删除成功！\n", buffer);
}

// 修改管理员密码（Bug：账号/密码无长度限制）
void fixmanager(List_key* list_key) {
    FILE* fp = fopen("manager.txt", "r");
    if (!fp) {
        perror("文件打开失败");
        return;
    }
    while (!feof(fp)) {
        Node_key* node_key = createNode_key();
        if (!node_key) break;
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

    fp = fopen("user.txt", "w");
    if (fp != NULL) fclose(fp);

    char buffer[32];
    printf("请输入账号>");
    // Bug点24：buffer[32]，scanf无长度限制，超长输入溢出
    scanf("%s", buffer);

    Node_key* cur = list_key->head_key;
    while (cur != NULL) {
        if (strcmp(buffer, cur->pas.id) == 0) {
            printf("请输入新密码>");
            // Bug点25：密码无长度限制，超长输入溢出
            scanf("%s", cur->pas.key);
            printf("修改成功\n");
            break;
        }
        cur = cur->next;
    }
    if (!cur) {
        printf("未找到该学生，无法修改，修改失败\n");
        return;
    }

    Node_key* cur1 = list_key->head_key;
    FILE* fp1 = fopen("manager.txt", "w");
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

// 获取总页数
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
        printf("页码超出范围，最大页码为%d\n", totalPages);
        return;
    }

    int start = (pageNum - 1) * pageSize;
    int end = pageNum * pageSize;
    int currentIndex = 0;

    printf("---------- 第 %d 页 / 共 %d 页 (每页 %d 条) ----------\n", pageNum, totalPages, pageSize);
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

// 分页菜单
void studentPageMenu(List* list) {
    int pageSize = 5;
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
        printf("分页操作菜单\n");
        printf("1. 上一页\n2. 下一页\n3. 跳转至指定页码\n0. 退出分页\n请选择：");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (currentPage > 1) {
                currentPage--;
            }
            else {
                printf("已是第一页！\n");
                system("pause");
            }
            break;
        case 2:
            if (currentPage < totalPages) {
                currentPage++;
            }
            else {
                printf("已是最后一页！\n");
                system("pause");
            }
            break;
        case 3:
            printf("请输入要跳转的页码(1-%d)：", totalPages);
            scanf("%d", &currentPage);
            if (currentPage < 1 || currentPage > totalPages) {
                printf("页码无效！\n");
                currentPage = 1;
                system("pause");
            }
            break;
        case 0:
            return;
        default:
            printf("输入错误，请重新选择！\n");
            system("pause");
            break;
        }
    }
}

#include <time.h> // 新增头文件，用于获取当前时间

// 写入账号操作日志（op_type：添加/修改/删除；account：操作的账号；operator_id：管理员账号）
void writeAccountLog(const char* op_type, const char* account, const char* operator_id) {
    // 获取当前时间
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char time_str[50];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", t);

    // 追加写入账号日志文件
    FILE* fp = fopen("account_log.txt", "a+");
    if (fp == NULL) {
        printf("操作记录写入失败！\n");
        return;
    }
    // 格式：时间 | 操作类型 | 操作账号 | 操作者（管理员）
    fprintf(fp, "%s | %s | %s | 管理员(%s)\n", time_str, op_type, account, operator_id);
    fflush(fp);
    fclose(fp);
}

// 写入成绩操作日志（op_type：添加/修改/删除；student_id：学生学号；operator_id：管理员/教师账号）
void writeScoreLog(const char* op_type, const char* student_id, const char* operator_id) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char time_str[50];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", t);

    FILE* fp = fopen("score_log.txt", "a+");
    if (fp == NULL) {
        printf("成绩记录写入失败！\n");
        return;
    }
    // 格式：时间 | 操作类型 | 学生学号 | 操作者
    fprintf(fp, "%s | %s | %s | %s\n", time_str, op_type, student_id, operator_id);
    fflush(fp);
    fclose(fp);
}

// 打印所有操作记录（管理员专用）
void printAllLogs() {
    printf("\n=========================================\n");
    printf("**********      账号操作记录      **********\n");
    printf("* 时间                | 操作 | 账号 | 操作者 *\n");
    printf("-----------------------------------------\n");

    // 打印账号操作记录
    FILE* fp_account = fopen("account_log.txt", "r");
    if (fp_account != NULL) {
        char line[200];
        int has_log = 0;
        while (fgets(line, sizeof(line), fp_account) != NULL) {
            has_log = 1;
            printf("* %s", line); // 直接打印行（已包含换行）
        }
        if (!has_log) {
            printf("*            暂无账号操作记录            *\n");
        }
        fclose(fp_account);
    }
    else {
        printf("*            暂无账号操作记录            *\n");
    }

    printf("=========================================\n");
    printf("**********      成绩操作记录      **********\n");
    printf("* 时间                | 操作 | 学号 | 操作者 *\n");
    printf("-----------------------------------------\n");

    // 打印成绩操作记录
    FILE* fp_score = fopen("score_log.txt", "r");
    if (fp_score != NULL) {
        char line[200];
        int has_log = 0;
        while (fgets(line, sizeof(line), fp_score) != NULL) {
            has_log = 1;
            printf("* %s", line);
        }
        if (!has_log) {
            printf("*            暂无成绩操作记录            *\n");
        }
        fclose(fp_score);
    }
    else {
        printf("*            暂无成绩操作记录            *\n");
    }
    printf("=========================================\n");
}