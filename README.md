# QT-Powered-Multi-Dimensional-Intelligent-Hospital-Registration-System
本人独立设计并实现了一套基于QT框架的多维智能医院挂号系统，旨在优化医疗资源配置，提升患者就医体验与医院运营效率。 

## 项目介绍
系统通过构建动态排队管理模型，实现了患者挂号、医生叫号、B超预约与排队调度的全流程模拟。

采用随机化就诊与B超时长生成机制，模拟真实医疗场景下的时间演进与资源分配。

同时本系统具备实时排队状态展示功能，以表格形式动态呈现各科室医生忙闲状态及患者位置。支持按科室与医生编号的历史就诊记录查询，数据持久化存储于文件系统中。 

系统基于C++与QT框架开发，采用信号与槽机制实现界面与业务逻辑的解耦，图形用户界面直观友好，具备良好的容错能力与跨平台运行特性。

## 创新点
本系统的核心创新在于构建了一套多维度异构资源协同调度机制，实现了门诊科室与B超检查室之间跨部门、异构资源的动态耦合与无冲突运作。针对不同科室就诊时长与B超检查需求的差异性，系统通过基于状态感知的资源分配策略，在医生忙闲状态实时监控的基础上，引入B超队列的优先级联动调度，确保患者在完成诊疗后能够无缝衔接检查环节，避免了传统排号系统中常见的人工协调滞后与资源争用冲突。

```c
Patient* PatientQueue::DeQueue(int B_scan_or_not,int free_doctor)//病人出队
{
    if (length == 0)
        return NULL;
    if (B_scan_or_not == 1)
    {
        Patient* q = head->next;
        head->next = q->next;
        length--;
        q->next = NULL;
        return q;
    }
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
    ......省略
}
```

## 成果展示
<img width="691" height="447" alt="image" src="https://github.com/user-attachments/assets/16db192c-cbd1-42e7-ac48-318afbed85bf" />

<img width="692" height="827" alt="image" src="https://github.com/user-attachments/assets/4956d50f-22e8-416c-8c23-6ac1f7478a41" />

<img width="692" height="841" alt="image" src="https://github.com/user-attachments/assets/b2f0d30d-6a5d-468f-8dab-9d8336da87e6" />

