#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDateTime>
#include <QDir>

namespace fs = std::filesystem;


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->resize(QSize(1920, 1080));
    this->setWindowTitle("相机畸变矫正系统");
    this->setMinimumSize(QSize(1200, 800));

    ui->lineEdit_Rows->setValidator(new QIntValidator(1, 20, this));
    ui->lineEdit_Cols->setValidator(new QIntValidator(1, 20, this));

    QObject::connect(ui->btn_openFile, &QPushButton::clicked, this, &MainWindow::openSelectFile);
    QObject::connect(ui->btn_Run,      &QPushButton::clicked, this, &MainWindow::runCalibration);

    QObject::connect(ui->btn_openTestImg, &QPushButton::clicked, this, &MainWindow::openSelectTestFile);
    QObject::connect(ui->btn_runTestImg,  &QPushButton::clicked, this, &MainWindow::runTestImg);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::runTestImg(){
    // 1. 读取文件夹下的图片
    std::vector<std::string> images, imageNames;   // 完整路径， 图片名
    std::string folder_path = ui->lineEdit_imgTest->text().toStdString();

    try{
        for (const auto& entry : fs::directory_iterator(folder_path)){
            if (entry.path().extension() == ".jpg" || entry.path().extension() == ".bmp" || entry.path().extension() == ".bmp"
                || entry.path().extension() == ".jpeg "){
                images.push_back(entry.path().string());
                imageNames.push_back(entry.path().filename().string());
            }
        }
    }catch(const fs::filesystem_error& e){
        ui->textEdit->append("文件系统错误:" + QString::fromStdString(e.what()));
        return;
    }

    if (images.empty()){
        ui->textEdit->append(QString::fromStdString(folder_path) + ": 文件夹中未找到符合类型的图像...");
        return;
    }

    // 2.加载保存的参数进行测试
    cv::Mat cameraMatrix, distCoeffs;

    cv::FileStorage fs_read("camera_calibration.xml", cv::FileStorage::READ);
    if (fs_read.isOpened()) {
        fs_read["camera_matrix"] >> cameraMatrix;
        fs_read["distortion_coefficients"] >> distCoeffs;

        fs_read.release();
    }else{
        ui->textEdit->append("加载相机参数失败...");
        return;
    }

    // 3、循环
    cv::Size imageSize;
    std::string testImgSavePath = buildFolder(1);   // 建立文件夹
    int num = 0;
    for (const auto& image_path: images){
        cv::Mat img = cv::imread(image_path);
        if (img.empty()) continue;

        imageSize = img.size();
        // 计算新的相机矩阵和有效像素矩阵
        cv::Mat newCameraMatrix = cv::getOptimalNewCameraMatrix(cameraMatrix,distCoeffs,
                                                                imageSize, 1, imageSize
                                                                );

        cv::Mat dst;
        cv::undistort(img, dst, cameraMatrix, distCoeffs, newCameraMatrix);
        showInLabel(dst);
        std::string saveImgFullPaht = testImgSavePath +"//" + imageNames[num];
        cv::imwrite( saveImgFullPaht, dst);
        num++;

    }

    ui->textEdit->append("测试完成...");
}


void MainWindow::runCalibration(){

    if (ui->lineEdit_Rows->text() == "" || ui->lineEdit_Cols->text() == "")
    {
        ui->textEdit->append("行角点或列角点未正确设置...");
        return;
    }

    // 1.设置棋盘格参数
    cv::Size chessBoardSize(ui->lineEdit_Rows->text().toInt(),
                            ui->lineEdit_Cols->text().toInt()); // 棋盘格的内角点个数 (width, height)
    float squareSize = 1.0f;  // 棋盘格每个方格的实际大小

    // 2.准备棋盘格的世界坐标系坐标（假设z=0）
    std::vector<cv::Point3f> objp;
    for(int i = 0; i < chessBoardSize.height; i++){
        for(int j = 0; j < chessBoardSize.width; j++){
            objp.push_back(cv::Point3f(j * squareSize, i * squareSize, 0));
        }
    }

    // 3.用于存储所有图像的世界坐标和图像坐标系点
    std::vector<std::vector<cv::Point3f>> objpoints;   // 世界坐标系中的点
    std::vector<std::vector<cv::Point2f>> imgpoints;   // 图像坐标系中的点

    // 4.获取所有棋盘格路径
    std::vector<std::string> images, imageNames;   // 完整路径， 图片名
    std::string folder_path = ui->lineEdit_ImgPath->text().toStdString();

    try{
        for (const auto& entry : fs::directory_iterator(folder_path)){
            std::string imgType = ui->comboBox->currentText().toStdString();
            if (entry.path().extension() == imgType){
                images.push_back(entry.path().string());
                imageNames.push_back(entry.path().filename().string());
            }
        }
    }catch(const fs::filesystem_error& e){

        ui->textEdit->append("文件系统错误:" + QString::fromStdString(e.what()));
        return;
    }

    if (images.empty()){
        ui->textEdit->append(QString::fromStdString(folder_path) + ": 文件夹中未找到符合类型的图像...");
        return;
    }

    cv::Size imageSize;
    // 5.处理每张图像
    int num = 0;
    std::string calImgSavePath = buildFolder();   // 建立文件夹

    for (const auto& image_path : images){
        cv::Mat img = cv::imread(image_path);
        if (img.empty()){
            ui->textEdit->append("无法读取" + QString::fromStdString(image_path));
            continue;
        }

        cv::Mat gray;
        cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
        imageSize = gray.size();

        // 检测棋盘格角点
        std::vector<cv::Point2f> corners;
        bool ret = cv::findChessboardCorners(gray, chessBoardSize, corners);
        if (ret){
            //提高角点检测精度
            cv::cornerSubPix(gray, corners, cv::Size(11, 11), cv::Size(-1, -1), cv::TermCriteria(cv::TermCriteria::EPS
                                                                                                     + cv::TermCriteria::MAX_ITER, 30, 0.001));
            objpoints.push_back(objp);
            imgpoints.push_back(corners);

            //绘制角点进行可视化
            cv::drawChessboardCorners(img, chessBoardSize, corners, ret);
            showInLabel(img);
            std::string saveImgFullPaht = calImgSavePath +"//" + imageNames[num];
            cv::imwrite( saveImgFullPaht, img);

        }else{
            ui->textEdit->append("未能在图像中找到棋盘格角点：" +QString::fromStdString(image_path));
        }
        num++;
    }

    if (objpoints.size() == 0){
        ui->textEdit->append("角点查找失败...");
        return;
    }
    // 6. 执行标定
    cv::Mat cameraMatrix, distCoeffs;
    std::vector<cv::Mat> rvecs, tvecs;

    double rms = cv::calibrateCamera(objpoints, imgpoints, imageSize,
                                     cameraMatrix, distCoeffs, rvecs, tvecs);

    { // 显示
        ui->textEdit->append("标定重投影误差：" + QString::number(rms));
        ui->textEdit->append("Camera matrix:");
        ui->textEdit->append(QString::fromStdString(cameraMatrixToString(cameraMatrix)));
        ui->textEdit->append("Distortion coefficients:");
        ui->textEdit->append(QString::fromStdString(matToString(distCoeffs)));
    }

    // // *************** 计算重投影误差 ****************
    // double totalAvgErr = 0;
    // std::vector<cv::Point2f>  imagePoint2;
    // for (size_t i = 0; i < objpoints.size(); ++i){
    //     std::vector<cv::Point3f> obj = objpoints[i];
    //     std::vector<cv::Point2f> img = imgpoints[i];

    //     cv::solvePnP(obj, img, cameraMatrix, distCoeffs, rvecs[i], tvecs[i]);
    //     cv::projectPoints(obj, rvecs[i], tvecs[i], cameraMatrix, distCoeffs, imagePoint2);

    //     // 计算新的投影误差
    //     double err = cv::norm(img, imagePoint2, cv::NORM_L2);

    //     int n = obj.size();
    //     totalAvgErr += err * err / n;
    // }

    // totalAvgErr = std::sqrt(totalAvgErr / objpoints.size());
    // ui->textEdit->append("wucha:"+ QString::number(totalAvgErr));

    // 7.保存内存和畸变系数到文件
    cv::FileStorage fs("camera_calibration.xml", cv::FileStorage::WRITE);
    fs << "camera_matrix"  << cameraMatrix;
    fs << "distortion_coefficients" << distCoeffs;
    fs.release();
}


void MainWindow::openSelectFile(int type){

    QString selectedFile;

    selectedFile = QFileDialog::getExistingDirectory(
        this,                   // 父窗口
        u8"Select Files",          // 对话框标题
        "./",                   // 起始目录，默认为当前工作目录
        QFileDialog::ShowDirsOnly  // 选项，仅显示文件夹
        );

    if (!selectedFile.isEmpty()) {
        if (type == 0)
            ui->lineEdit_ImgPath->setText(selectedFile);
        else
            ui->lineEdit_imgTest->setText(selectedFile);
    }
}

void MainWindow::openSelectTestFile()
{
    openSelectFile(1);
}


std::string MainWindow::cameraMatrixToString(const cv::Mat& cameraMatrix) {
    std::stringstream ss;
    ss << cameraMatrix;
    return ss.str();
}

std::string MainWindow::matToString(const cv::Mat& mat) {
    std::stringstream ss;
    ss << mat;
    return ss.str();
}


std::string MainWindow::buildFolder(int type){

    QDir dir;
    QString folderPath;

    QDateTime currentTime = QDateTime::currentDateTime();

    if (type == 0)
        folderPath = this->baseFolder + "_" + currentTime.toString("yyyyMMdd_hhmmss");
    else
        folderPath = this->testBaseFolder + "_" + currentTime.toString("yyyyMMdd_hhmmss");

    QString returnFilePath;
    if (type == 0)
        returnFilePath = ui->lineEdit_ImgPath->text() + "//" + folderPath;
    else
        returnFilePath = ui->lineEdit_imgTest->text() + "//" + folderPath;
    // 创建文件夹
    if (dir.mkpath(returnFilePath)) {
    }
    ui->textEdit->append(returnFilePath);
    return returnFilePath.toStdString();
}


void MainWindow::showInLabel(const cv::Mat &img){
    cv::cvtColor(img, img, cv::COLOR_BGR2RGB);
    QImage rawImage = QImage((uchar*)(img.data),img.cols,img.rows,img.step,QImage::Format_RGB888);
    QImage resizedImage = rawImage.scaled(ui->LabelImg->width(), ui->LabelImg->height(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->LabelImg->setPixmap(QPixmap::fromImage(resizedImage));
    // 延时0.5秒
    QApplication::processEvents();
    QThread::msleep(1000);
}
