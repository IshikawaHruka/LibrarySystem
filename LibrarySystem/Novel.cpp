#include "Novel.h"

Novel::Novel(const string& name, const string& author, const string& isbn, const string& id,
    const string& publisher, bool state, double price, const string& kind)
    : Book(name, author, isbn, id, publisher, state, price), m_kind(kind)
{
}

void Novel::showbook()
{
    cout << "【小说】书名：" << m_name << "，作者：" << m_author
        << "，ISBN编码：" << m_isbn << "，编号：" << m_id
        << "，出版社：" << m_publisher << "，价格：" << m_price
        << "元，当前" << (m_state ? "可借" : "不可借")
        << "，小说类型：" << m_kind << endl;
}

char Novel::gettype() const 
{
    return 'N';
}
string Novel::getextra() const 
{
    return m_kind;
}

void Novel::setextra(const string& extra)
{
    m_kind = extra;
}

void Novel::writetofile(ofstream& out)
{
    out << 'N' << " " << quoted(m_kind) << " " << quoted(m_name) << " "
        << quoted(m_author) << " " << quoted(m_isbn) << " "
        << quoted(m_id) << " " << quoted(m_publisher) << " "
		<< m_state << " " << m_price << endl;
}
