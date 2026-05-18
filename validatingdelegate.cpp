//Student Number: 25013335
//Stdent Name: Phumudzo
//Student SurName: Matshaya

#include "validatingdelegate.h"
#include "mainwindow.h"
#include <QLineEdit>
#include <QSpinBox>
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include <QDate>

ValidatingDelegate::ValidatingDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *ValidatingDelegate::createEditor(QWidget *parent,
                                          const QStyleOptionViewItem &option,
                                          const QModelIndex &index) const
{
    switch (index.column())
    {
    case MainWindow::COL_AUTHOR:
    {
        QLineEdit *editor = new QLineEdit(parent);
        QRegularExpression rx("^[A-Za-z]+([ \\-][A-Za-z]+)*$");
        editor->setValidator(new QRegularExpressionValidator(rx, editor));
        return editor;
    }
    case MainWindow::COL_TITLE:
    case MainWindow::COL_JOURNAL:
    {
        QLineEdit *editor = new QLineEdit(parent);
        QRegularExpression rx(
            "^([A-Za-z]+|[0-9]+)(\\s([A-Za-z]+|[0-9]+))*$");
        editor->setValidator(new QRegularExpressionValidator(rx, editor));
        return editor;
    }
    case MainWindow::COL_PAGES:
    {
        QLineEdit *editor = new QLineEdit(parent);
        QRegularExpression rx("^[0-9]+\\s*-\\s*[0-9]+$");
        editor->setValidator(new QRegularExpressionValidator(rx, editor));
        return editor;
    }
    case MainWindow::COL_YEAR:
    {
        // year cannot exceed current year when edited inline
        QSpinBox *editor = new QSpinBox(parent);
        editor->setRange(1000, QDate::currentDate().year());
        return editor;
    }
    default:
        return QStyledItemDelegate::createEditor(parent, option, index);
    }
}

void ValidatingDelegate::setEditorData(QWidget *editor,
                                       const QModelIndex &index) const
{
    if (QSpinBox *sb = qobject_cast<QSpinBox *>(editor))
        sb->setValue(index.data(Qt::EditRole).toInt());
    else if (QLineEdit *le = qobject_cast<QLineEdit *>(editor))
        le->setText(index.data(Qt::EditRole).toString());
    else
        QStyledItemDelegate::setEditorData(editor, index);
}

void ValidatingDelegate::setModelData(QWidget *editor,
                                      QAbstractItemModel *model,
                                      const QModelIndex &index) const
{
    if (QSpinBox *sb = qobject_cast<QSpinBox *>(editor))
        model->setData(index, sb->value(), Qt::EditRole);
    else if (QLineEdit *le = qobject_cast<QLineEdit *>(editor))
    {
        if (le->hasAcceptableInput())
            model->setData(index, le->text(), Qt::EditRole);
    }
    else
        QStyledItemDelegate::setModelData(editor, model, index);
}