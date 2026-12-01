#include "Student.h"
#include "Teacher.h"

//Student::Student()
//{
//    m_name = "zhangsan";
//    m_stuid = "512025XXXX";
//    m_depatment = "computerscience";
//}

Student::Student(string name, string id, string department) :Person(name, id, department)
{
    m_stuid = id;
}

//void Student::borrowbook(Book* bookname)
//{
//    if (bookname->getsate() == false) {
//        cout << "这本书已被借阅，请换一本书借阅。" << endl;
//        return;
//    }
//    else {
//        borrowbooks.push_back(bookname);
//        cout << " 您已成功借阅《" << bookname->getbookname() << "》。\n";
//		bookname->setstae(false);
//        return;
//    }
//}
//
//void Student::returnbook(Book* bookname)
//{
//    for (auto book = borrowbooks.begin(); book != borrowbooks.end(); book++) {
//        if (*book == bookname) {
//            bookname->setstae(true);
//            borrowbooks.erase(book);
//            cout << "书本归还成功！" << endl;
//            return;
//        } 
//    }
//}



string Student::getid()
{
    return m_stuid;
}

//【新增】返回身份名称，供“查看人员信息”区分学生与教师
string Student::getrole() const
{
    return "学生";
}


int Student::getMAX()
{
    return m_MAX;
}

void Student::writetofile(ofstream& out)
{
    const vector<Book*>& borrowed = getborrowedbooks();
    out << 'S' << ' ' << quoted(getname()) << ' ' << quoted(getid()) << ' '
        << quoted(getdepartment()) << ' ' << borrowed.size();
    for (Book* book : borrowed) {
        out << ' ' << quoted(book->getid());
    }
    out << endl;
}
