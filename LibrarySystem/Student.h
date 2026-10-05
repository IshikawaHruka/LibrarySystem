#pragma once
#include<iostream>
#include"Book.h"
#include<vector>
using namespace std;

class Student
{
private:
    string m_name;
    string m_stuid;
    string m_depatment;
    vector<Book*> borrowbooks;
    static const int m_MAX = 2;
public:
    //Student();
    Student(string na, string id, string dep, int num);
    void borrow(Book* bookname);
    void Return(Book* bookname);
    void showbooks();
};
