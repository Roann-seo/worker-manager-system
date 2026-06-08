#pragma once
#include<iostream>
using namespace std;
#include <string>
class worker {
public:
	//Ö°¹¤±àºÅ
	int m_id;
	string m_name;
	int m_deptid;
	worker(){}
	virtual void showinfo() = 0;
	virtual string getdeptname() = 0;

};
