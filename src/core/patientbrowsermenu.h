#ifndef DVIEWPATIENTBROWERMENU_H
#define DVIEWPATIENTBROWERMENU_H

#include <QWidget>

class QPoint;

namespace dview {

class Patient;
class Volume;
class PatientBrowserMenuExtendedInfo;
class PatientBrowserMenuList;

 
                                                                               
                                                                                  
   
class PatientBrowserMenu : public QWidget {
Q_OBJECT
public:
    PatientBrowserMenu(QWidget *parent = 0);
    ~PatientBrowserMenu();

    
    void setPatient(Patient *patient);

    
    void setShowFusionOptions(bool show);

public slots:
    
    void popup(const QPoint &point, const QString &identifier = QString());

signals:
    
    void selectedVolume(Volume *);
    void selectedVolumes(const QList<Volume *> &);

private slots:
    
    void updateActiveItemView(const QString &identifier);

    
    
    void processSelectedItem(const QString &identifier);

private:
    
    void createWidgets();

    
    bool shouldAlignMenuToTheRight(const QRect &currentScreenGeometry);
    
    
    
    
    void computeListOutsideSize(const QPoint &popupPoint, QSize &out, bool rightAligned);
    
    
    void placeAdditionalInfoWidget();

private:
    
    PatientBrowserMenuList *m_patientBrowserList;

    
    PatientBrowserMenuExtendedInfo *m_patientAdditionalInfo;

    
    
    int m_currentScreenID;
    int m_leftScreenID;
    int m_rightScreenID;

    
    bool m_showFusionOptions;
};

}

#endif
