#pragma once
// 【适配新增】防止 Person.h 与各图书派生类重复包含本文件导致 Book 重定义。
#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;

class Book {
protected:
    string m_name;//书名
    string m_author;//作者
    string m_isbn;//ISBN编码
    string m_id;//编号
    string m_publisher;//出版社
	bool m_state;//ture表示可借，false表示不可借
    double m_price;//价格/罚金
public:
    //Book();
    virtual ~Book() {};
    Book(string na, string au, string isbn, string id, string pu, bool state, double pri);
    //Book(string na, string au, string isbn, string id, string pu, double pri):m_name(na),m_author(au),m_isbn(isbn),
    //    m_id(id),m_publisher(pu),m_state(true),m_price(pri){ }
    virtual void showbook() = 0;
    //供存档模块识别派生类，并保存各类图书专有信息。
    virtual char gettype() const = 0;
    virtual string getextra() const = 0;
    void setstate(bool newstate);
    void setbookname(string name);
    void setauthor(string author);
	void setisbn(string isbn);
	void setpublisher(string publisher);
	void setprice(double price);
	// 小说、教材和杂志分别用此接口修改各自的专有信息。
	virtual void setextra(const string& extra) = 0;
    string getbookname();
	string getauthor();
    string getisbn();
    string getid();
    string getpublisher();
    double getprice();
    bool getstate();
	virtual void writetofile(ofstream& out) = 0;
};
