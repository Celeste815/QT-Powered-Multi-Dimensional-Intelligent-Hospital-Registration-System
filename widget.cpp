#include "widget.h"
#include "ui_widget.h"
#include <QDebug>
#include <QMessageBox>
#include <QMovie>
#include <string>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <stdlib.h>
#include<fstream>
using namespace std;

//初始化 GUI 组件，设置窗口标题、图标和背景图片
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    //设置进入系统弹窗提醒
    static QMessageBox box;//显示消息提示框
    box.setStyleSheet("QLabel{"
                      "min-width: 300px;"
                      "min-height: 150px; "
                      "font-size:22px;"
                      "}");
    box.setWindowTitle("挂号系统");
    box.setText("欢迎登录挂号系统！！");
    box.setWindowIcon(QPixmap(":/image/3.png"));
    box.setButtonText(1,"确定");
    box.exec();


    //设置挂号系统的背景画面
    setFixedSize(1200,750);
    setWindowTitle("医院挂号系统");
    setWindowIcon(QPixmap(":/image/3.png"));
    QImage _image;
    _image.load(":/image/1.jpg");
    setAutoFillBackground(true);   //自动填充背景
    QPalette pal(palette());
    pal.setBrush(QPalette::Window, QBrush(_image.scaled(size(), Qt::IgnoreAspectRatio,Qt::SmoothTransformation)));
    setPalette(pal);


    //设置排队页面表格
    ui->queue_table->setEditTriggers(QAbstractItemView::NoEditTriggers);//表格内容不可编辑
    ui->queue_table->setSelectionMode(QAbstractItemView::NoSelection);		//设置不可选
    ui->queue_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);  //设置滚动隐藏
    ui->queue_table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);//设置垂直隐藏
    ui->queue_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);//将水平头部的宽度设置为自动调整状态
    ui->queue_table->item(0,0)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);//将第一个单元格中的文本设置为水平和垂直居中对齐
    ui->queue_table->horizontalHeader()->setStyleSheet(
        "QHeaderView::section{background-color:rgba(255,255,255,100);""font:12pt '宋体';color: black;};");
    ui->queue_table->verticalHeader()->setStyleSheet(
        "QHeaderView::section{background-color:rgba(255,255,255,100);""font:12pt '宋体';color: black;};");
    QPalette pBuff = ui->queue_table->palette();//存储表格的颜色和字体信息
    pBuff.setBrush(QPalette::Base,QBrush(QColor(255,255,255,50)));//将基本背景颜色设置为白色，透明度为50%
    ui->queue_table->setPalette(pBuff);


    count=0;//挂号病人序号初始化
    cur_min=0;//时间初始化
    //挂号操作
    connect(ui->register_btn,&QPushButton::clicked,[=](){
        if (!GetPatient_name().isEmpty())
        {
            Patient* new_patient = new(nothrow)Patient;
            if (new_patient == NULL)
                exit(EXIT_FAILURE);
            new_patient->Register(++count, GetPatient_name(),GetPatient_department(),GetPatient_doctor());
            queues[GetPatient_department()-1].EnQueue(new_patient);//根据患者的科室信息确定
        }

        //挂号是否成功消息提示框
        static QMessageBox box;
        box.setStyleSheet("QLabel{"
                          "min-width: 400px;"
                          "min-height: 150px; "
                          "font-size:22px;"
                          "}");
        box.setWindowTitle("挂号结果");
        box.setWindowIcon(QPixmap(":/image/3.png"));
        box.setButtonText(1,"确定");
        if (!GetPatient_name().isEmpty())
            box.setText("挂号成功，该患者编号为 "+QString::number(count));
        else
            box.setText("挂号失败，请重新输入患者姓名!!");
        box.exec();

        //重置输入框
        ui->patient_name->clear();
        ui->patient_department->setValue(1);
        ui->patient_doctor->setValue(0);
    });

    //时间
    connect(ui->next_time_btn,&QPushButton::clicked,[=](){
        cur_min++;
        //LCD显示时间
        ui->cur_time->display(cur_min);
        //显示各个医生当前就诊患者姓名和各个科室排队人数
        for (int i = 0; i < 15; i++)//更新每个科室对应的病人队列
        {
            for (int j = 0; j < 3; j++)//检查每个医生当前病人是否诊断完
            {
                if (doctors[i][j].Gettime_left() > 0)//当前病人尚未诊断完
                    doctors[i][j].Settime_left(doctors[i][j].Gettime_left() - 1);
                else//当前病人诊断完
                {
                    //释放诊断完的当前病人
                    Patient* patient_diagnosed = doctors[i][j].GetPatient();
                    if (patient_diagnosed != NULL)
                    {
                        fstream f;
                        f.open("department" + to_string(i + 1) + "_doctor" + to_string(j + 1) + ".txt", ios::out | ios::app);
                        f <<"    "<<patient_diagnosed->Get_id()<<"   "<< patient_diagnosed->Get_name().toStdString() << "   " << patient_diagnosed->Get_visit_time() << "分钟   "<<patient_diagnosed->Get_Bscan_time()<<"分钟" << endl;
                        f.close();
                        if (patient_diagnosed->Get_Bscan_time() != 0)//需要做B超
                            queues[15].EnQueue(patient_diagnosed);
                        else
                            delete patient_diagnosed;
                    }
                    //为医生安排新的病人
                    Patient* temp = queues[i].DeQueue(0, j + 1);
                    doctors[i][j].SetPatient(temp);
                    if (temp != NULL)
                    {
                        QString text=QString::number(cur_min)+"：请"+QString::number(temp->Get_id())
                                       +"号病人" +temp->Get_name()+"前往科室"+QString::number(i+1)+"  医生"
                                       +QString::number(j+1)+"处就诊";
                        ui->textBrowser->append(text);
                        ui->queue_table->setItem(i,j,new QTableWidgetItem(QString::number(doctors[i][j].GetPatient()->Get_id())+" "+doctors[i][j].GetPatient()->Get_name()));
                        ui->queue_table->item(i,j)->setBackground(QColor(75,175,147,100));
                    }
                    else
                    {
                        ui->queue_table->setItem(i,j,new QTableWidgetItem("空闲"));
                        ui->queue_table->item(i,j)->setBackground(QColor(255,255,255,80));
                    }
                }
            }
            ui->queue_table->setItem(i,3,new QTableWidgetItem(QString::number(queues[i].GetLength())));
        }

        for (int k = 0; k < 3; k++)//检查B超室的每个B超机并更新
        {
            if (B_scans[k].Gettime_left() > 0)//当前病人尚未B超完
                B_scans[k].Settime_left(B_scans[k].Gettime_left() - 1);
            else//当前病人B超完
            {
                //释放B超完的当前病人
                Patient* patient_Bscaned = B_scans[k].GetPatient();
                if (patient_Bscaned != NULL)
                    delete patient_Bscaned;
                //为B超机安排新的病人
                Patient* temp = queues[15].DeQueue(1, 0);
                B_scans[k].SetPatient(temp);
                if (temp != NULL)
                {
                    QString text=QString::number(cur_min)+"：请"+QString::number(temp->Get_id())
                                   +"号病人" +temp->Get_name()+"前往B超室 B超机"
                                   +QString::number(k+1)+"处进行B超";
                    ui->textBrowser->append(text);
                    ui->queue_table->setItem(15,k,new QTableWidgetItem(QString::number(temp->Get_id())+" "+temp->Get_name()));
                    ui->queue_table->item(15,k)->setBackground(QColor(255,255,0,100));
                }
                else
                {
                    ui->queue_table->setItem(15,k,new QTableWidgetItem("空闲"));
                    ui->queue_table->item(15,k)->setBackground(QColor(255,255,255,80));
                }
            }
            ui->queue_table->setItem(15,3,new QTableWidgetItem(QString::number(queues[15].GetLength())));
        }

    });

    //查询记录
    connect(ui->search_btn,&QPushButton::clicked,[=](){
        int department=ui->doctor_department->value();
        int doctor_num=ui->doctor_num->value();
        ui->search_result->clear();
        fstream f;
        f.open("department" + to_string(department) + "_doctor" + to_string(doctor_num) + ".txt", ios::in);
        ui->search_result->clear();
        ui->search_result->append("患者编号|姓名|就诊时间|B超时间");
        string s;
        while (getline(f,s))
        {
            ui->search_result->append(QString::fromStdString(s));
        }
        f.close();
    });
}

QString Widget::GetPatient_name()
{
    return ui->patient_name->text();
}

int Widget::GetPatient_department()
{
    return ui->patient_department->value();
}

int Widget::GetPatient_doctor()
{
    return ui->patient_doctor->value();
}

Widget::~Widget()
{
    delete ui;
}

