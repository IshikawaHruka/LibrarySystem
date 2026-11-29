#include"Person.h"

#pragma once
class Teacher:public Person
{
private:
	static const int m_MAX = 5;//最大借阅书本数量
	string m_workid;//教师工号
public:
	Teacher(string name, string id, string department);
	//void borrowbook(Book* bookname)override;
	//void returnbook(Book* bookname)override;
	string getid()override;
	int getMAX()override;
	void writetofile(ofstream& out) override;
};

