#include"boss.h"
boss::boss(int id, string name, int did) {
	m_id = id;
	m_name = name;
	m_deptid = did;
}
void boss::showinfo() {
	cout << "职工编号:" << m_id << endl;
	cout << "\t职工姓名" << m_name << endl;
	cout << "\t岗位" << getdeptname() << endl;
	cout << "\t岗位职责" << "管理公司所有事务" << endl;
}
string boss::getdeptname() {
	return string("总裁");
}