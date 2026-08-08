#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QFileDialog>
#include <QStyle>
#include <QSlider>
#include <QLabel>
#include <QTime>
#include <QListWidget>
#include "background.h"
#include <QSystemTrayIcon>
#include "userdata.h"



QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private slots:
    void  durationChanged(qint64 duration);

    void positionChanged(qint64 duration);

    void on_actionOpen_triggered();

    void on_horizontalSlider_Duration_valueChanged(int value);

    void on_pushButton_Play_Pause_clicked();

    void on_pushButton_Stop_clicked();

    void on_pushButton_Volume_clicked();

    void on_horizontalSlider_Volume_valueChanged(int value);

    void on_pushButton_Seek_Backward_clicked();

    void on_pushButton_Seek_Forward_clicked();

    void on_speed_ComboBox_currentTextChanged(const QString &arg1);

    void on_actionCustom_Background_triggered();

    void on_actionChoose_Background_triggered();

    void on_actionQt_triggered();

    void on_actionDeveloper_triggered();

    void on_actionC_triggered();

    void on_actionPlay_List_triggered();

    void on_add_PlayList_clicked();

    void on_PlayList_itemClicked(QListWidgetItem * item);

    void on_actionExit_triggered();

    void on_actionProject_triggered();

    void on_actionLock_triggered();

    void on_unLock_clicked();

    void on_actionShow_Background_triggered();

    void on_actionFull_Screen_triggered();

    void on_actionDefault_Background_triggered();

private:
    Ui::MainWindow *ui;
    QMediaPlayer* Player;
    QVideoWidget* Video;
    QAudioOutput* Audio;
    qint64 mDuration;
    bool IS_Paused = true;
    bool IS_Muted = false;
    bool userIsSeeking = false;
    QPixmap bg;
    QWidget *floatingWidget;
    QSystemTrayIcon* msg;
    UserData *data;


protected:
    void updateDuration(qint64 duration);
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void video();
    void keyPressEvent(QKeyEvent *event) override;

};
#endif // MAINWINDOW_H
