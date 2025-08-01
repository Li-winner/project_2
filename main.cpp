#include<iostream>
using namespace std;
#include "workerManager.h"
#include"worker.h"
#include"employee.h"
#include"manager.h"
#include"boss.h"



int main()
{
//   Worker * wker = NULL;
//     wker = new Employee(1,"ljj",1);
//     wker->showinfo();
//     delete wker;

//     Worker * wker1 = NULL;
//     wker1 = new Boss(1,"ljj",1);
//     wker->showinfo();
//     delete wker1;
    
    //实例化管理者对象
    WorkerManager wm;
    int choice = 0;
    while (true)
{
    wm.Show_menu();
    cout<<"hello,input your choice:"<<endl;
    cin>>choice;


    switch(choice)
    {
        case 0:
        wm.ExitSystem();
        break;
        case 1:
        wm.Add();
        break;
        case 2:
        wm.Show_Emp();
        break;
        case 3:
        wm.Del_emp();
        break;
        case 4:
        wm.Mod_Emp();
        break;
        case 5:
        wm.Find_Emp();

        break;
        case 6:

        break;
        case 7:

        break;
        default:
        system("clear");
        break;
    }


}

    return 0;
}