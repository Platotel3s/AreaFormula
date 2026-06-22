#include "mainwindow.h"
#include <QComboBox>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *centralWidget=new QWidget(this);
    QVBoxLayout *layout=new QVBoxLayout(centralWidget);
    layout->setContentsMargins(30,30,30,30);
    layout->setSpacing(15);
    QLabel *header=new QLabel("📐 Kalkulator Bangun Datar");
    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet(R"(
        font-size:24px;
        font-weight:700;
        color:white;
    )");
    layout->addWidget(header);
    pilihanRumus=new QComboBox(this);
    pilihanRumus->addItems({
        "Persegi",
        "Persegi Panjang",
        "Segitiga",
        "Lingkaran",
        "Trapesium",
        "Jajar Genjang",
        "Belah Ketupat",
        "Layang-Layang"
    });

    layout->addWidget(pilihanRumus);
    input1=new QLineEdit(this);
    input2=new QLineEdit(this);
    input3=new QLineEdit(this);
    layout->addWidget(input1);
    layout->addWidget(input2);
    layout->addWidget(input3);
    tombolHitung=new QPushButton("Hitung Luas", this);
    auto *shadow=new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setOffset(0,5);
    tombolHitung->setGraphicsEffect(shadow);
    layout->addWidget(tombolHitung);
    QFrame *hasilCard = new QFrame(this);
    hasilCard->setStyleSheet(R"(
        background:#1e293b;
        border-radius:15px;
    )");
    QVBoxLayout *hasilLayout = new QVBoxLayout(hasilCard);
    QLabel *hasilTitle = new QLabel("Hasil Perhitungan");
    hasilTitle->setAlignment(Qt::AlignCenter);
    hasilTitle->setStyleSheet(R"(
        color:#cbd5e1;
        font-size:14px;
    )");

    labelHasil = new QLabel("0");
    labelHasil->setAlignment(Qt::AlignCenter);

    labelHasil->setStyleSheet(R"(
        font-size:32px;
        font-weight:bold;
        color:#38bdf8;
    )");

    hasilLayout->addWidget(hasilTitle);
    hasilLayout->addWidget(labelHasil);
    layout->addWidget(hasilCard);
    setCentralWidget(centralWidget);
    setWindowTitle("Kalkulator Bangun Datar");
    resize(450, 550);
    setStyleSheet(R"(
    QMainWindow{
        background:#0f172a;
    }
    QLabel{
        color:white;
    }
    QComboBox{
        background:#1e293b;
        color:white;
        border:2px solid #334155;
        border-radius:12px;
        padding:10px;
        min-height:20px;
    }
    QComboBox:hover{
        border:2px solid #38bdf8;
    }
    QLineEdit{
        background:#1e293b;
        color:white;
        border:2px solid #334155;
        border-radius:12px;
        padding:10px;
        min-height:20px;
    }
    QLineEdit:focus{
        border:2px solid #38bdf8;
    }
    QPushButton{
        background:#2563eb;
        color:white;
        border:none;
        border-radius:12px;
        padding:12px;
        font-size:15px;
        font-weight:bold;
    }
    QPushButton:hover{
        background:#3b82f6;
    }
    QPushButton:pressed{
        background:#1d4ed8;
    }

    )");
    connect(
        pilihanRumus,
        QOverload<int>::of(&QComboBox::currentIndexChanged),
        this,
        &MainWindow::gantiRumus
    );
    connect(
        tombolHitung,
        &QPushButton::clicked,
        this,
        &MainWindow::hitungLuas
    );
    gantiRumus(0);
}

MainWindow::~MainWindow()
{
}

void MainWindow::gantiRumus(int index)
{
    input1->clear();
    input2->clear();
    input3->clear();
    switch(index)
    {
    case 0:
        input1->show();
        input1->setPlaceholderText("Masukkan sisi");
        input2->hide();
        input3->hide();
        break;

    case 1:
        input1->show();
        input1->setPlaceholderText("Masukkan panjang");
        input2->show();
        input2->setPlaceholderText("Masukkan lebar");
        input3->hide();
        break;

    case 2:
        input1->show();
        input1->setPlaceholderText("Masukkan alas");
        input2->show();
        input2->setPlaceholderText("Masukkan tinggi");
        input3->hide();
        break;

    case 3:
        input1->show();
        input1->setPlaceholderText("Masukkan jari-jari");
        input2->hide();
        input3->hide();
        break;

    case 4:
        input1->show();
        input1->setPlaceholderText("Sisi atas");
        input2->show();
        input2->setPlaceholderText("Sisi bawah");
        input3->show();
        input3->setPlaceholderText("Tinggi");
        break;

    case 5:
        input1->show();
        input1->setPlaceholderText("Alas");
        input2->show();
        input2->setPlaceholderText("Tinggi");
        input3->hide();
        break;
    case 6:
    case 7:
        input1->show();
        input1->setPlaceholderText("Diagonal 1");
        input2->show();
        input2->setPlaceholderText("Diagonal 2");
        input3->hide();
        break;
    }
}

void MainWindow::hitungLuas()
{
    int index = pilihanRumus->currentIndex();
    float val1 = input1->text().toFloat();
    float val2 = input2->text().toFloat();
    float val3 = input3->text().toFloat();
    float hasil = 0;
    switch(index)
    {
    case 0:
        hasil = persegi(val1);
        break;
    case 1:
        hasil = persegiPanjang(val1,val2);
        break;
    case 2:
        hasil = segitiga(val1,val2);
        break;
    case 3:
        hasil = hitungLingkaran(val1);
        break;
    case 4:
        hasil = trapesium(val1,val2,val3);
        break;
    case 5:
        hasil = jajarGenjang(val1,val2);
        break;
    case 6:
        hasil = belahKetupat(val1,val2);
        break;
    case 7:
        hasil = layangan(val1,val2);
        break;
    }
    labelHasil->setText(QString::number(hasil));
}

float MainWindow::persegi(float sisi)
{
    return sisi*sisi;
}

float MainWindow::persegiPanjang(float panjang,float lebar)
{
    return panjang*lebar;
}

float MainWindow::segitiga(float alas,float tinggi)
{
    return (alas*tinggi)/2;
}

template<typename T>
T MainWindow::hitungLingkaran(T r)
{
    T sisa=std::fmod(r,static_cast<T>(7));
    if(std::abs(sisa)<0.0001)
    {
        T phi=22.0/7.0;
        return phi*r*r;
    }
    return static_cast<T>(3.14) * r * r;
}

float MainWindow::trapesium(float a,float b,float t)
{
    return ((a+b)*t)/2;
}

float MainWindow::jajarGenjang(float alas,float tinggi)
{
    return alas*tinggi;
}

float MainWindow::belahKetupat(float d1,float d2)
{
    return (d1*d2)/2;
}

float MainWindow::layangan(float d1,float d2)
{
    return (d1*d2)/2;
}
