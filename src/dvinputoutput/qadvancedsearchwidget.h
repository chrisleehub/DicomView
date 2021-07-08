
#ifndef DVIEWQADVANCEDSEARCHWIDGET_H
#define DVIEWQADVANCEDSEARCHWIDGET_H

#include <ui_qadvancedsearchwidgetbase.h>

#include <QPair>
#include <QTime>
#include <QDate>

class QString;

namespace dview {

class DicomMask;

 
                                    
   
class QAdvancedSearchWidget : public QWidget, private Ui::QAdvancedSearchWidgetBase {
Q_OBJECT
public:
    QAdvancedSearchWidget(QWidget *parent = 0);

    
    void clear();
    
    DicomMask buildDicomMask();

private slots:
    
    void updateAdvancedSearchModifiedStatus();

    
    
    void fromPatientBirthDateChanged();
    
    void toPatientBirthDateChanged();

private:
    
    void initialize();

    
    void createConnections();

    
    
    QPair<QDate, QDate> getDateRangeToSearchFromString(QString dateRangeAsDICOMFormat);

    
    
    QPair<QTime, QTime> getTimeRangeToSearchFromString(QString timeRangeAsDICOMFormat);

    
    bool isQLineEditEnabledAndIsNotEmpty(QObject *);
    
    bool isQCheckboxAndIsChecked(QObject *);

    
    QList<QObject*> getMemberWidgets();

};

}

#endif
