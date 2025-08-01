#pragma once//防止头文件重复包含
#include<iostream>
using namespace std;
#include<string>

//职工抽象类
class Worker
{
    public:
    virtual void showinfo()=0;
    virtual string get_departname()=0;

    int m_id;
    string m_name;
    int m_departid;

};