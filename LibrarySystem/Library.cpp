#include<iostream>
#include"Student.h"
#include<string>
using namespace std;

//主菜单界面
void Menu()
{
    cout << "*********************" << endl;
    cout << "**** 1、添加书本 ****" << endl;
    cout << "**** 2、总览书本 ****" << endl;
    cout << "**** 3、搜索书本 ****" << endl;
    cout << "**** 4、借阅书本 ****" << endl;
    cout << "**** 5、归还书本 ****" << endl;
    cout << "** 6、查看已借书本 **" << endl;
    cout << "*** 0、退出图书馆 ***" << endl;
    cout << "*********************" << endl;
}
//添加书本
void Addbooks(vector<Book*>& Library)
{
    string name;
    cout << "请输入您要添加的书本的名称：" << endl;
    cin >> name;
    string author;
    cout << "请输入您要添加的书本的作者名：" << endl;
    cin >> author;
    string isbn;
    cout << "请输入您要添加的书本的ISBN编码：" << endl;
    cin >> isbn;
    string id;
    cout << "请输入您要添加的书本的编号：" << endl;
    cin >> id;
    string publisher;
    cout << "请输入您要添加的书本的出版社名称：" << endl;
    cin >> publisher;
    double price;
    cout << "请输入您要添加的书本的价格：" << endl;
    cin >> price;
    Book* newbook = new Book(name, author, isbn, id, publisher, true, price);
    Library.push_back(newbook);
    cout << "书本添加成功！" << endl;
    system("pause");
    system("cls");
}
//展示书本
void showbooks(const vector<Book*>& Library)
{
    if (Library.empty()) {
		cout << "当前图书馆没有书本，请先添加书本！" << endl;
    }
    for (auto book : Library) {
		cout << "书名：" << book->getbookname() << "，作者：" << book->getauthor() 
            << "，ISBN编码：" << book->getisbn() << "，编号：" << book->getid() << "，出版社："
            << book->getpublisher()<< "，价格：" << book->getprice() << "元" << ",当前" << (book ->getsate() == 1 ? "可借" :"不可借") <<endl;
    }
    system("pause");
    system("cls");
}
//按名字搜索书本
void namesearch(const vector<Book*>& Library)
{
    string name;
    cout << "请输入您要搜索的书名：" << endl;
    cin >> name;
    bool found = false;
    for (auto book : Library) {
        if (book->getbookname() == name) {
            cout << "书名：" << book->getbookname() << "，作者：" << book->getauthor() 
                << "，ISBN编码：" << book->getisbn() << "，编号：" << book->getid() 
                << "，出版社：" << book->getpublisher()<< "，价格：" << book->getprice() 
                << "元" << ",当前" << (book ->getsate() == 1 ? "可借" :"不可借") <<endl;
            found = true;
        }
    }
    if (!found) {
        cout << "未找到该书本，请检查输入是否正确。" << endl;
    }
}
//按ISBN编码搜索书本
void isbnsearch(const vector<Book*>& Library)
{
    string isbn;
    cout << "请输入您要搜索的ISBN编码：" << endl;
    cin >> isbn;
    bool found = false;
    for (auto book : Library) {
        if (book->getisbn() == isbn) {
            cout << "书名：" << book->getbookname() << "，作者：" << book->getauthor() 
                << "，ISBN编码：" << book->getisbn() << "，编号：" << book->getid() 
                << "，出版社：" << book->getpublisher()<< "，价格：" << book->getprice() 
                << "元" << ",当前" << (book ->getsate() == 1 ? "可借" :"不可借") <<endl;
            found = true;
        }
    }
    if (!found) {
        cout << "未找到该书本，请检查输入是否正确。" << endl;
    }
}
//按编号搜索书本
void idsearch(const vector<Book*>& Library)
{
    string id;
    cout << "请输入您要搜索的编号：" << endl;
    cin >> id;
    bool found = false;
    for (auto book : Library) {
        if (book->getid() == id) {
            cout << "书名：" << book->getbookname() << "，作者：" << book->getauthor() 
                << "，ISBN编码：" << book->getisbn() << "，编号：" << book->getid() 
                << "，出版社：" << book->getpublisher()<< "，价格：" << book->getprice() 
                << "元" << ",当前" << (book ->getsate() == 1 ? "可借" :"不可借") <<endl;
            found = true;
        }
    }
    if (!found) {
        cout << "未找到该书本，请检查输入是否正确。" << endl;
    }
}
//搜索书本主界面
void search(const vector<Book*>& Library)
{
    if(Library.empty()){
        cout << "当前图书馆没有书本，请先添加书本！" << endl;
	}
    else {
        cout << "请输入号码来选择您要选择的搜索方式。" << endl;
		cout << "1、按书名搜索" << endl;
        cout << "2、按ISBN编码搜索" << endl;
        cout << "3、按编号搜索" << endl;
        int select = 0;
        cin >> select;
        switch (select) {
        case 1:
            namesearch(Library);
            break;
        case 2:
            isbnsearch(Library);
            break;
        case 3:
            idsearch(Library);
            break;
        default:
            cout << "无效的选择，请重新输入。" << endl;
            break;
        }
    }
    system("pause");
    system("cls");
}
//借阅书本
void borrowbooks(vector<Book*>& Libarry, vector<Student*>& students)
{
    if (Libarry.empty()) {
        cout << "当前图书馆没有书本，请先添加书本！" << endl;
    }
    else {
        string sname;
		cout << "请输入您的姓名：" << endl;
		cin >> sname;
        string stuid;
		cout << "请输入您的学号：" << endl;
		cin >> stuid;
		string sdep;
		cout << "请输入您的院系：" << endl;
		cin >> sdep;
		Student* student = new Student(sname, stuid, sdep, 0);
        students.push_back(student);
		string name;
        cout << "请输入您要借阅的书名：" << endl;
        cin >> name;
        bool found = false;
        for (auto book : Libarry) {
            if (book->getbookname() == name) {
					student->borrow(book);
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "未找到该书本，请检查输入是否正确。" << endl;
        }
    }
    system("pause");
	system("cls");
}
int main()
{
    int ins = 0;
    vector<Book*>library;
    vector<Student*>students;
    while (true) {
        Menu();
        cout << "请输入数字选择功能。" << endl;
        cin >> ins;
        switch (ins) {
        case 1:
            Addbooks(library);
            break;
        case 2:
            showbooks(library);
            break;
        case 3:
            search(library);
            break;
        case 4:
            borrowbooks(library, students);
            break;
        }
    }
    for (auto book : library) {
        delete book;
    }
    library.clear();
    for (auto student : students) {
        return 0;
    }
}