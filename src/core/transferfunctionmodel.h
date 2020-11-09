#ifndef TRANSFERFUNCTIONMODEL_H
#define TRANSFERFUNCTIONMODEL_H

#include <QAbstractListModel>

#include "transferfunction.h"

namespace dview {

 
                                                                                                         
   
class TransferFunctionModel : public QAbstractListModel {

    Q_OBJECT

public:
    TransferFunctionModel(QObject *parent = 0);
    ~TransferFunctionModel();

    
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;

    
    virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());

    
    virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

    
    virtual QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

    
    virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);

    
    TransferFunction getTransferFunction(int index) const;

    
    TransferFunction getTransferFunction(const QModelIndex &index) const;

    
    void setTransferFunction(int index, const TransferFunction &transferFunction);

    
    void setTransferFunction(const QModelIndex &index, const TransferFunction &transferFunction);

    
    
    int getIndexOf(const TransferFunction &transferFunction, bool matchNameOnly = false) const;

private:
    
    QList<TransferFunction> m_transferFunctionList;

};

}

#endif
