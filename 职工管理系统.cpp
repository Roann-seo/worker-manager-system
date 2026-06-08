#include<iostream>
using namespace std;
#include"workerManager.h"
#include"worker.h"
#include"employee.h"
#include"manager.h"
#include"boss.h"


int main() {
	//worker* worker = NULL;
	//worker = new employee(1, "张三", 1);
	//worker->showinfo();
	//delete worker;
	//worker = new manager(2, "李四", 2);
	//worker->showinfo();
	//delete worker;
	//worker = new boss(3, "王五", 3);
	//worker->showinfo();
	//delete worker;

	workermanager wm;
	int choice = 0;//用来存储用户的选项
	while (true) {
		wm.show_menu();
		cout << "请输入你的选择" << endl;
		cin >> choice;
		switch (choice) {
		case 0:
			wm.exitsystem();
			break;//退出
		case 1:
			wm.add_emp();
			break;//增加
		case 2:
			wm.show_emp();
			break;//显示
		case 3:
			wm.del_emp();
			break;//删除
		case 4:
			wm.mod_emp();
			break;//修改
		case 5:
			wm.find_emp();
			break;//查找
		case 6:
			wm.sort_emp();
			break;//排序
		case 7:
			wm.clean_file();
			break;//清空
		default:
			system("cls");//清屏
			break;
		}
	}
	wm.show_menu();

	system("pause");
	return 0;
}