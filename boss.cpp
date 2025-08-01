#include "boss.h"

    Boss:: Boss(int id,string name,int did)
    {
        this->m_id=id;
        this->m_name=name;
        this->m_departid=did;
    }
    void Boss:: showinfo()
    {
        cout<<"ID:"<<this->m_id
        <<"\tname:"<<this->m_name
        <<"\tdepartment:"<<this->get_departname()
        <<"\tjob:finsh big work"<<endl;

    }
    string Boss:: get_departname()
    {
        return string("boss");
    }
