#ifndef DVIEWPATIENTBROWSERMENULIST_H
#define DVIEWPATIENTBROWSERMENULIST_H

#include <QWidget>
#include <QKeyEvent>

class QGridLayout;
class QQuickWidget;

namespace dview {

class PatientBrowserMenuGroup;
class PatientBrowserMenuBasicItem;

 
                                                                     
                                                                                                  
   
class PatientBrowserMenuList : public QWidget {
Q_OBJECT

public:
    PatientBrowserMenuList(QWidget *parent = 0);
    ~PatientBrowserMenuList();

    
    void addItemsGroup(const QString &caption, const QList<QPair<QString, QString> > &itemsList);

    
    void markItem(const QString &identifier);

    
    QString getMarkedItem() const;

    
    bool event(QEvent *event);

    
    void setMaximumHeight(int maxh);

    
    void setMaximumWidth(int width);

	virtual QSize sizeHint() const;
signals:
    
    void isActive(QString);

    
    void isNotActive();

    
    void selectedItem(QString);

    
    void closed();

private slots:
    void updateSize();

private:
    
    QString m_markedItem;

    
    QList<QObject*> m_groups;

    
    QQuickWidget *m_qmlView;
};

}

#endif
