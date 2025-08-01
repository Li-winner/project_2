#include"workerManager.h"

WorkerManager::WorkerManager()
{
    ifstream ifs;
    ifs.open(FILENAME,ios::in);

    if (! ifs.is_open()) //no file
    {
        cout<<"no file"<<endl;
        this->m_employeenum=0;
        this->m_employeeArr = NULL;
        this->m_FileIsEmpty = true;
        ifs.close();
        return;
    }

    char ch;
    ifs >> ch;
    if (ifs.eof())
    {
        cout<<"empty file"<<endl;
        this->m_employeenum=0;
        this->m_employeeArr = NULL;
        this->m_FileIsEmpty = true;
        ifs.close();
        return;
    }

    int num = this->get_empnum();
    cout <<"the people number:  "<<num<<endl;
    this->m_employeenum=num;
    this->m_employeeArr = new Worker*[this->m_employeenum];
    this->init_Emp();//initialization--store the data in file into array;
    this->m_FileIsEmpty = false;
    for(int i=0;i<this->m_employeenum;i++)
    {
        cout<<"worker ID:"<<this->m_employeeArr[i]->m_id
        <<"name:"<<this->m_employeeArr[i]->m_name
        <<" department:"<<this->m_employeeArr[i]->m_departid<<endl;
    }
    //cout << "m_FileIsEmpty: " << this->m_FileIsEmpty << endl;
}

void WorkerManager:: Show_menu()
{

    cout<<"**********************************************************"<<endl;
    cout<<"******欢迎使用职工管理系统！！！**************************"<<endl;
    cout<<"***0  退出管理程序****************************************"<<endl;
    cout<<"***1  增加职工信息****************************************"<<endl;
    cout<<"***2  显示职工信息****************************************"<<endl;
    cout<<"***3  删除离职职工****************************************"<<endl;
    cout<<"***4  修改职工信息****************************************"<<endl;   
    cout<<"***5  查找职工信息****************************************"<<endl;
    cout<<"***6  按照编号排序****************************************"<<endl;
    cout<<"***7  清空所有文档****************************************"<<endl;
    cout<<"**********************************************************"<<endl;
cout<<endl;
}

void WorkerManager:: ExitSystem()
{
    cout<<"happy next"<<endl;
    cout << "Press Enter to continue..." << endl;//
    cin.ignore(); // 忽略缓冲区中的字符
    cin.get();//    
    exit(0);
}

void WorkerManager::Add()
{
    cout<<"how many?"<<endl;
    int addnum=0;
    cin>>addnum;
    if(addnum>0)
    {
        int newsize=this->m_employeenum + addnum;
        Worker** ns= new Worker*[newsize];
        if(this->m_employeeArr!=NULL)
        {
            for(int i=0 ;i<this->m_employeenum;i++)
            {
                ns[i]=this->m_employeeArr[i];

            }
        }
        for(int i=0;i<addnum;i++)
            {
                int id;
                string name;
                int ds;
                cout<<"please input"<<i+1<<"new worker id"<<endl;
                cin>>id;
                cout<<"please input"<<i+1<<"new worker name"<<endl;
                cin>>name;
                cout<<"1 employee"<<endl;
                cout<<"2 manager"<<endl;
                cout<<"3 boss"<<endl;
                cin >>ds;

                Worker * worker= NULL;
                switch (ds)
                {
                case 1:
                    worker = new Employee(id,name,1);
                    break;
                case 2:
                    worker = new Manager(id,name,2);
                    break;
                case 3:
                    worker = new Boss(id,name,3);
                    break;
                default:
                    break;
                }
                ns[this->m_employeenum+i]=worker;
            }
            delete [] this->m_employeeArr;
            this->m_employeeArr=ns;
            this->m_employeenum=newsize;
            this->m_FileIsEmpty = false;
            cout<<"add secussful---"<<addnum<<"people"<<endl;
            this->save();//save data;
        
    }
    else
        {
    cout<<"error"<<endl;
        }
    
        cin.ignore(); // 忽略缓冲区中的字符
        cin.get();//    
        exit(0);
        system("clear");

}

void WorkerManager:: save()
{
    ofstream ofs;
    ofs.open(FILENAME,ios::out);//write

    for (int i=0;i<this->m_employeenum;i++)
    {
        ofs<<this->m_employeeArr[i]->m_id<<"  "
            <<this->m_employeeArr[i]->m_name<<"  "
            <<this->m_employeeArr[i]->m_departid<<endl;
        
    }
    ofs.close();
}

int WorkerManager::get_empnum()//count people
{
    ifstream ifs;
    ifs.open(FILENAME,ios::in);
    int id;
    string name;
    int did;

    int num = 0;
    while (ifs>>id&&ifs>>name&&ifs>>did)
    {
        num++;

    }
    return num;
}

void WorkerManager:: init_Emp()//initialize
{
    ifstream ifs;
    ifs.open(FILENAME,ios::in);
    int id;
    string name;
    int did;
    int index=0;
    while(ifs>>id&&ifs>>name&&ifs>>did)
    {
        
        Worker * wker = NULL;
        if (did == 1)
        {
            wker = new Employee(id,name,did);
        }
        else if(did == 2)
        {
            wker = new Manager(id,name,did);
        }
        else
        {
            wker = new Boss(id,name,did);
        }
        this->m_employeeArr[index]=wker;
        index++;

    }
    ifs.close();
}

void WorkerManager:: Show_Emp()
{
    if(this->m_FileIsEmpty)
    {
        cout<<"no file/empty file"<<endl;

    }
    else{
        for(int i=0;i<this->m_employeenum;i++)
        this->m_employeeArr[i]->showinfo();        
    }
    cin.ignore(); // 忽略缓冲区中的字符
    cin.get();//    
    exit(0);
    system("clear");

}


void WorkerManager:: Del_emp()
{
    if(this->m_FileIsEmpty)
    {
        cout<<"no file"<<endl;
    }
    else{
        cout <<"input the ID which you want delete :"<<endl;
        int id =0;
        cin >>id;
        int index= this->IsExist(id);
        if (index !=-1)
        {
            for(int i = index; i<this->m_employeenum-1;i++)
        {
            this->m_employeeArr[i]= this->m_employeeArr[i+1];

        }
        this->m_employeenum--;
        this->save();
        cout<<"delete successfully"<<endl;

        }
        else
        {
            cout<<"delete faile"<<endl;

        }
    }
    cin.ignore(); // 忽略缓冲区中的字符
    cin.get();//    
    exit(0);
    system("clear");

}

int WorkerManager:: IsExist( int id)
{
    int index =-1;
    for(int i= 0;i<this->m_employeenum;i++)
    {
        if(this->m_employeeArr[i]->m_id== id)
        {
            index=i;
            break;
        }
    }
    return index;
}

void WorkerManager:: Mod_Emp()
{
    if(this->m_FileIsEmpty)
    {
        cout<<"no file"<<endl;
    }
    else{
        cout<<"pleade input ID: "<<endl;
        int id ;
        cin >>id;
        int ret= this->IsExist(id);
        if (ret !=-1)
        {
            cout<<"find the people"<<endl;
           delete this->m_employeeArr[ret];
           int newId = 0;
           string newName="";
           int dSelect =0;
           cout<<"get it: "<<id<<"  please input new ID: "<<endl;
           cin>>newId;
           cout<<"get it: "<<id<<"  please input new name: "<<endl;
           cin>>newName;
           cout<<"please input the position"<<endl;
           cout<<"1 employee"<<endl;
           cout<<"2 manager"<<endl;
           cout<<"3 boss"<<endl;
           cin>>dSelect;

           Worker * wker = NULL;
           switch (dSelect)
           {
           case 1:
           wker = new Employee(newId,newName,dSelect);
            break;
            case 2:
           wker = new Manager(newId,newName,dSelect);
            break;
            case 3:
           wker = new Boss(newId,newName,dSelect);
            break;
           default:
            break;
           }
           this->m_employeeArr[ret] = wker;
           cout<<"modify successfully"<<endl;
           this->save();
        }
        else
        {
            cout<<"modify faile"<<endl;
        }
}
    cin.ignore(); // 忽略缓冲区中的字符
    cin.get();//    
    exit(0);
    system("clear");
}

void WorkerManager::Find_Emp()
{
    if (this->m_FileIsEmpty)
    {
        
    }
    else{
        cout<<"input the find method"<<endl;
        cout<<"1 id"<<endl;
        cout<<"2 name"<<endl;

        int select = 0;
        cin>>select;
        if(select ==1)
        {
            int id;
            cout<<" "<<endl;
            cin>>id;
            int ret =IsExist(id); 
            if(ret !=-1)
            {
                cout<<"find"<<endl;
                this->m_employeeArr[ret]->showinfo();
            }
            else
            {
                cout<<"no"<<endl;
            }


        }
        else if(select ==2)
        {
            string name;
            cout<<" name:  "<<endl;
            cin >>name;
            bool flag= false;

            for(int i=0;i<m_employeenum;i++)
            {
                if(this->m_employeeArr[i]->m_name==name)
                {
                    cout<<"successfully"<<endl;
                    flag = true;
                    this->m_employeeArr[i];
                }
            }
            if(flag == false)
            {
                cout<<"fail"<<endl;
            }
            cin.ignore(); // 忽略缓冲区中的字符
            cin.get();//    
            exit(0);
            system("clear");

        }
        
        else
        {

        }
    }
}

void WorkerManager:: Sort_Emp()
{
    if(this->m_FileIsEmpty)
    {
        cout<<"no file"<<endl;
    }
    else 
    {
        cout<<"choose the method"<<endl;
        cout<<"1 sort in ascending order"<<endl;
        cout<<"2 sort in decending drder"<<endl;
        int select = 0;
        cin >>select;
        for(int i=0 ;i<m_employeenum;i++)
        {
            int minormax = i;
            for(int j=i+1;j<this->m_employeenum;j++)
            if(select == 1)
            {
                if (this->m_employeeArr[minormax]->m_id > this->m_employeeArr[j]->m_id)
                {minormax = j;}
            }
            else
            {
                if (this->m_employeeArr[minormax]->m_id , this->m_employeeArr[j]->m_id)
                {
                    minormax = j;
                }
            }
            if(i!= minormax)
        {
            Worker * temp = this->m_employeeArr[i];
            this->m_employeeArr[i] = this->m_employeeArr[minormax];
            this->m_employeeArr[minormax] = temp;
        }
        }

        

    }
}

void  WorkerManager::Clean_File()
{
    cout<< "are you sure?"<<endl;
    cout<< "1  sure"<<endl;
    cout<< "2  back"<<endl;
    int select =0;
    cin >>select;
    if (select ==1)
    {
        ofstream ofs(FILENAME,ios::trunc);
        ofs.close();
        if(this->m_employeeArr != NULL)
        {
            for ( int i=0;i<this->m_employeenum;i++)
            {
              delete this->m_employeeArr[i];
              this->m_employeeArr[i] = NULL;
            }
            delete[] this->m_employeeArr;
            this->m_employeeArr=NULL;
            this->m_employeenum=0;
            this -> m_FileIsEmpty=true;
        }
        
    }
    


}


WorkerManager::~WorkerManager()
{
    if (this->m_employeeArr != NULL)
    {
        for ( int i=0;i<this->m_employeenum;i++)
        {
            if (this->m_employeeArr[i] !=NULL)
            {
                delete this->m_employeeArr[i];
            }
        }
        delete[] this->m_employeeArr;
        this->m_employeeArr=NULL;
    }
    
}