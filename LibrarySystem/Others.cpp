#include "Others.h"

Others::Others(const string& name, const string& author, const string& isbn, const string& id,
    const string& publisher, bool state, double price)
    : Book(name, author, isbn, id, publisher, state, price)
{
}

void Others::showbook()
{
    cout << "【普通书籍】书名：" << m_name << "，作者：" << m_author
        << "，ISBN编码：" << m_isbn << "，编号：" << m_id
        << "，出版社：" << m_publisher << "，价格：" << m_price
        << "元，当前" << (m_state ? "可借" : "不可借") << endl;
}

char Others::gettype() const
{
    return 'O';
}

string Others::getextra() const
{
    return "";
}

void Others::setextra(const string&)
{
    // 普通书籍没有可修改的额外字段。
}

void Others::writetofile(ofstream& out)
{
    out << 'O' << " " << quoted("") << " " << quoted(m_name) << " "
        << quoted(m_author) << " " << quoted(m_isbn) << " "
        << quoted(m_id) << " " << quoted(m_publisher) << " "
		<< m_state << " " << m_price << endl;
}
