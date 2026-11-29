#pragma once
#include "Book.h"

// 【适配修改】杂志派生类保留期刊时间信息。
class Magazine : public Book
{
private:
    string m_time;//期刊时间
public:
    Magazine(const string& name, const string& author, const string& isbn, const string& id,
        const string& publisher, bool state, double price, const string& time);
    void showbook() override;
    char gettype() const override;
    string getextra() const override;
    void setextra(const string& extra) override;
	void writetofile(ofstream& out) override;
};
