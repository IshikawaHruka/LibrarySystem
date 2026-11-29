#include "Magazine.h"

Magazine::Magazine(const string& name, const string& author, const string& isbn, const string& id,
    const string& publisher, bool state, double price, const string& time)
    : Book(name, author, isbn, id, publisher, state, price), m_time(time)
{
}

void Magazine::showbook()
{
    cout << "【杂志】书名：" << m_name << "，作者：" << m_author
        << "，ISBN编码：" << m_isbn << "，编号：" << m_id
        << "，出版社：" << m_publisher << "，价格：" << m_price
        << "元，当前" << (m_state ? "可借" : "不可借")
        << "，期刊时间：" << m_time << endl;
}

char Magazine::gettype() const 
{
    return 'M';
}
string Magazine::getextra() const 
{
    return m_time;
}

void Magazine::setextra(const string& extra)
{
    m_time = extra;
}

void Magazine::writetofile(ofstream& out)
{
    out << 'M' << " " << quoted(m_time) << " " << quoted(m_name) << " "
        << quoted(m_author) << " " << quoted(m_isbn) << " "
        << quoted(m_id) << " " << quoted(m_publisher) << " "
        << m_state << " " << m_price << endl;
}
