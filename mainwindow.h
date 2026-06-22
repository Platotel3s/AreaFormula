#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFontComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <qcombobox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void gantiRumus(int index);
    void hitungLuas();

private:
    QComboBox *pilihanRumus;
    QLineEdit *input1;
    QLineEdit *input2;
    QLineEdit *input3;
    QPushButton *tombolHitung;
    QLabel *labelHasil;

    float persegi(float sisi);
    float persegiPanjang(float panjang,float lebar);
    float segitiga(float alas,float tinggi);
    template<typename T>
    T hitungLingkaran(T);
    float trapesium(float panjangSatu,float panjangDua,float tinggi);
    float jajarGenjang(float alas,float tinggi);
    float belahKetupat(float diagonalSatu,float diagonalDua);
    float layangan(float diagonalSatu,float diagonalDua);
};

#endif

