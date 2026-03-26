#ifndef PATIENT_H
#define PATIENT_H
#include <QString>
using namespace std;

class Patient
{
private:
    int id;//分配给每个病人的唯一编号
    QString name;//病人挂号登记的姓名
    int visit_time;//就诊时间（>0）
    int Bscan_time;//B超时间（>=0）
    int my_department;//选择的科室（0~15）
    int my_doctor;//选择或分配的医生（0为未主动选择医生；1，2，3为主动选择对应医生）
    Patient* next;//在队列中的下一个病人

public:
    //挂号函数，参数从界面用户输入获取
    void Register(int patient_id, QString patient_name, int patient_department, int patient_doctor);
    int Get_visit_time();//获取就诊时间
    int Get_Bscan_time();//获取B超时间
    int Get_id();//获取id
    QString Get_name();//获取姓名
    friend class PatientQueue;
};

class PatientQueue//以链表形式存储的病人队列
{
private:
    int length;//队列当前长度
    Patient* head;//虚拟队头结点

public:
    PatientQueue();//构造函数
    void EnQueue(Patient* new_patient);//在队尾添加新病人
    Patient* DeQueue(int B_scan_or_not, int free_doctor);//病人出队（满足条件的第一个病人）
    int GetLength();//获取队列长度
    void DestroyQueue();//释放队列
    ~PatientQueue();//析构函数，功能同释放队列函数
};
#endif // PATIENT_H
