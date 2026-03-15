#pragma once

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>

#include <QTableView>
#include <QTabWidget>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QFormLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QtCharts>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onActionConnect();
    void onPatientSelected(const QModelIndex &current, const QModelIndex &previous);
    void onDoctorSelected(const QModelIndex &current, const QModelIndex &previous);
    void onResearchSelected(const QModelIndex &current, const QModelIndex &previous);
    void onMedSelected(const QModelIndex &current, const QModelIndex &previous);
    void onEkgSelected(const QModelIndex &current, const QModelIndex &previous);

private:
    void loadPatientCard(const int recNo);
    void loadResearch(const int recNo);
    void loadEkg(const int recNo);
    void loadMed(const int recNo);
    void loadDoctorCard(const int recNo);

    void setupModels();
    void createMenuBar();
    void createTabs(QWidget *central);
    void fillEcgForAllPatients();

    QSqlDatabase db;

    // Menu
    QAction *actionConnect {nullptr};
    QTabWidget *tabs {nullptr};

    QSqlTableModel *doctorsModel {nullptr};

    // Doctor tab
    QTableView *doctorsView {nullptr};
    QLineEdit *doctorNameEdit {nullptr};
    QLineEdit *doctorDuty {nullptr};

    QSqlTableModel *medModel {nullptr};

    // Med tab
    QTableView *medView {nullptr};
    QLineEdit *medNameEdit {nullptr};

    QSqlTableModel *patientsModel {nullptr};

    // Patient tab
    QTableView *patientsView {nullptr};
    QLineEdit *patientNameEdit {nullptr};
    QLineEdit *birthdayEdit {nullptr};

    QSqlTableModel *researchModel {nullptr};

    // Research tab
    QTableView *researchView {nullptr};
    QLineEdit *doctorEdit {nullptr};
    QLineEdit *resDateEdit {nullptr};
    QLineEdit *diagEdit {nullptr};
    QLineEdit *ageEdit {nullptr};
    QPlainTextEdit *memoEdit {nullptr};

    QSqlTableModel *ekgModel {nullptr};

    // ECG tab
    QTableView *ekgView {nullptr};
    QPlainTextEdit *ekgText {nullptr};
    QChartView *ekgChartView {nullptr};
    QLineSeries *ekgSeries {nullptr};
    QChart *ekgChart {nullptr};
};
