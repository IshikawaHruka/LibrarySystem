#include<iostream>
#include<windows.h>
#include"Student.h"
#include"Person.h"
#include"Teacher.h"
#include"Novel.h"
#include"Textbook.h"
#include"Magazine.h"
#include"Others.h"
#include<string>
#include<fstream>//ifstream/ofstream 文件流
#include<iomanip>//quoted，支持含空格的文本字段
#include<map>//按图书编号恢复借阅关系，映射表
using namespace std;

//【修改】数据文件的位置改成“跟 exe 放在一起”，不再依赖当前工作目录。
//        原来的写法是：const char* const DATA_FILE = "library_data.txt";
//        （相对路径指向“当前工作目录”，在 VS 里按 F5 和在资源管理器里双击 exe，
//          这个目录并不一样，常出现“明明存过数据、再启动却是空库”的情况）
//        现在用 GetModuleFileNameA 取到 exe 自己的完整路径，把数据文件定位到它旁边，
//        这样无论从哪里启动，读写的都是同一个 library_data.txt。
static string ResolveDataFile()
{
    char exePath[MAX_PATH] = { 0 };
    //取到本程序 exe 的完整路径，例如 ...\x64\Debug\LibrarySystem.exe
    if (GetModuleFileNameA(NULL, exePath, MAX_PATH) > 0) {
        string path(exePath);
        size_t pos = path.find_last_of("\\/");//砍掉文件名，只保留所在目录
        if (pos != string::npos) {
            return path.substr(0, pos + 1) + "library_data.txt";
        }
    }
    return "library_data.txt";//万一取不到 exe 路径，就退回原来的相对路径写法
}

//程序结束时，将图书、读者及借阅关系写入文件。
bool SaveData(const vector<Book*>& library, const vector<Person*>& users)
{
    ofstream out(ResolveDataFile().c_str());//【修改】写到 exe 同目录的 library_data.txt
    if (!out) {
        cout << "无法打开数据文件，保存失败!" << endl;
        return false;
    }

    out << library.size() << endl;
    for (Book* book : library) {
		book->writetofile(out);
        //用quoted给字符串加上双引号并处理特殊字符，方便不会因为空格导致Load函数读取错误
    }

    out << users.size() << endl;
    for (Person* user : users) {
        user->writetofile(out);
    }
    return true;
}

//程序启动时读取上一次保存的数据；文件不存在时以空系统启动。
bool LoadData(vector<Book*>& library, vector<Person*>& users)
{
    ifstream in(ResolveDataFile().c_str());//【修改】从 exe 同目录的 library_data.txt 读
    if (!in) {
        return false;
    }

    size_t bookCount = 0;
    if (!(in >> bookCount)) {
        cout << "数据文件格式错误!" << endl;
        return false;
    }

    map<string, Book*> booksById;//映射，查找表,键值对
    for (size_t i = 0; i < bookCount; ++i) {
        char type;
        string extra, name, author, isbn, id, publisher;
        bool state;
        double price;
        //新记录首列为 N/T/M/O，分别对应小说、教材、杂志和普通书籍。
            if (!(in >>type >> quoted(extra) >> quoted(name) >> quoted(author) >> quoted(isbn) >> quoted(id)
                >> quoted(publisher) >> state >> price)) {
                cout << "数据文件中的图书记录不完整!" << endl;
                return false;
             //读取失败则报错
            }
        Book* book = nullptr;
        if (type == 'N') {
            book = new Novel(name, author, isbn, id, publisher, state, price, extra);
        }
        else if (type == 'T') {
            book = new Textbook(name, author, isbn, id, publisher, state, price, extra);
        }
        else if (type == 'M') {
            book = new Magazine(name, author, isbn, id, publisher, state, price, extra);
        }
        else if (type == 'O') {
            book = new Others(name, author, isbn, id, publisher, state, price);
        }
        else {
            cout << "数据文件中的图书类型无效!" << endl;
            return false;
        }
        library.push_back(book);
        booksById[id] = book;
        //书本和编号一一对应
    }

    size_t userCount = 0;
    if (!(in >> userCount)) {
        cout << "数据文件中的读者记录不完整!" << endl;
        return false;
    }
    for (size_t i = 0; i < userCount; ++i) {
        char identity;
        string name, id, department;
        size_t borrowedCount;
        if (!(in >> identity >> quoted(name) >> quoted(id) >> quoted(department) >> borrowedCount)) {
            cout << "数据文件中的读者记录不完整!" << endl;
            return false;
        }
        Person* user = nullptr;
        if (identity == 'S') {
            user = new Student(name, id, department);
        }
        else if(identity == 'T') {
            user = new Teacher(name, id, department);
        }
        users.push_back(user);
        for (size_t j = 0; j < borrowedCount; ++j) {
            string bookId;
            if (!(in >> quoted(bookId))) {
                cout << "数据文件中的借阅记录不完整!" << endl;
                return false;
            }
            map<string, Book*>::iterator book = booksById.find(bookId);
            //从键值对里找对应的书本ID
            if (book != booksById.end()) {
                user->restoreborrowedbook(book->second);
                book->second->setstate(false);
                //在查找表里查找对应编号的书本
            }
        }
    }
    return true;
}

//主菜单界面
void Menu()
{
    cout << "*********************" << endl;
    cout << "**** 1、添加书本 ****" << endl;
    cout << "**** 2、总览书本 ****" << endl;
    cout << "**** 3、搜索书本 ****" << endl;
    cout << "**** 4、修改书本 ****" << endl;
    cout << "**** 5、删除书本 ****" << endl;
    cout << "**** 6、借阅书本 ****" << endl;
    cout << "**** 7、归还书本 ****" << endl;
    cout << "** 8、查看已借书本 **" << endl;
    cout << "**** 9、录入信息 ****" << endl;
    cout << "*** 10、查看人员 ****" << endl;
    cout << "*** 11、删除人员 ****" << endl;
    cout << "*** 0、退出图书馆 ***" << endl;
    cout << "*********************" << endl;
}
//添加书本
void Addbooks(vector<Book*>& Library)
{
    string name, author, isbn, id, publisher, kind, subject;
    double price;
    int type;
    cout << "请输入书本类型:" << endl;
    cout << "1、小说" << endl;
    cout << "2、教材" << endl;
    cout << "3、杂志" << endl;
    cout << "4、其它" << endl;
    cin >> type;
    cout << "请输入书名：" << endl;
    cin >> name;
    cout << "请输入作者：" << endl;
    cin >> author;
    cout << "请输入ISBN编码：" << endl;
    cin >> isbn;
    cout << "请输入编号：" << endl;
    cin >> id;
    cout << "请输入出版社：" << endl;
    cin >> publisher;
    cout << "请输入价格：" << endl;
    cin >> price;
    Book* newbook = nullptr;
    if (type == 1) {
        cout << "请输入小说类型：" << endl;
        cin >> kind;
        newbook= new Novel(name, author, isbn, id, publisher, true, price, kind);
        Library.push_back(newbook);
        cout << "小说《" << name << "》已成功添加。" << endl;
    }
    else if (type == 2) {
        cout << "请输入学科：" << endl;
        cin >> subject;
        newbook = new Textbook(name, author, isbn, id, publisher, true, price, subject);
        Library.push_back(newbook);
        cout << "教材《" << name << "》已成功添加。" << endl;
    }
    else if (type == 3) {
        cout << "请输入期刊时间：" << endl;
        string time;
        cin >> time;
        newbook = new Magazine(name, author, isbn, id, publisher, true, price, time);
        Library.push_back(newbook);
		cout << "杂志《" << name << "》已成功添加。" << endl;
    }
    else if (type == 4) {
        newbook = new Others(name, author, isbn, id, publisher, true, price);
        Library.push_back(newbook);
		cout << "书本《" << name << "》已成功添加。" << endl;
    }
    else {
        cout << "无效的书本类型，请重新输入。" << endl;
        return;
	}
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
        book->showbook();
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
            book->showbook();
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
            book->showbook();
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
            book->showbook();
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
//修改书本
void modifybooks(vector<Book*>& Library) 
{
    if (Library.empty()) {
        cout << "当前图书馆没有书本，请先添加书本！" << endl;
    }
    else {
        string id;
        cout << "请输入您要修改的书本编号：" << endl;
        cin >> id;
        bool found = false;
        for (auto book : Library) {
            if (book->getid() == id) {
                found = true;
                cout << "请选择您要修改的内容：" << endl;
				cout << "1、书名" << endl;
                cout << "2、作者" << endl;
                cout << "3、ISBN编码" << endl;
                cout << "4、出版社" << endl;
                cout << "5、价格" << endl;
                switch (book->gettype()) {
                case 'N':
                    cout << "6、小说类型" << endl;
                    break;
                case 'T':
                    cout << "6、学科" << endl;
                    break;
                case 'M':
                    cout << "6、期刊时间" << endl;
                    break;
                case 'O':
                    break;
                }
                int select = 0;
                cin >> select;
                string text;
                double price = 0;
                switch (select) {
                case 1:
                    cout << "请输入新的书名：" << endl;
                    cin >> text;
                    book->setbookname(text);
                    break;
                case 2:
                    cout << "请输入新的作者：" << endl;
                    cin >> text;
                    book->setauthor(text);
                    break;
                case 3:
                    cout << "请输入新的ISBN编码：" << endl;
                    cin >> text;
                    book->setisbn(text);
                    break;
                case 4:
                    cout << "请输入新的出版社：" << endl;
                    cin >> text;
                    book->setpublisher(text);
                    break;
                case 5:
                    cout << "请输入新的价格：" << endl;
                    cin >> price;
                    if (price < 0) {
                        cout << "价格不能为负数，修改失败。" << endl;
                        break;
                    }
                    book->setprice(price);
                    break;
                case 6:
                    if (book->gettype() == 'N') {
                        cout << "请输入新的小说类型：" << endl;
                    }
                    else if (book->gettype() == 'T') {
                        cout << "请输入新的学科：" << endl;
                    }
                    else if (book->gettype() == 'M') {
                        cout << "请输入新的期刊时间：" << endl;
                    }
                    else {
                        cout << "请输入有效选择！" << endl;
                        break;
                    }
                    cin >> text;
                    book->setextra(text);
                    break;
                default:
                    cout << "无效的选择，修改失败。" << endl;
                    break;
                }
                const bool isOrdinaryExtra = select == 6 && book->gettype() == 'O';
                if (select >= 1 && select <= 6 && !(select == 5 && price < 0) && !isOrdinaryExtra) {
                    cout << "书本信息修改成功。" << endl;
                }
                break;
            }
        }
        if (!found) {
            cout << "未找到该书本，请检查编号是否正确。" << endl;
        }
    }
    system("pause");
    system("cls");
}

//删除书本，已被借出的图书不可删除
void delbook(vector<Book*>& Library)
{
    if (Library.empty()) {
        cout << "当前图书馆没有书本，请先添加书本！" << endl;
    }
    else {
        string id;
        cout << "请输入您要删除的书本编号：" << endl;
        cin >> id;
        bool found = false;
        for (auto book = Library.begin(); book != Library.end(); ++book) 
        {
			//不能用auto遍历，因为要修改容器，auto无法使用push_back和erase
            if ((*book)->getid() == id) {
				//传的指针，需要解引用两次，先解引用迭代器，再解引用指针
                found = true;
                if (!(*book)->getstate()) {
                    cout << "该书正在借阅中，无法删除。" << endl;
                }
                else {
                    delete* book;
                    Library.erase(book);
                    cout << "书本删除成功。" << endl;
                }
                break;
            }
        }
        if (!found) {
            cout << "未找到该书本，请检查编号是否正确。" << endl;
        }
    }
    system("pause");
    system("cls");
}
//借阅书本
void borrowbooks(vector<Book*>& Libarry, vector<Person*>& users)
{
    if (Libarry.empty()) {
        cout << "当前图书馆没有书本，请先添加书本！" << endl;
    }
    else {
        Person* existingUsers = nullptr;
        string id;
        cout << "请输入您的学号/工号：" << endl;
        cin >> id;
        for (auto user : users) {
            if (user->getid() == id) {
                existingUsers = user;
                break;
            }
        }
        //先确认读者存在，避免随后调用空指针。
        if (existingUsers == nullptr) {
            cout << "未找到该借阅者，请先录入读者信息。" << endl;
            system("pause");
            system("cls");
            return;
        }
        if (existingUsers->getborrownum() >= existingUsers->getMAX()) {
            cout << "已达到最大借阅数量，无法再借阅图书。" << endl;
            system("pause");
            system("cls");
            return;
        }
        string bookname;
        cout << "请输入您要借阅的书名：" << endl;
        cin >> bookname;
        bool found = false;
        for (auto book : Libarry) {
            if (book->getbookname() == bookname) {
                existingUsers->borrowbook(book);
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
//归还书本
void returnbooks(vector<Book*>& Libarry, vector<Person*>& users) {
    if (Libarry.empty()) {
        cout << "当前图书馆没有书本，请先添加书本！" << endl;
    }
    else {
        string id;
        cout << "请输入您的学号/工号：" << endl;
        cin >> id;
       Person* existingUsers = nullptr;
        for (auto user : users) {
            if (user->getid() == id) {
                existingUsers = user;
                break;
            }
        }
        if (existingUsers == nullptr) {
            cout << "未找到该借阅者，请先录入信息。" << endl;
            system("pause");
            system("cls");
            return;
        }
        string name;
        cout << "请输入您要归还的书名：" << endl;
        cin >> name;
        bool found = false;
        for (auto book : Libarry) {
            if (book->getbookname() == name) {
				bool ifhave = existingUsers->ifborrowbooks(name);
                if(!ifhave){
                    cout << "您未借阅该书本，无法归还。" << endl;
                    found = true;
                    break;
				}
                else if (ifhave) {
                    existingUsers->returnbook(book);
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            cout << "图书馆中未找到该书本，请先录入信息。" << endl;
        }
    }
    system("pause");
	system("cls");
}
//查看已借书本
void showborrow(const vector<Person*>& users) {
    string id;
    cout << "请输入您的学号/工号：" << endl;
    cin >> id;
    Person* existingUsers = nullptr;
    for (auto user : users) {
        if (user->getid() == id) {
            existingUsers = user;
            break;
        }
    }
    if (existingUsers == nullptr) {
        cout << "未找到该借阅者，请检查输入是否正确。" << endl;
        system("pause");
        system("cls");
        return;
    }
    existingUsers->showbooks();
    system("pause");
	system("cls");
}
//录入信息
void inputdata(vector<Person*>& users) {
    cout << "请选择您的身份：" << endl;
    cout << "1、学生" << endl;
    cout << "2、教师" << endl;
    int identity = 0;
    cin >> identity;
    cout << "请输入您的姓名：" << endl;
    string name;
    cin >> name;
    cout << "请输入您的学号/工号：" << endl;
    string id;
    cin >> id;
    //学号/工号唯一：重复录入会让借阅、删除时分不清是哪个人，所以先查重
    for (auto user : users) {
        if (user->getid() == id) {
            cout << "该学号/工号已存在，请勿重复录入。" << endl;
            system("pause");
            system("cls");
            return;
        }
    }
    cout << "请输入您的院系：" << endl;
    string department;
    cin >> department;
	Person* newUser = nullptr;
    switch (identity) {
    case 1:
        newUser = new Student(name, id, department);
        break;
    case 2:
        newUser = new Teacher(name, id, department);
        break;
    default:
        cout << "请选择正确的身份！" << endl;
        break;
    }
    if (newUser != nullptr) {
        users.push_back(newUser);
        cout << "用户信息录入成功。" << endl;
    }
    system("pause");
    system("cls");
}

//查看已录入人员信息：按录入顺序列出全部读者（学生/教师）
void showusers(const vector<Person*>& users)
{
    if (users.empty()) {
        cout << "当前还没有录入任何人员信息，请先使用“9、录入信息”添加读者。" << endl;
    }
    else {
        cout << "当前共有 " << users.size() << " 位已录入人员：" << endl;
        cout << "---------------------------------------------------------------" << endl;
        cout << "序号\t身份\t姓名\t学号/工号\t院系\t已借/上限" << endl;
        for (size_t i = 0; i < users.size(); ++i) {
            Person* user = users[i];
            //getrole()、getid()、getMAX() 都是虚函数，运行时会自动调用学生或教师各自的版本
            cout << i + 1 << '\t'
                << user->getrole() << '\t'
                << user->getname() << '\t'
                << user->getid() << '\t'
                << user->getdepartment() << '\t'
                << user->getborrownum() << '/' << user->getMAX() << endl;
        }
        cout << "---------------------------------------------------------------" << endl;
        cout << "提示：如需查看某位读者具体借了哪些书，请使用“8、查看已借书本”。" << endl;
    }
    system("pause");
    system("cls");
}

//删除已录入人员：仍有未归还图书的读者不允许删除，避免借阅记录错乱
void deluser(vector<Person*>& users)
{
    if (users.empty()) {
        cout << "当前还没有录入任何人员信息，无法删除。" << endl;
    }
    else {
        cout << "请输入要删除的读者的学号/工号：" << endl;
        string id;
        cin >> id;
        bool found = false;
        //必须用迭代器遍历：erase 会让被删元素之后的迭代器失效，range-for 中无法安全删除
        for (auto user = users.begin(); user != users.end(); ++user) {
            if ((*user)->getid() == id) {
                found = true;
                //先检查借阅情况：还有书没还就不能删，否则书会永远处于“已借出”状态
                if ((*user)->getborrownum() > 0) {
                    cout << "该读者还有 " << (*user)->getborrownum()
                        << " 本图书未归还，请先归还后再删除。" << endl;
                    break;
                }
                //删除前二次确认，防止误操作
                cout << "确认删除读者“" << (*user)->getname() << "”（学号/工号："
                    << (*user)->getid() << "）吗？" << endl;
                cout << "输入 1 确认删除，输入其它数字取消：" << endl;
                int confirm = 0;
                cin >> confirm;
                if (confirm != 1) {
                    cout << "已取消删除。" << endl;
                    break;
                }
                delete* user;      //先释放堆上的对象，避免内存泄漏
                users.erase(user); //再从容器中移除，避免留下悬空指针
                cout << "人员删除成功。" << endl;
                break;
            }
        }
        if (!found) {
            cout << "未找到该人员，请检查学号/工号是否正确。" << endl;
        }
    }
    system("pause");
    system("cls");
}
int main()
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
    int ins = 0;
    vector<Book*>library;
    vector<Person*>users;
    //启动时自动恢复上一次正常退出时保存的数据。
    if (LoadData(library, users)) {
        cout << "已加载上一次保存的数据：" << library.size() << " 本图书，"<< users.size() << " 位读者。" << endl;
    }
    while (true) {
        Menu();
        cout << "请输入数字选择功能。" << endl;
        cin >> ins;
        if(ins == 0){
            //用户选择退出时先保存本次运行期间的所有更改。
            SaveData(library, users);
            cout << "感谢使用图书馆管理系统，再见！" << endl;
            break;
		}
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
            modifybooks(library);
            break;
        case 5:
            delbook(library);
            break;
        case 6:
            borrowbooks(library, users);
            break;
        case 7:
			returnbooks(library, users);
            break;
        case 8:
            showborrow(users);
            break;
        case 9:
            inputdata(users);
            break;
        case 10:
            showusers(users);
            break;
        case 11:
            deluser(users);
            break;
        default:
            cout << "无效的选择，请重新输入。" << endl;
            system("pause");
            system("cls");
			break;
        }
    }
    for (auto book : library) {
        delete book;
    }
    library.clear();
    for (auto user : users) {
        delete user;
    }
    users.clear();
    return 0;
}
