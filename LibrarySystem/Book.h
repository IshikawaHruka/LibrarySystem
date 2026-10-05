#include<iostream>
#include<string>
using namespace std;

class Book {
private:
    string m_name;
    string m_author;
    string m_isbn;
    string m_id;
    string m_publisher;
	bool m_state;//ture表示可借，false表示不可借
    double m_price;
public:
    //Book();
    Book(string na, string au, string isbn, string id, string pu, bool state, double pri);
    //Book(string na, string au, string isbn, string id, string pu, double pri):m_name(na),m_author(au),m_isbn(isbn),
    //    m_id(id),m_publisher(pu),m_state(true),m_price(pri){ }
    void showbook();
    void setstae(bool newstate);
    void setbookname(string name);
    string getbookname();
    void setauthor(string author);
	string getauthor();
    string getisbn();
    string getid();
    string getpublisher();
    double getprice();
    bool getsate();
};
