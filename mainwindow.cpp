//Student Number: 25013335
//Stdent Name: Phumudzo
//Student SurName: Matshaya

#include "mainwindow.h"
#include "validatingdelegate.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Journals");
    setupModel();
    setupView();

    QWidget     *central    = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    setupLeftPanel();

    mainLayout->addWidget(findChild<QGroupBox*>("inputGroup"), 0);
    mainLayout->addWidget(m_view, 1);

    setCentralWidget(central);
    resize(1000, 550);
}

MainWindow::~MainWindow() {}

// Model
void MainWindow::setupModel()
{
    m_model = new QStandardItemModel(0, 7, this);
    m_model->setHorizontalHeaderLabels(
        {"Author","Year","Title","Journal","Volume","Issue","Pages"});

    m_proxy = new QSortFilterProxyModel(this);
    m_proxy->setSourceModel(m_model);
    m_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);

    connect(m_model, &QStandardItemModel::dataChanged,
            this,    &MainWindow::onDataChanged);
}

// View

void MainWindow::setupView()
{
    m_view = new QTableView(this);
    m_view->setModel(m_proxy);
    m_view->setSortingEnabled(true);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked);

    // force dark text so it is visible on all backgrounds
    m_view->setStyleSheet(
        "QTableView { color: #2c3e50; background: white; }"
        "QTableView::item { color: #2c3e50; }"
        "QTableView::item:selected { background: #3498db; color: white; }"
        "QHeaderView::section { background: #2c3e50; color: white; "
        "padding: 6px; font-weight: bold; }");

    // Qestion 4: attach validating delegate for inline edit validation
    m_view->setItemDelegate(new ValidatingDelegate(m_view));
}

//Left panel

void MainWindow::setupLeftPanel()
{
    // Input fields
    m_authorEdit  = new QLineEdit;
    m_titleEdit   = new QLineEdit;
    m_journalEdit = new QLineEdit;
    m_pagesEdit   = new QLineEdit;
    m_pagesEdit->setPlaceholderText("e.g. 12-15");

    // year capped at current real year
    m_yearSpin = new QSpinBox;
    m_yearSpin->setRange(1000, QDate::currentDate().year());
    m_yearSpin->setValue(QDate::currentDate().year());

    m_volumeSpin = new QSpinBox;
    m_volumeSpin->setRange(1, 9999);

    m_issueSpin = new QSpinBox;
    m_issueSpin->setRange(1, 9999);

    m_addBtn    = new QPushButton("Add");
    m_removeBtn = new QPushButton("Remove");

    connect(m_addBtn,    &QPushButton::clicked, this, &MainWindow::addRecord);
    connect(m_removeBtn, &QPushButton::clicked, this, &MainWindow::removeRecord);

    QFormLayout *form = new QFormLayout;
    form->addRow("Author:",  m_authorEdit);
    form->addRow("Year:",    m_yearSpin);
    form->addRow("Title:",   m_titleEdit);
    form->addRow("Journal:", m_journalEdit);
    form->addRow("Volume:",  m_volumeSpin);
    form->addRow("Issue:",   m_issueSpin);
    form->addRow("Pages:",   m_pagesEdit);

    QHBoxLayout *btnRow = new QHBoxLayout;
    btnRow->addWidget(m_addBtn);
    btnRow->addWidget(m_removeBtn);

    //Filter fields
    // user selects which field to filter — no hardcoding
    m_filterColumnCombo = new QComboBox;
    m_filterColumnCombo->addItem("Author",  COL_AUTHOR);
    m_filterColumnCombo->addItem("Year",    COL_YEAR);
    m_filterColumnCombo->addItem("Title",   COL_TITLE);
    m_filterColumnCombo->addItem("Journal", COL_JOURNAL);
    m_filterColumnCombo->addItem("Volume",  COL_VOLUME);
    m_filterColumnCombo->addItem("Issue",   COL_ISSUE);
    // Pages excluded per assignment spec

    m_filterEdit = new QLineEdit;
    m_filterEdit->setPlaceholderText("Wildcard e.g. *Smith* or Sm?th");

    m_findBtn  = new QPushButton("Find");
    m_resetBtn = new QPushButton("Reset");

    connect(m_findBtn,  &QPushButton::clicked, this, &MainWindow::applyFilter);
    connect(m_resetBtn, &QPushButton::clicked, this, &MainWindow::clearFilter);

    QFormLayout *filterForm = new QFormLayout;
    filterForm->addRow("Field:",    m_filterColumnCombo);
    filterForm->addRow("Wildcard:", m_filterEdit);

    QHBoxLayout *filterBtnRow = new QHBoxLayout;
    filterBtnRow->addWidget(m_findBtn);
    filterBtnRow->addWidget(m_resetBtn);

    // Assemble group box
    QGroupBox   *inputGroup  = new QGroupBox("Record Details", this);
    inputGroup->setObjectName("inputGroup");
    QVBoxLayout *groupLayout = new QVBoxLayout(inputGroup);
    groupLayout->addLayout(form);
    groupLayout->addLayout(btnRow);
    groupLayout->addSpacing(10);
    groupLayout->addLayout(filterForm);
    groupLayout->addLayout(filterBtnRow);
    groupLayout->addStretch();

    inputGroup->setFixedWidth(230);
}

// Row colouring — if/else as per assignment spec

void MainWindow::applyRowColour(int row)
{
    // null check — prevents crash if item doesn't exist yet
    if (!m_model->item(row, COL_YEAR))
        return;

    int currentYear = QDate::currentDate().year();
    int year        = m_model->item(row, COL_YEAR)->text().toInt();

    QColor colour;

    if (year < currentYear - 10)
    {
        // strictly older than 10 years — RED
        colour = QColor(255, 180, 180);
    }
    else if (year >= currentYear - 5)
    {
        // within last 5 years — GREEN
        colour = QColor(180, 255, 180);
    }
    else
    {
        // between 5 and 10 years — no highlight
        colour = QColor(Qt::white);
    }

    // apply background and force dark text for visibility
    for (int col = 0; col < m_model->columnCount(); ++col)
    {
        if (m_model->item(row, col))
        {
            m_model->item(row, col)->setBackground(colour);
            m_model->item(row, col)->setForeground(QColor("#2c3e50"));
        }
    }
}

void MainWindow::applyRowColours()
{
    for (int row = 0; row < m_model->rowCount(); ++row)
        applyRowColour(row);
}

// Slots

void MainWindow::addRecord()
{
    int year        = m_yearSpin->value();
    int currentYear = QDate::currentDate().year();

    // *Year validation*
    if (year > currentYear)
    {
        QMessageBox::warning(this, "Invalid Year",
                             QString("Year %1 has not been reached yet.\n"
                                     "Please enter a year up to %2.")
                                 .arg(year).arg(currentYear));
        return;
    }

    // * Author validation
    // letters, spaces, hyphens only e.g. "SZ Mbanjwa-Mhlana"
    QRegularExpression authorRx("^[A-Za-z]+([ \\-][A-Za-z]+)*$");
    if (!authorRx.match(m_authorEdit->text().trimmed()).hasMatch())
    {
        QMessageBox::warning(this, "Invalid Author",
                             "Author must contain letters, spaces and hyphens only.\n\n"
                             "Allowed:  SZ Mbanjwa-Mhlana\n"
                             "Rejected: John123  or  John@Doe");
        return;
    }

    // * Title validation*
    // each word must be PURELY alphabetic OR PURELY numeric — no mixing
    // "Deep Learning" ✅   "Volume 3" ✅
    // "3D Printing"   ❌   "H2O"      ❌
    QRegularExpression wordRx(
        "^([A-Za-z]+|[0-9]+)(\\s([A-Za-z]+|[0-9]+))*$");
    if (!wordRx.match(m_titleEdit->text().trimmed()).hasMatch())
    {
        QMessageBox::warning(this, "Invalid Title",
                             "Each word must be purely alphabetic OR purely numeric.\n\n"
                             "Allowed:  'Deep Learning'  or  'Volume 3'\n"
                             "Rejected: '3D Printing'   or  'H2O'");
        return;
    }

    // * Journal validation
    // same rules as title
    if (!wordRx.match(m_journalEdit->text().trimmed()).hasMatch())
    {
        QMessageBox::warning(this, "Invalid Journal Name",
                             "Each word must be purely alphabetic OR purely numeric.\n\n"
                             "Allowed:  'Nature'  or  'IEEE 3'\n"
                             "Rejected: '3D Journal'  or  'H2O Science'");
        return;
    }

    // * Pages validation *
    // "12-15" or "121 - 155" ( only checked if not empty)
    QRegularExpression pagesRx("^[0-9]+\\s*-\\s*[0-9]+$");
    if (!m_pagesEdit->text().trimmed().isEmpty() &&
        !pagesRx.match(m_pagesEdit->text().trimmed()).hasMatch())
    {
        QMessageBox::warning(this, "Invalid Pages",
                             "Pages must be in the format:\n"
                             "  12-15   or   121 - 155");
        return;
    }

    //Add to model
    QList<QStandardItem*> row;
    row << new QStandardItem(m_authorEdit->text().trimmed())
        << new QStandardItem(QString::number(m_yearSpin->value()))
        << new QStandardItem(m_titleEdit->text().trimmed())
        << new QStandardItem(m_journalEdit->text().trimmed())
        << new QStandardItem(QString::number(m_volumeSpin->value()))
        << new QStandardItem(QString::number(m_issueSpin->value()))
        << new QStandardItem(m_pagesEdit->text().trimmed());

    m_model->appendRow(row);
    applyRowColour(m_model->rowCount() - 1);

    //Clear inputs
    m_authorEdit->clear();
    m_titleEdit->clear();
    m_journalEdit->clear();
    m_pagesEdit->clear();
    m_yearSpin->setValue(QDate::currentDate().year());
    m_volumeSpin->setValue(1);
    m_issueSpin->setValue(1);
}

void MainWindow::removeRecord()
{
    QModelIndexList selected = m_view->selectionModel()->selectedRows();
    if (selected.isEmpty())
    {
        QMessageBox::information(this, "Remove", "Please select a row first.");
        return;
    }
    int sourceRow = m_proxy->mapToSource(selected.first()).row();
    m_model->removeRow(sourceRow);
}

void MainWindow::applyFilter()
{
    int col = m_filterColumnCombo->currentData().toInt();
    m_proxy->setFilterKeyColumn(col);

    // convert wildcard to regex
    // * = any number of characters
    // ? = exactly one character
    QString pattern = m_filterEdit->text();
    pattern = QRegularExpression::escape(pattern);
    pattern.replace("\\*", ".*");
    pattern.replace("\\?", ".");

    m_proxy->setFilterRegularExpression(
        QRegularExpression(pattern,
                           QRegularExpression::CaseInsensitiveOption));
}

void MainWindow::clearFilter()
{
    m_filterEdit->clear();
    m_proxy->setFilterRegularExpression(QRegularExpression());
}

void MainWindow::onDataChanged(const QModelIndex &topLeft,
                               const QModelIndex &bottomRight)
{
    // bounds check — prevents crash on invalid index
    for (int row = topLeft.row(); row <= bottomRight.row(); ++row)
        if (row >= 0 && row < m_model->rowCount())
            applyRowColour(row);
}