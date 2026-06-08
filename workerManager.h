#pragma once//防止头文件重复包含
#include<iostream>//包含输入输出流头文件
using namespace std;//使用标准命名空间
#include"worker.h"
#include"manager.h"
#include"employee.h"
#include"boss.h"
#include<fstream>
#define FILENAME "empFile.txt"
class workermanager {
public:
	workermanager();
	void show_menu();
	~workermanager();
	void exitsystem();
	//记录职工人数
	int m_empnum;
	//职工数组指针
	worker** m_emparray;
	//添加职工
	void add_emp();
	//保存文件
	void save();
	//判断文件是否为空
	bool m_FileIsEmpty;
	//统计文件中的人数
	int get_empnum();
	//初始化员工
	void init_emp();
	//显示职工的成员函数
	void show_emp();
	//删除职工
	void del_emp();
	//判断职工是否存在，如果存在返回职工所在数组下标的位置，如果不存在返回-1
	int isexist(int id);
	//修改职工
	void mod_emp();
	//查找职工
	void find_emp();
	//按照职工编号排序
	void sort_emp();
	//清空文件
	void clean_file();
};
