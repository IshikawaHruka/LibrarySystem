#include "Book.h"

//Book::Book()
//{
//    m_name = "milkfog";
//    m_author = "luozihao";
//    m_isbn = "114514";
//    m_id = "1919810";
//    m_publisher = "homopublisher";
//    m_state = false;
//    m_price = 5.20;
//}

Book::Book(string na, string au, string isbn, string id, string pu, bool state, double pri)
{
    m_name = na;
    m_author = au;
    m_isbn = isbn;
    m_id = id;
    m_publisher = pu;
    m_state = state;
    m_price = pri;
}

//void Book::showbook()
//{
//    cout << m_name << endl;
//    cout << m_author << endl;
//    cout << m_isbn << endl;
//    cout << m_id << endl;
//    cout << m_publisher << endl;
//    cout << m_state << endl;
//    cout << m_price << endl;
//}

void Book::setstate(bool newstate)
{
    m_state = newstate;
}

bool Book::getstate()
{
    return m_state;
}

void Book::setbookname(string name)
{
    m_name = name;
}

void Book::setauthor(string author)
{
    m_author = author;
}

void Book::setisbn(string isbn)
{
    m_isbn = isbn;
}

void Book::setpublisher(string publisher)
{
    m_publisher = publisher;
}

void Book::setprice(double price)
{
    m_price = price;
}

string Book::getauthor()
{
    return m_author;
}

string Book::getisbn()
{
    return m_isbn;
}

string Book::getid()
{
    return m_id;
}

string Book::getpublisher()
{
    return m_publisher;
}

double Book::getprice()
{
    return m_price;
}
string Book::getbookname()
{
    return m_name;
}
