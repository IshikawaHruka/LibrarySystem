#include "Person.h"

Person::Person(string name, string id, string department)
{
	m_name = name;
	m_department = department;
}

string Person::getname() const
{
	return m_name;
}

string Person::getdepartment() const
{
	return m_department;
}

int Person::getborrownum() {
	return static_cast<int>(borrowbooks.size());
}

const vector<Book*>& Person::getborrowedbooks() const
{
	return borrowbooks;
}

void Person::restoreborrowedbook(Book* book)
{
	if (book != nullptr) {
		borrowbooks.push_back(book);
	}
}

void Person::showbooks() {
		cout << m_name << "当前借阅：";
	if (borrowbooks.empty()) {
		cout << "无" << endl;
		return;
	}
	for (auto books : borrowbooks) {
		cout << "《" << books->getbookname() << "》" << " ";
	}
	cout << endl;
}

bool Person::ifborrowbooks(string bookname) {
	for (auto book : borrowbooks) {
		if (book->getbookname() == bookname) {
			return true;
		}
	}
	return false;
}

void Person::borrowbook(Book* bookname)
{
	if (bookname->getstate() == false) {
		cout << "这本书已被借阅，请换一本书借阅。" << endl;
		return;
	}
	else {
		borrowbooks.push_back(bookname);
		cout << " 您已成功借阅《" << bookname->getbookname() << "》。\n";
		bookname->setstate(false);
		return;
	}
}

void Person::returnbook(Book* bookname)
{
	for (auto book = borrowbooks.begin(); book != borrowbooks.end(); book++) {
		if (*book == bookname) {
			bookname->setstate(true);
			borrowbooks.erase(book);
			cout << "书本归还成功！" << endl;
			return;
		}
	}
}
