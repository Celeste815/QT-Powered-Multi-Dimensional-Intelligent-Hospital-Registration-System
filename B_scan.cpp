#include "B_scan.h"
#include "patient.h"

//初始化B超对象
B_scan::B_scan()
{
    cur_patient = NULL;
    diagnosed_num = 0;
    time_left = 0;
}

//设置当前就诊病人，若病人不为空，则设置剩余时间为该病人的B超时间减1
void B_scan::SetPatient(Patient* patient)//设置当前就诊病人
{
    cur_patient = patient;
    if (cur_patient == NULL)
        time_left = 0;
    else
        time_left = patient->Get_Bscan_time() - 1;
}

//获取当前就诊病人
Patient* B_scan::GetPatient()//获取当前病人
{
    return cur_patient;
}

//获取当前病人剩余的B超时间
int B_scan::Gettime_left()//获取当前病人剩余时间
{
    return time_left;
}

//设置当前病人剩余的B超时间
void B_scan::Settime_left(int time)//设置当前病人的剩余时间
{
    time_left = time;
}
