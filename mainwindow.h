#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "opencv2/opencv.hpp"
#include "QFileDialog"
#include <filesystem>
#include <vector>
#include <iostream>
#include <QThread>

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


protected:
    std::string matToString(const cv::Mat &mat);
    std::string cameraMatrixToString(const cv::Mat &cameraMatrix);
    void showInLabel(const cv::Mat &img);
    std::string buildFolder(int type=0);

protected slots:
    void openSelectFile(int type=0);
    void openSelectTestFile();
    void runCalibration();
    void runTestImg();
private:
    Ui::MainWindow *ui;
    QString ImgPath = "";  // 矫正图路径
    int Rows = 0;          // 行点数
    int Cols = 0;          // 列点数
    QString baseFolder = "CalibrationImg";
    QString testBaseFolder = "testCalImg";
};
#endif // MAINWINDOW_H
