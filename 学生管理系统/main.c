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

	}

	//----------------------------------------------------------------------------
	if (choice == 2) {//老师端
		
	}

	if (choice == 3) {//管理员端
		
	}

	return 0;
}