#include "manager.h"

    Manager:: Manager(int id,string name,int did)
    {
        this->m_id=id;
        this->m_name=name;
        this->m_departid=did;
    }
    void Manager:: showinfo()
    {
        cout<<"ID:"<<this->m_id
        <<"\tname:"<<this->m_name
        <<"\tdepartment:"<<this->get_departname()
        <<"\tjob:finsh boss work"<<endl;

    }
    string Manager:: get_departname()
    {
        return string("manager");
    }
