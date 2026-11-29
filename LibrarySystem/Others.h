#pragma once
#include "Book.h"

// 普通书籍只包含 Book 中的公共信息，没有额外字段。
class Others:public Book
{
	public:
		Others(const string& name, const string& author, const string& isbn, const string& id,
			const string& publisher, bool state, double price);
		void showbook() override;
		char gettype() const override;
		string getextra() const override;
		void setextra(const string& extra) override;
		void writetofile(ofstream& out) override;
};

