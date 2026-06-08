#include"employee.h"
employee::employee(int id,string n,int did) {
	m_id = id;
	m_name = n;
	m_deptid = did;
}
 void employee:: showinfo() {
	 cout << "职工编号:" << m_id << endl;
	 cout << "\t职工姓名" <<m_name << endl;
	 cout << "\t岗位" << getdeptname() << endl;
	 cout << "\t岗位职责" << "完成经理交给的任务" << endl;
}
 string employee:: getdeptname() {
	 return "员工";
}
