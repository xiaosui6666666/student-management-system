#include <stdio.h>
#include "Management.h"
#include <stdlib.h>

int main() {
	//打印身份选择
mainmenu:
	system("cls");
	printFirstmenu();

	//选择身份
	int choice = 0;
	scanf("%d", &choice);
	if (!choice) {
		printf("不合法访问");
		return 0;
	}
	system("cls\n");


	//---------------------------------------------------------------------------
	if (choice == 1) {//学生端
	start:
		printf("**************1.登录***************\n");
		printf("**************2.注册***************\n");
		printf("**************3.忘记密码***********\n");
		printf("**************0.返回上一页*********\n");
		int choice1;
		scanf("%d", &choice1);
		system("cls\n");
		switch (choice1) {
		case 0:
			goto mainmenu;
			break;
		case 1: {//查询功能
			char* id = NULL;
			int isLogin = loginUser(&id);//id 二级指针
			system("cls");

			if (isLogin) {//查询具体，成功登录
				List list;
				list.head = NULL;
				list.size = 0;
				readStudent(&list);//具体查询时添加read

				int sign = 1;
				while (sign) {
					switch (studentMenu()) {
					case 0:
						goto mainmenu;
						break;
					case 1: {
						Node* node = findStudent1(&list, id);
						if (!node) {
							printf("没有找到该学生");
							break;
						}
						else {
							printf("*   学号    *   姓名   *   语文    *    数学    *    英语    *\n");
							printf("* %llu     *    %s    *    %.1f   *     %.1f   *     %.1f   *\n", node->stu.number, node->stu.name, node->stu.chinese, node->stu.math, node->stu.english);
						}
						break;
					}
					case 2: {
						int rank = scoreRank1(&list, id);
						if (!rank) {
							printf("没有查询到该学生\n");
						}
						else {
							printf("你的总分排名为: %d\n", rank);
						}
						break;
					}
					case 3:
						printStudent(&list);
						break;
					}

					system("pause");
					system("cls\n");
				}
			}
			else {
				printf("登录失败!");
			}
			break;
		}
		case 2: {//注册功能
			registerUser();
			system("cls");
			goto start;
			break;
		}
		case 3://忘记密码
		{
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

	//----------------------------------------------------------------------------
	if (choice == 2) {//老师端
		start1: 
		printf("**************1.登录***************\n");
		printf("**************2.注册***************\n");
		printf("**************3.忘记密码***********\n");
		printf("**************0.返回上一页*********\n");
		int choice1;
		scanf("%d", &choice1);
		system("cls\n");
		switch (choice1) {
		case 0:
			goto mainmenu;
			break;
		case 1: {
			char* id = NULL;
			int isLogin = login_teacher();
			system("cls");

			if (isLogin) {
				List list;
				list.head = NULL;
				list.size = 0;
				readStudent(&list);//把文本文件存在链表中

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
						printf("保存成功\n");
						break;
					case 2:
						printStudent(&list);
						break;
						/*case 3:*/
							/*sort(&list);*/
							/*saveStudent(&list);
							printf("保存成功");*/
							/*break;*/
					case 3:
						studentNumber(&list);
						break;
					case 4: {
						Node* node = findStudent(&list);
						if (!node) {
							printf("没有找到该学生");
							break;
						}
						else {
							printf("* %llu     *    %s    *    %.1f   *     %.1f   *     %.1f   *\n", node->stu.number, node->stu.name, node->stu.chinese, node->stu.math, node->stu.english);
						}
						break;
					}
					case 5:
						alterStudent(&list);
						break;
					case 6:
						deleteStudent(&list);
						printf("删除成功\n");
						break;
					}

					if (sign) {
						system("pause");

						system("cls\n");
					}
				}
				
			}
			else {
				printf("登录失败!");
			}
			break;
		}
		case 2: {
			registerteacher();
			system("cls");
			goto start1;
			break;
		}
		case 3://忘记密码
		{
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

	if (choice == 3) {//管理员端
		printf("**************1.登录***************\n");
		printf("**************2.注册***************\n");
		printf("**************3.忘记密码***********\n");
		printf("**************0.返回上一页*********\n");
		int choice1;
		scanf("%d", &choice1);
		system("cls\n");
		switch (choice1) {
		case 0:
			goto mainmenu;
			break;
		case 1: {
			char* id = NULL;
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
						case 1: {//修改学生账号
							List_key list_key;
							list_key.head_key = NULL;

							fixuser(&list_key);
							system("pause");
							system("cls");
							break;
						}
						case 2: {//修改老师账号
							List_key list_key;
							list_key.head_key = NULL;
							fixteacher(&list_key);
							system("pause");
							system("cls");
							break;
						}
						}
						break;
					}case 3: {
						switch (managerselectId()) {
						case 1: {//删除学生账号
							List_key list_key;
							list_key.head_key = NULL;

							deleteuser(&list_key);
							system("pause");
							system("cls");
							break;
						}
						case 2: {//删除老师账号
							List_key list_key;
							list_key.head_key = NULL;

							deleteteacher(&list_key);
							system("pause");
							system("cls");
							break;
						}
						}
						break;
					}case 4: {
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
					}
				}
			}
			else {
				printf("登录失败！");
			}
			break;
		}
		case 2: {
			registerManager();
			system("cls");
			goto start;
			break;
		}
		case 3://忘记密码
		{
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