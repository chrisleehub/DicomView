
#ifndef DVIEWQBASICSEARCHWIDGET_H
#define DVIEWQBASICSEARCHWIDGET_H

#include <ui_qbasicsearchwidgetbase.h>

class QString;

namespace dview {

class DicomMask;

 
                                    
   
class QBasicSearchWidget : public QWidget, private Ui::QBasicSearchWidgetBase {
Q_OBJECT
public:
    enum DefaultDateFlags { AnyDate, Today, Yesterday, LastWeek };
    QBasicSearchWidget(QWidget *parent = 0);
    ~QBasicSearchWidget();

    
    void clear();

    
    void setEnabledSeriesModality(bool enabled);

    
    DicomMask buildDicomMask();

    
    void setDefaultDate(DefaultDateFlags flag);

    
    static void addWildCards(QString &string);

private slots:
    
    
    void checkFromDate(QDate date);
    void checkToDate(QDate date);

private:
    
    void createConnections();

    
    void initialize();

    
    void setStudyDateToDICOMMask(DicomMask *mask);

    
    void clearSeriesModality();

    
    void showEvent(QShowEvent *event);

private:
    
    bool m_widgetHasBeenShowed;
};

}

#endif
