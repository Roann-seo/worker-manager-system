#include"workerManager.h"
workermanager::workermanager() {
	//1.文件不存在
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	if (!ifs.is_open()) {
		cout << "文件不存在" << endl;
		//初始化属性
		//初始化记录人数
		m_empnum = 0;
		//初始化数组指针
		m_emparray = NULL;
		//初始化文件是否为空
		m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	//2.文件存在但数据为空
	char ch;
	ifs >> ch;
	if (ifs.eof()) {
		cout << "文件为空" << endl;
		//初始化属性
		//初始化记录人数
		m_empnum = 0;
		//初始化数组指针
		m_emparray = NULL;
		//初始化文件是否为空
		m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	//3.文件存在并且记录数据
	int num = get_empnum();
	cout << "职工的人数为" << num << endl;
	m_empnum = num;
	//开辟空间
	m_emparray = new worker * [m_empnum];
	//将文件中的数据存到数组中
	init_emp();//数据初始化
	//测试代码
	//for (int i = 0; i < m_empnum; i++) {
	//	cout << "职工编号" << m_emparray[i]->m_id << endl;
	//	cout << "姓名" << m_emparray[i]->m_name << endl;
	//	cout << "部门编号" << m_emparray[i]->m_deptid << endl;
	//}
}
void workermanager::show_menu() {
	cout << "************************************" << endl;
	cout << "***********0.退出管理程序***********" << endl;
	cout << "***********1.增加职员信息***********" << endl;
	cout << "***********2.显示职员信息***********" << endl;
	cout << "***********3.删除离职职工***********" << endl;
	cout << "***********4.修改职工信息***********" << endl;
	cout << "***********5.查找职工信息***********" << endl;
	cout << "***********6.按照编号排序***********" << endl;
	cout << "***********7.清空所有文档***********" << endl;
	cout << "************************************" << endl;
	cout << endl;
}
void workermanager::exitsystem() {
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);//退出程序
}
void workermanager::add_emp() {
	cout << "请输入添加职工的数量" << endl;
	int addnum = 0;
	cin >> addnum;
	if (addnum > 0) {
		//计算添加新空间
		int newsize = m_empnum + addnum;//新空间的大小等于原来的纪录人数＋新增人数
		//开辟新空间
		worker**newspace=new worker* [newsize];
		//将原来空间下数据拷贝到新空间下
		if (m_emparray != NULL) {
			for (int i = 0; i < m_empnum; i++) {
				newspace[i] = m_emparray[i];
			}
		}
		//批量添加新数据
		for (int i = 0; i < addnum; i++) {
			int id;//职工编号
			string name;
			int dselect;//部门让你选择
			cout << "请输入第" << i + 1 << "个新职工编号" << endl;
			cin >> id;
			cout << "请输入第" << i + 1 << "个新职工姓名" << endl;
			cin >> name;
			cout << "请选择该职工岗位" << endl;
			cout << "1.普通职员" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dselect;
			worker* worker = NULL;
			switch (dselect) {
			case 1:
				worker = new employee(id, name, 1);
				break;
			case 2:
				worker = new manager(id, name, 2);
				break;
			case 3:
				worker = new boss(id, name, 3);
				break;
			}
			//将创建的职工指针保存到数组中
			newspace[m_empnum + i] = worker;
		}
		//释放原有的空间
		delete[]m_emparray;
		//更改新空间指向
		m_emparray = newspace;
		//更新新的职工人数
		m_empnum = newsize;
		m_FileIsEmpty = false;
		cout << "成功添加" << addnum << "人" << endl;
		save();
	}
	else {
		cout << "输入有误" << endl;
	}
	//按任意键 回到上级目录
	system("pause");
	system("cls");
}
void workermanager::save() {
	ofstream ofs;
	ofs.open(FILENAME, ios::out);//以输出的方式来写文件
	for (int i = 0; i < m_empnum; i++) {
		ofs << m_emparray[i]->m_id << " "
			<< m_emparray[i]->m_name << " "
			<< m_emparray[i]->m_deptid << endl;
	}
	ofs.close();
}
int workermanager::get_empnum() {
	ifstream ifs;
	ifs.open(FILENAME, ios::in);//读文件打开
	int id; 
	string name;
	int did;
	int num = 0;
	while (ifs >> id && ifs >> name && ifs >> did) {
		num++;//统计人数
	}
	return num;
}
//初始化员工
void workermanager::init_emp() {
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	int id;
	string name;
	int did;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did) {
		worker* worker = NULL;
		if (did == 1) {
			worker = new employee(id, name, did);
		}
		else if (did == 2) {
			worker = new manager(id, name, did);
		}
		else {
			worker = new boss(id, name, did);
		}
		m_emparray[index] = worker;
		index++;
	}
	ifs.close();
}
//显示职工
void workermanager::show_emp() {
	//判断文件是否为空
	if (m_FileIsEmpty) {
		cout << "文件不存在或者为空" << endl;
	}
	else {
		for (int i = 0; i < m_empnum; i++) {
			m_emparray[i]->showinfo();
		}
	}
	system("pause");
	system("cls");
}
//删除职工
void workermanager::del_emp() {
	if (m_FileIsEmpty) {
		cout << "文件不存在或者文件为空！" << endl;
	}
	else {
		//按照职工编号删除
		cout << "请输入想要删除的职工编号" << endl;
		int id = 0;
		cin >> id;
		int index = isexist(id);
		if (index != -1)//说明职工存在
		{
			for (int i = index; i < m_empnum-1; i++) {
				m_emparray[i] = m_emparray[i + 1];//数据前移
			}
			m_empnum--;//更新数组中记录成员个数
			//同步更新到文件中
			save();
			cout << "删除成功" << endl;
		}
		else {
			cout << "职工不存在，删除失败" << endl;
		}
	}
	system("pause");
	system("cls");
}
//判断职工是否存在，如果存在返回职工所在数组下标的位置，如果不存在返回-1
int workermanager::isexist(int id) {
	int index = -1;
	for (int i = 0; i < m_empnum; i++) {
		if (m_emparray[i]->m_id == id) {
			//找到职工
			index = i;
			break;
		}
	}
	return index;
}
//修改职工
void workermanager::mod_emp() {
	if (m_FileIsEmpty) {
		cout << "文件不存在或者记录为空" << endl;
	}
	else {
		cout << "请输入修改职工编号" << endl;
		int id;
		cin >> id;
		int ret = isexist(id);
		if (ret != -1) {
			cout << "查找成功" << endl;
			delete m_emparray[ret];
			cout << "请重新输入要修改的内容" << endl;
			int newid=0;
			string newname=" ";
			int newdid=0;
			cout << "请输入新编号" << endl;
			cin >> newid;
			cout << "请输入新姓名" << endl;
			cin >> newname;
			cout << "请输入新编号"
				<< "1.普通员工"
				<< "2.经理"
				<< "3.老板" << endl;
			cin >> newdid;
			worker* worker = NULL;
			switch (newdid) {
			case 1:
				worker = new employee(newid, newname, newdid);
				break;
			case 2:
				worker = new manager(newid, newname, newdid);
				break;
			case 3:
				worker = new boss(newid, newname, newdid);
				break;
			default:
				break;
			}
			m_emparray[ret] = worker;
			cout << "修改成功" << endl;
			save();	
		}
		else {
			cout << "修改失败，查无此人" << endl;
		}
	}
	system("pause");
	system("cls");
}
//查找职工
void workermanager:: find_emp() {
	if (m_FileIsEmpty) {
		cout << "文件不存在或者记录为空" << endl;
	}
	else {
		cout << "请输入查找方式："
			<< "1.按照编号查"
			<< "2.按照姓名查" << endl;
		int select = 0;
		cin >> select;
		if (select == 1) {
			//按照编号查
			cout << "请输入你想查的人的编号" << endl;
			int id = 0;
			cin >> id;
			int ret = isexist(id);
			if (ret == -1) {
				cout << "查无此人" << endl;
			}
			else {
				cout << "找到了" << endl;
				m_emparray[ret]->showinfo();
			}
		}
		else if (select == 2) {
			//按照姓名查
			string name=" ";
			cout << "请输入想查找的人的姓名:" << endl;
			cin >> name;
			bool flag = false;//为了防止else写在里面导致多输出失败
			for (int i = 0; i < m_empnum; i++) {
				if (m_emparray[i]->m_name == name) {
					cout << "查找成功" << endl;
					cout << "他的编号是：" << m_emparray[i]->m_id << endl;
					m_emparray[i]->showinfo();
					flag = true;
				}
			}
			if (flag == false) {
				cout << "查找失败" << endl;
			}
		}
		else {
			cout << "输入错误" << endl;
		}
	}
	system("pause");
	system("cls");
}
//按照职工编号排序
void workermanager:: sort_emp() {
	if (m_FileIsEmpty) {
		cout << "文件不存在或者记录为空" << endl;
		system("pause");
		system("cls");
	}
	else {
		cout << "请选择排序方式" << endl;
		cout << "1.按照职工编号进行升序" << endl;
		cout << "2.按照职工编号进行降序" << endl;
		int select = 0;
		cin >> select;
		for (int i = 0; i < m_empnum; i++) {//控制循环次数
			int minormax = i;
			for (int j = i + 1; j < m_empnum; j++) {//每轮子数组少一个元素
				if (select == 1) {
					if (m_emparray[minormax]->m_id > m_emparray[j]->m_id) {
						minormax = j;//升序
					}
				}
				else {
					if (m_emparray[minormax]->m_id < m_emparray[j]->m_id) {
						minormax = j;//降序
					}
				}
			}
			if (i != minormax) {
				worker* temp = m_emparray[i];
				m_emparray[i] = m_emparray[minormax];
				m_emparray[minormax] = temp;
			}
		}
		cout << "排序成功，排序结果为：" << endl;
		save();
		show_emp();
	}
}
//清空文件
void workermanager::clean_file() {
	cout << "确定清空吗" << endl;
	cout << "1.确定" << endl;
	cout << "2.返回" << endl;
	int select = 0;
	cin >> select;
	if (select == 1) {
		ofstream ofs(FILENAME, ios::trunc);
		ofs.close();
		if (m_emparray != NULL) {
			//删除堆区的每个职工对象
			for (int i = 0; i < m_empnum; i++) {
				delete m_emparray[i];
				m_emparray[i] = NULL;
			}
			//删除堆区的数组指针
			delete[] m_emparray;
			m_emparray = NULL;
			m_empnum = 0;
			m_FileIsEmpty = true;
		}
		cout << "清空成功" << endl;
	}
	system("pause");
	system("cls");
}
workermanager::~workermanager() {
	if (m_emparray != NULL) {
		for (int i = 0; i < m_empnum; i++) {
			if (m_emparray[i] != NULL) {
				delete m_emparray[i];
				m_emparray[i] = NULL;
			}
		}
		delete[]m_emparray;
		m_emparray = NULL;
	}
}