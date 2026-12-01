#include<string>
#include<iostream>
#include"Book.h"
#include<vector>
#include<fstream>
#include<iomanip>
#pragma once

using namespace std;

//基类（父类）Person，包含姓名、识别身份的编码、院系等基本信息
class Person
{
private:
	string m_name;
	string m_department;
public:
	Person(string name, string id, string department);
	//提供读者基本信息，供文件保存时写入。
	string getname() const;
	string getdepartment() const;
	int getborrownum();
	//获取借阅关系；图书对象仍由图书馆统一管理。
	const vector<Book*>& getborrowedbooks() const;
	//读档时恢复借阅关系，不重复执行正常借书提示。
	void restoreborrowedbook(Book* book);
	void showbooks();
	bool ifborrowbooks(string bookname);
	virtual string getid() = 0;//虚数函数，获取学号或工号
	//【新增】返回身份名称（“学生”/“教师”），供“查看人员信息”功能显示身份
	virtual string getrole() const = 0;
	virtual int getMAX() = 0;
	virtual ~Person() {};//虚析构函数，确保派生类对象被正常销毁
	void borrowbook(Book* bookname);//借书
	void returnbook(Book* bookname);//还书
	virtual void writetofile(ofstream& out) = 0;//写入文件
protected:
	vector<Book*> borrowbooks;//已借阅书本
};

