#include"manager.h"
manager::manager(int id, string name, int did) {
	m_id = id;
	m_name = name;
	m_deptid = did;
}
void manager::showinfo() {
	cout << "职工编号:" << m_id << endl;
	cout << "\t职工姓名" << m_name << endl;
	cout << "\t岗位" << getdeptname() << endl;
	cout << "\t岗位职责" << "完成老板交给的任务,并且下发任务给普通员工" << endl;
 }
string manager::getdeptname() {
	return string("经理");
 }