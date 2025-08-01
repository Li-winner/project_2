#include"employee.h"


    Employee:: Employee(int id,string name,int did)
    {
        this->m_id=id;
        this->m_name=name;
        this->m_departid=did;
    }
    
    
     void Employee:: showinfo()
    {
        cout<<"ID:"<<this->m_id
        <<"\tname:"<<this->m_name
        <<"\tdepartment:"<<this->get_departname()
        <<"\tjob:finsh the work"<<endl;


    }
    string Employee::get_departname()
    {
        return string("employee");
    }


