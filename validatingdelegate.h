//Student Number: 25013335
//Stdent Name: Phumudzo
//Student SurName: Matshaya

#ifndef VALIDATINGDELEGATE_H
#define VALIDATINGDELEGATE_H

#include <QStyledItemDelegate>

class ValidatingDelegate : public QStyledItemDelegate
{
    Q_OBJECT

public:
    explicit ValidatingDelegate(QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent,
                          const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    void setEditorData(QWidget *editor,
                       const QModelIndex &index) const override;

    void setModelData(QWidget *editor,
                      QAbstractItemModel *model,
                      const QModelIndex &index) const override;
};

#endif // VALIDATINGDELEGATE_H