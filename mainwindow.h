//Student Number: 25013335
//Stdent Name: Phumudzo
//Student SurName: Matshaya

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QTableView>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // column index constants
    static const int COL_AUTHOR  = 0;
    static const int COL_YEAR    = 1;
    static const int COL_TITLE   = 2;
    static const int COL_JOURNAL = 3;
    static const int COL_VOLUME  = 4;
    static const int COL_ISSUE   = 5;
    static const int COL_PAGES   = 6;

private slots:
    void addRecord();
    void removeRecord();
    void applyFilter();
    void clearFilter();
    void onDataChanged(const QModelIndex &topLeft,
                       const QModelIndex &bottomRight);

private:
    void setupModel();
    void setupView();
    void setupLeftPanel();
    void applyRowColour(int row);
    void applyRowColours();

    // model & view
    QStandardItemModel    *m_model;
    QSortFilterProxyModel *m_proxy;
    QTableView            *m_view;

    // input fields
    QLineEdit *m_authorEdit;
    QSpinBox  *m_yearSpin;
    QLineEdit *m_titleEdit;
    QLineEdit *m_journalEdit;
    QSpinBox  *m_volumeSpin;
    QSpinBox  *m_issueSpin;
    QLineEdit *m_pagesEdit;

    // filter fields
    QComboBox *m_filterColumnCombo;
    QLineEdit *m_filterEdit;

    // buttons
    QPushButton *m_addBtn;
    QPushButton *m_removeBtn;
    QPushButton *m_findBtn;
    QPushButton *m_resetBtn;
};

#endif // MAINWINDOW_H