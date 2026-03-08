#include "Management.h"

int main() {
    // 设置控制台编码为GBK（解决中文乱码，Windows系统）
    system("chcp 936 > nul");

    mainmenu:
    system("cls");
    printFirstmenu();

    int choice = 0;
    scanf("%d", &choice);
    if (!choice) {
        printf("程序退出！\n");
        return 0;
    }
    system("cls");

    // 学生端
    if (choice == 1) {
    start:
        printf("**************1.登录***************\n");
        printf("**************2.注册***************\n");
        printf("**************3.修改密码***********\n");
        printf("**************0.返回上一页*********\n");
        int choice1;
        scanf("%d", &choice1);
        system("cls");
        switch (choice1) {
        case 0:
            goto mainmenu;
            break;
        case 1: {
            char* id = NULL;
            int isLogin = loginUser(&id);
            system("cls");

            if (isLogin) {
                List list;
                list.head = NULL;
                list.size = 0;
                readStudent(&list);

                int sign = 1;
                while (sign) {
                    switch (studentMenu()) {
                    case 0:
                        goto mainmenu;
                        break;
                    case 1: {
                        Node* node = findStudent1(&list, id);
                        if (!node) {
                            printf("未找到该学生！\n");
                            break;
                        }
                        else {
                            printf("* %-10s * %-10s * %-8s * %-8s * %-8s *\n", "学号", "姓名", "语文", "数学", "英语");
                            printf("* %-10llu * %-10s * %-8.1f * %-8.1f * %-8.1f *\n",
                                node->stu.number, node->stu.name, node->stu.chinese,
                                node->stu.math, node->stu.english);
                        }
                        break;
                    }
                    case 2: {
                        int rank = scoreRank1(&list, id);
                        if (!rank) {
                            printf("未查询到该学生！\n");
                        }
                        else {
                            printf("你的总成绩排名为: %d\n", rank);
                        }
                        break;
                    }
                    case 3:
                        printStudent(&list);
                        break;
                    }
                    system("pause");
                    system("cls");
                }
            }
            else {
                printf("登录失败！\n");
            }
            break;
        }
        case 2: {
            registerUser();
            system("cls");
            goto start;
            break;
        }
        case 3: {
            List_key list_key;
            list_key.head_key = NULL;
            fixuser(&list_key);
            system("pause");
            system("cls");
            goto start;
            break;
        }
        }
    }

    // 教师端
    if (choice == 2) {
    start1:
        printf("**************1.登录***************\n");
        printf("**************2.注册***************\n");
        printf("**************3.修改密码***********\n");
        printf("**************0.返回上一页*********\n");
        int choice1;
        scanf("%d", &choice1);
        system("cls");
        switch (choice1) {
        case 0:
            goto mainmenu;
            break;
        case 1: {
            int isLogin = login_teacher();
            system("cls");

            if (isLogin) {
                List list;
                list.head = NULL;
                list.size = 0;
                readStudent(&list);

                int sign = 1;
                while (sign) {
                teacher:
                    switch (teacherMenu()) {
                    case 0:
                        goto mainmenu;
                        break;
                    case 1:
                        entryStudent(&list);
                        sort(&list);
                        saveStudent(&list);
                        printf("录入成功！\n");
                        break;
                    case 2:
                        studentPageMenu(&list);
                        break;
                    case 3:
                        studentNumber(&list);
                        break;
                    case 4: {
                        Node* node = findStudent(&list);
                        if (!node) {
                            printf("未找到该学生！\n");
                            break;
                        }
                        else {
                            printf("* %llu     *    %s    *    %.1f   *     %.1f   *     %.1f   *\n",
                                node->stu.number, node->stu.name, node->stu.chinese,
                                node->stu.math, node->stu.english);
                        }
                        break;
                    }
                    case 5:
                        alterStudent(&list);
                        saveStudent(&list);
                        break;
                    case 6:
                        deleteStudent(&list);
                        saveStudent(&list);
                        break;
                    }
                    if (sign) {
                        system("pause");
                        system("cls");
                    }
                }
            }
            else {
                printf("登录失败！\n");
            }
            break;
        }
        case 2: {
            registerteacher();
            system("cls");
            goto start1;
            break;
        }
        case 3: {
            List_key list_key;
            list_key.head_key = NULL;
            fixteacher(&list_key);
            system("pause");
            system("cls");
            goto start1;
            break;
        }
        }
    }

    // 管理员端
    if (choice == 3) {
        printf("**************1.登录***************\n");
        printf("**************2.注册***************\n");
        printf("**************3.修改密码***********\n");
        printf("**************0.返回上一页*********\n");
        int choice1;
        scanf("%d", &choice1);
        system("cls");
        switch (choice1) {
        case 0:
            goto mainmenu;
            break;
        case 1: {
            int isLogin = login_manager();
            system("cls");

            if (isLogin) {
                while (1) {
                sign1:
                    switch (manageMenu()) {
                    case 0:
                        goto mainmenu;
                        break;
                    case 1: {
                        switch (managerselectId()) {
                        case 1: {
                            registerUser();
                            system("pause");
                            system("cls");
                            goto sign1;
                        }
                        case 2: {
                            registerteacher();
                            system("pause");
                            system("cls");
                            goto sign1;
                        }
                        }
                    }
                    case 2: {
                        switch (managerselectId()) {
                        case 1: {
                            List_key list_key;
                            list_key.head_key = NULL;
                            fixuser(&list_key);
                            system("pause");
                            system("cls");
                            break;
                        }
                        case 2: {
                            List_key list_key;
                            list_key.head_key = NULL;
                            fixteacher(&list_key);
                            system("pause");
                            system("cls");
                            break;
                        }
                        }
                        break;
                    }
                    case 3: {
                        switch (managerselectId()) {
                        case 1: {
                            List_key list_key;
                            list_key.head_key = NULL;
                            deleteuser(&list_key);
                            system("pause");
                            system("cls");
                            break;
                        }
                        case 2: {
                            List_key list_key;
                            list_key.head_key = NULL;
                            deleteteacher(&list_key);
                            system("pause");
                            system("cls");
                            break;
                        }
                        }
                        break;
                    }
                    case 4: {
                        List_key list_key;
                        list_key.head_key = NULL;
                        readKey(&list_key);
                        printKey(&list_key);
                        system("pause");
                        system("cls");
                        break;
                    }
                    case 5: {
                        goto teacher;
                        break;
                    }
                    case 6: {
                        printAllLogs();
                        system("pause");
                        system("cls");
                        break;
                    }
                    }
                }
            }
            else {
                printf("登录失败！\n");
                system("pause");
                system("cls");
            }
            break;
        }
        case 2: {
            registerManager();
            system("cls");
            goto start;
            break;
        }
        case 3: {
            List_key list_key;
            list_key.head_key = NULL;
            fixmanager(&list_key);
            system("pause");
            system("cls");
            goto start;
            break;
        }
        }
    }

    return 0;
}