#include "patient.h"
#include <iostream>
#include <ctime>
#include <cstdlib>

//患者相关部分
//注册一个新的患者，生成随机的就诊时间和B超时间
void Patient::Register(int patient_id, QString patient_name, int patient_department, int patient_doctor)
{
    id = patient_id;
    name = patient_name;
    my_department = patient_department;
    my_doctor = patient_doctor;
    visit_time = (rand() % (20 - 5 + 1)) + 5;//就诊时间在5~20分钟随机产生

    double P_Bscan = rand() % 100 / (double)101;
    if (P_Bscan < 0.5)//50%的概率不需要做B超
        Bscan_time = 0;
    else
        Bscan_time = 10;//B超时间固定为10分钟

    next = NULL;
}
//获取患者的就诊时间
int Patient::Get_visit_time()
{
    return visit_time;
}
//获取患者的B超时间
int Patient::Get_Bscan_time()
{
    return Bscan_time;
}
//获取患者的ID和姓名
int Patient::Get_id()
{
    return id;
}
QString Patient::Get_name()
{
    return name;
}


//患者排队看病，做B超的相关部分
//创建一个新的患者队列，初始化队头和队长
PatientQueue::PatientQueue()//构造函数
{
    head = new(nothrow)Patient;
    if (head == NULL)
        exit(EXIT_FAILURE);
    head->next = NULL;

    length = 0;
}
//在队尾添加一个新的患者
void PatientQueue::EnQueue(Patient* new_patient)//在队尾添加新病人
{
    Patient* p = head;
    while (p->next != NULL)
        p = p->next;
    p->next = new_patient;
    length++;
}
//从队列中删除一个患者，满足条件的第一个患者出队
Patient* PatientQueue::DeQueue(int B_scan_or_not,int free_doctor)//病人出队（满足条件的第一个病人）
{
    if (length == 0)
        return NULL;
    if (B_scan_or_not == 1)//B超队列直接队头病人出队即可
    {
        Patient* q = head->next;
        head->next = q->next;
        length--;
        q->next = NULL;
        return q;
    }
    //就诊室病人队列出队规则
    Patient* p = head;
    while (p->next != NULL)
    {
        if (p->next->my_doctor == 0 || p->next->my_doctor == free_doctor)
        {
            Patient* q = p->next;
            p->next = q->next;
            length--;
            q->next = NULL;
            return q;
        }
        p = p->next;
    }
    return NULL;
}
//获取队列的长度
int PatientQueue::GetLength()
{
    return length;
}
//销毁队列，释放所有患者对象的内存
void PatientQueue::DestroyQueue()
{
    Patient* p = head->next;
    while (p != NULL)
    {
        Patient* q = p;
        p = p->next;
        delete q;
    }
}
//销毁队列，释放所有患者对象的内存
PatientQueue::~PatientQueue()
{
    Patient* p = head->next;
    while (p != NULL)
    {
        Patient* q = p;
        p = p->next;
        delete q;
    }
}
