#pragma once//防止头文件重复包含
#include<iostream>
using namespace std;
#include "worker.h"
#include"employee.h"
#include"manager.h"
#include"boss.h"
#include<fstream>
#define FILENAME "empFile.txt"


class WorkerManager
{
    public:
    WorkerManager();
    void Show_menu();
    void ExitSystem();
    int m_employeenum;
    Worker ** m_employeeArr;
    void Add();
    bool m_FileIsEmpty;
    void save();
    int get_empnum();
    void init_Emp();
    void Show_Emp();
    void Del_emp();
    int IsExist( int id);
    void Mod_Emp();
    void Find_Emp();
    void Sort_Emp();
    void Clean_File();
    ~WorkerManager();

};