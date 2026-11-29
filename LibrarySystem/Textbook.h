#pragma once
#include "Book.h"

// 【适配修改】教材派生类保留所属学科信息。
class Textbook : public Book
{
private:
    string m_subject;//学科
public:
    Textbook(const string& name, const string& author, const string& isbn, const string& id,
        const string& publisher, bool state, double price, const string& subject);
    void showbook() override;
    char gettype() const override;
    string getextra() const override;
    void setextra(const string& extra) override;
    void writetofile(ofstream& out) override;
};
