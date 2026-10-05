#include "Student.h"

//Student::Student()
//{
//    m_name = "zhangsan";
//    m_stuid = "512025XXXX";
//    m_depatment = "computerscience";
//}

Student::Student(string na, string id, string dep, int num)
{
    m_name = na;
    m_stuid = id;
    m_depatment = dep;
}

void Student::borrow(Book* bookname)
{
    if (borrowbooks.size() == m_MAX) {
        cout << "您借的书已达上限，请先归还书本。" << endl;
        return;
    }
    if (bookname->getsate() == false) {
        cout << "这本书已被借阅，请换一本书借阅。" << endl;
        return;
    }
    else {
        borrowbooks.push_back(bookname);
        cout << " 您已成功借阅《" << bookname->getbookname() << "》。\n";
		bookname->setstae(false);
        return;
    }
}

void Student::Return(Book* bookname)
{
    for (auto book = borrowbooks.begin(); book != borrowbooks.end(); book++) {
        if (*book == bookname) {
            bookname->setstae(true);
            borrowbooks.erase(book);
            cout << "书本归还成功！" << endl;
            return;
        }
        cout << "书本归还失败！您并没有借阅这本书。" << endl;
    }
}

void Student::showbooks()
{
    cout << m_name << "当前借阅：";
    if (borrowbooks.empty()) {
        cout << "无" << endl;
        return;
    }
    for (auto books : borrowbooks) {
        cout << books->getbookname() << " ";
    }
    cout << endl;
}
