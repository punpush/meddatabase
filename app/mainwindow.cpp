#include <QSqlQuery>
#include <QFileDialog>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFormLayout>
#include <QLineEdit>
#include <QMenuBar>

#include "mainwindow.h"
#include "ekggenerator.h"

void MainWindow::fillEcgForAllPatients()
{
    if (!db.isOpen())
        return;

    QSqlQuery q(db);
    q.exec("SELECT REC_NO FROM PATIENTS");

    QSqlQuery check(db);
    QSqlQuery insert(db);

    insert.prepare(
        "INSERT INTO ECG (REC_NO, N_ECG, LEN_RR, REF_START, TIME_ECG, DATA_ECG) "
        "VALUES (?, ?, ?, ?, ?, ?)"
    );

    while (q.next()) {
        int recNo = q.value(0).toInt();

        check.prepare("SELECT COUNT(*) FROM ECG WHERE REC_NO = ?");
        check.addBindValue(recNo);
        check.exec();
        check.next();

        if (check.value(0).toInt() > 0)
            continue;

        auto ecg = generateEkgString(1500, 250.0);
        insert.addBindValue(recNo);
        insert.addBindValue("ECG1");
        insert.addBindValue("0.8");
        insert.addBindValue("0");
        insert.addBindValue("12:00:00");
        insert.addBindValue(ecg);

        insert.exec();
    }
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    createMenuBar();

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    createTabs(central);
}

MainWindow::~MainWindow() = default;

void MainWindow::onActionConnect()
{
    auto path = QFileDialog::getOpenFileName(
        this,
        "Open DB",
        "",
        "SQLite (*.sqlite *.db)"
    );

    if (path.isEmpty())
        return;

    if (db.isOpen())
        db.close();

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open()) {
        QMessageBox::critical(this, "Error", "Cannot open database");
        return;
    }

    setupModels();
}

void MainWindow::setupModels()
{
    {
        patientsModel = new QSqlTableModel(this, db);
        patientsModel->setTable("PATIENTS");
        patientsModel->select();

        patientsView->setModel(patientsModel);
        patientsView->setSelectionBehavior(QAbstractItemView::SelectRows);
        patientsView->setSelectionMode(QAbstractItemView::SingleSelection);

        connect(
            patientsView->selectionModel(),
            &QItemSelectionModel::currentRowChanged,
            this,
            &MainWindow::onPatientSelected
        );
    }

    {
        doctorsModel = new QSqlTableModel(this, db);
        doctorsModel->setTable("DOCTORS");
        doctorsModel->select();

        doctorsView->setModel(doctorsModel);
        doctorsView->setSelectionBehavior(QAbstractItemView::SelectRows);
        doctorsView->setSelectionMode(QAbstractItemView::SingleSelection);

        connect(
            doctorsView->selectionModel(),
            &QItemSelectionModel::currentRowChanged,
            this,
            &MainWindow::onDoctorSelected
        );
    }

    {
        medModel = new QSqlTableModel(this, db);
        medModel->setTable("MED");
        medModel->select();

        medView->setModel(medModel);
        medView->setSelectionBehavior(QAbstractItemView::SelectRows);
        medView->setSelectionMode(QAbstractItemView::SingleSelection);

        connect(
            medView->selectionModel(),
            &QItemSelectionModel::currentRowChanged,
            this,
            &MainWindow::onMedSelected
        );
    }

    {
        researchModel = new QSqlTableModel(this, db);
        researchModel->setTable("RESEARCH");
        researchModel->select();

        researchView->setModel(researchModel);
        researchView->setSelectionBehavior(QAbstractItemView::SelectRows);
        researchView->setSelectionMode(QAbstractItemView::SingleSelection);

        connect(
            researchView->selectionModel(),
            &QItemSelectionModel::currentRowChanged,
            this,
            &MainWindow::onResearchSelected
        );
    }

    {
        ekgModel = new QSqlTableModel(this, db);
        ekgModel->setTable("ECG");
        ekgModel->select();

        ekgView->setModel(ekgModel);
        ekgView->setSelectionBehavior(QAbstractItemView::SelectRows);
        ekgView->setSelectionMode(QAbstractItemView::SingleSelection);

        connect(
            ekgView->selectionModel(),
            &QItemSelectionModel::currentRowChanged,
            this,
            &MainWindow::onEkgSelected
        );
    }
}

void MainWindow::onPatientSelected(
    const QModelIndex &current,
    const QModelIndex &
)
{
    if (!current.isValid())
        return;

    int recNoCol = patientsModel->fieldIndex("REC_NO");
    int recNo = patientsModel->data(
                                 patientsModel->index(current.row(), recNoCol)
                                 ).toInt();

    loadPatientCard(recNo);
}

void MainWindow::onDoctorSelected(
    const QModelIndex &current,
    const QModelIndex &previous
)
{
    if (!current.isValid())
        return;

    int recNoCol = doctorsModel->fieldIndex("REC_NO");
    int recNo = doctorsModel->data(
                                 doctorsModel->index(current.row(), recNoCol)
                                 ).toInt();

    loadDoctorCard(recNo);
}

void MainWindow::onResearchSelected(
    const QModelIndex &current,
    const QModelIndex &previous
)
{
    if (!current.isValid())
        return;

    int recNoCol = researchModel->fieldIndex("REC_NO");
    int recNo = researchModel->data(
                                researchModel->index(current.row(), recNoCol)
                                ).toInt();

    loadResearch(recNo);
}

void MainWindow::onMedSelected(
    const QModelIndex &current,
    const QModelIndex &previous
)
{
    if (!current.isValid())
        return;

    int recNoCol = medModel->fieldIndex("N");
    int recNo = medModel->data(
                            medModel->index(current.row(), recNoCol)
                            ).toInt();

    loadMed(recNo);
}

void MainWindow::onEkgSelected(
    const QModelIndex &current,
    const QModelIndex &previous
)
{
    if (!current.isValid())
        return;

    int recNoCol = ekgModel->fieldIndex("REC_NO");
    int recNo = ekgModel->data(
                            ekgModel->index(current.row(), recNoCol)
                            ).toInt();

    loadEkg(recNo);
}

void MainWindow::loadPatientCard(const int recNo)
{
    QSqlQuery q(db);
    q.prepare("SELECT NAME, BIRTHDAY FROM PATIENTS WHERE REC_NO = ?");
    q.addBindValue(recNo);
    q.exec();
    if (!q.next())
        return;

    patientNameEdit->setText(q.value(0).toString());
    birthdayEdit->setText(q.value(1).toString());
}

void MainWindow::loadResearch(const int recNo)
{
    QSqlQuery q(db);
    q.prepare("SELECT DOCTOR, RES_DATE, DIAG, MEMO, AGE FROM RESEARCH WHERE REC_NO = ?");
    q.addBindValue(recNo);
    q.exec();
    if (!q.next())
        return;

    doctorEdit->setText(q.value(0).toString());
    resDateEdit->setText(q.value(1).toString());
    diagEdit->setText(q.value(2).toString());
    memoEdit->setPlainText(q.value(3).toString());
    ageEdit->setText(q.value(4).toString());
}

void MainWindow::loadEkg(const int recNo)
{
    QSqlQuery q(db);
    q.prepare("SELECT DATA_ECG FROM ECG WHERE REC_NO = ?");
    q.addBindValue(recNo);
    q.exec();

    if (!q.next()) {
        ekgText->setPlainText("Нет данных ЭКГ");
        return;
    }

    auto raw = q.value(0).toString();
    auto values = parseEkgString(raw);

    QString preview;
    for (int i = 0; i < qMin(values.size(), 100); ++i)
        preview += QString::number(values[i], 'f', 3) + " ";

    ekgText->setPlainText(preview);

    ekgSeries->clear();
    for (int i = 0; i < values.size(); ++i)
        ekgSeries->append(i, values[i]);

    ekgChartView->chart()->axisX()->setRange(0, values.size());
    ekgChartView->chart()->axisY()->setRange(-2, 3);
}

void MainWindow::loadMed(const int recNo)
{
    QSqlQuery q(db);
    q.prepare("SELECT NAME FROM MED WHERE N = ?");
    q.addBindValue(QString::number(recNo));
    q.exec();

    if (!q.next())
        return;

    medNameEdit->setText(q.value(0).toString());
}

void MainWindow::loadDoctorCard(const int recNo)
{
    QSqlQuery query(db);
    query.prepare("SELECT NAME, DUTY FROM DOCTORS WHERE REC_NO = ?");
    query.addBindValue(recNo);
    query.exec();
    if (!query.next())
        return;

    doctorNameEdit->setText(query.value(0).toString());
    doctorDuty->setText(query.value(1).toString());
}

void MainWindow::createMenuBar()
{
    auto *bar = new QMenuBar(this);

    auto *menuFile = new QMenu("File", bar);
    actionConnect = new QAction("Connect", this);
    menuFile->addAction(actionConnect);
    bar->addMenu(menuFile);
    setMenuBar(bar);

    connect(
        actionConnect,
        &QAction::triggered,
        this, [this]()
        {
            onActionConnect();
        }
    );
}

void MainWindow::createTabs(QWidget *central)
{
    tabs = new QTabWidget(this);
    auto mainLayout = new QFormLayout(central);

    mainLayout->addWidget(tabs);

    {
        auto *tabPatient = new QWidget(this);
        auto *colLayout = new QHBoxLayout(tabPatient);

        auto *formPatient = new QFormLayout(tabPatient);
        patientsView = new QTableView(tabPatient);

        colLayout->addLayout(formPatient);
        colLayout->addWidget(patientsView);

        patientNameEdit = new QLineEdit(this);
        birthdayEdit = new QLineEdit(this);

        formPatient->addRow("Имя:", patientNameEdit);
        formPatient->addRow("Дата рождения:", birthdayEdit);

        tabs->addTab(tabPatient, "Пациент");
    }

    {
        auto *tabResearch = new QWidget(this);
        auto *colLayout = new QHBoxLayout(tabResearch);

        auto *formResearch = new QFormLayout(tabResearch);
        researchView = new QTableView(tabResearch);

        colLayout->addLayout(formResearch);
        colLayout->addWidget(researchView);

        doctorEdit = new QLineEdit(this);
        resDateEdit = new QLineEdit(this);
        diagEdit = new QLineEdit(this);
        ageEdit = new QLineEdit(this);
        memoEdit = new QPlainTextEdit(this);

        formResearch->addRow("Врач:", doctorEdit);
        formResearch->addRow("Дата:", resDateEdit);
        formResearch->addRow("Диагноз:", diagEdit);
        formResearch->addRow("Возраст:", ageEdit);
        formResearch->addRow("Комментарий:", memoEdit);

        tabs->addTab(tabResearch, "Исследование");
    }

    {
        auto *tabEkg = new QWidget(this);
        auto *colLayout = new QHBoxLayout(tabEkg);

        auto *layoutEkg = new QFormLayout(tabEkg);
        ekgView = new QTableView(tabEkg);

        colLayout->addLayout(layoutEkg);
        colLayout->addWidget(ekgView);

        ekgText = new QPlainTextEdit(tabEkg);

        ekgSeries = new QLineSeries();
        ekgChart = new QChart();
        ekgChart->addSeries(ekgSeries);
        ekgChart->createDefaultAxes();
        ekgChart->setTitle("ЭКГ");

        ekgChartView = new QChartView(ekgChart);
        ekgChartView->setRenderHint(QPainter::Antialiasing);

        layoutEkg->addRow("Данные ЭКГ:", ekgText);
        layoutEkg->addRow("График ЭКГ:", ekgChartView);

        tabs->addTab(tabEkg, "ЭКГ");
    }

    {
        auto *tabDoctors = new QWidget(this);
        auto *colLayout = new QHBoxLayout(tabDoctors);

        auto *layoutDoctors = new QFormLayout(tabDoctors);
        doctorsView = new QTableView(this);

        colLayout->addLayout(layoutDoctors);
        colLayout->addWidget(doctorsView);

        doctorNameEdit = new QLineEdit(this);
        doctorDuty = new QLineEdit(this);

        layoutDoctors->addRow("Имя:", doctorNameEdit);
        layoutDoctors->addRow("Должность:", doctorDuty);

        tabs->addTab(tabDoctors, "Врачи");
    }

    {
        auto *tabMed = new QWidget(this);
        auto *colLayout = new QHBoxLayout(tabMed);

        auto *layoutMed = new QFormLayout(tabMed);
        medView = new QTableView(this);

        colLayout->addLayout(layoutMed);
        colLayout->addWidget(medView);

        medNameEdit = new QLineEdit(this);
        layoutMed->addRow("Наименование:", medNameEdit);

        tabs->addTab(tabMed, "Медикаменты");
    }
}
