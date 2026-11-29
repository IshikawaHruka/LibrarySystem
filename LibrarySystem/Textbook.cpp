#include "Textbook.h"

Textbook::Textbook(const string& name, const string& author, const string& isbn, const string& id,
    const string& publisher, bool state, double price, const string& subject)
    : Book(name, author, isbn, id, publisher, state, price), m_subject(subject)
{
}

void Textbook::showbook()
{
    cout << "【教材】书名：" << m_name << "，作者：" << m_author
        << "，ISBN编码：" << m_isbn << "，编号：" << m_id
        << "，出版社：" << m_publisher << "，价格：" << m_price
        << "元，当前" << (m_state ? "可借" : "不可借")
        << "，学科：" << m_subject << endl;
}

char Textbook::gettype() const 
{
    return 'T';
}
string Textbook::getextra() const 
{
    return m_subject;
}

void Textbook::setextra(const string& extra)
{
    m_subject = extra;
}

void Textbook::writetofile(ofstream& out)
{
    out <<'T'<<""<<quoted(m_subject) << " " << quoted(m_name) << " "
        << quoted(m_author) << " " << quoted(m_isbn) << " "
		<< quoted(m_id) << " " << quoted(m_publisher) << " "
		<< m_state << " " << m_price << endl;
}
