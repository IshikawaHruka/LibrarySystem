#pragma once
#include "Book.h"

// 【适配修改】小说派生类保留小说类型信息。
class Novel : public Book
{
private:
    string m_kind;//小说类型
public:
    Novel(const string& name, const string& author, const string& isbn, const string& id,
        const string& publisher, bool state, double price, const string& kind);
    void showbook() override;
    char gettype() const override;
    string getextra() const override;
    void setextra(const string& extra) override;
	void writetofile(ofstream& out) override;
};
