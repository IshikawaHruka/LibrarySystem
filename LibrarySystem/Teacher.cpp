#include "Teacher.h"

Teacher::Teacher(string name, string id, string department) : Person(name, id, department)
{
	m_workid = id;
}

//void Teacher::borrowbook(Book* bookname)
//{
//    if (bookname->getsate() == false) {
//        cout << "这本书已被借阅，请换一本书借阅。" << endl;
//        return;
//    }
//    else {
//        borrowbooks.push_back(bookname);
//        cout << " 您已成功借阅《" << bookname->getbookname() << "》。\n";
//        bookname->setstae(false);
//        return;
//    }
//}
//
//void Teacher::returnbook(Book* bookname)
//{
//    for (auto book = borrowbooks.begin(); book != borrowbooks.end(); book++) {
//        if (*book == bookname) {
//            bookname->setstae(true);
//            borrowbooks.erase(book);
//            cout << "书本归还成功！" << endl;
//            return;
//        }
//	}
//}

string Teacher::getid()
{
    return m_workid;
}

//【新增】返回身份名称，供“查看人员信息”区分学生与教师
string Teacher::getrole() const
{
    return "教师";
}

int Teacher::getMAX()
{
    return m_MAX;
}

void Teacher::writetofile(ofstream& out)
{
    const vector<Book*>& borrowed = getborrowedbooks();
    out << 'T' << ' ' << quoted(getname()) << ' ' << quoted(getid()) << ' '
        << quoted(getdepartment()) << ' ' << borrowed.size();
    for (Book* book : borrowed) {
        //【修正】这里原来写的是 getbookname()，而 LoadData 是按图书编号(bookId)恢复借阅关系的，
        //导致教师借的书重启后无法恢复；改为与 Student 一致的 getid()。
        out << ' ' << quoted(book->getid());
    }
	out << endl;
}

