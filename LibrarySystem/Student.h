#pragma once
#include"Person.h"

class Student:public Person 
{
private:
	static const int m_MAX = 3;//最大借阅书本数量
	string m_stuid;//学生学号
public:
	Student(string name, string id, string department);
	//void borrowbook(Book* bookname)override;
	//void returnbook(Book* bookname)override;
	string getid()override;
	//【新增】实现基类纯虚函数，返回“学生”
	string getrole() const override;
	int getMAX()override;
	void writetofile(ofstream& out)override;
};
