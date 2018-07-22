#ifndef DVIEWAUTOMATICSYNCHRONIZATIONTOOLDATA_H
#define DVIEWAUTOMATICSYNCHRONIZATIONTOOLDATA_H

#include "tooldata.h"
#include <QHash>

namespace dview {

 
                                                                         
 
class AutomaticSynchronizationToolData : public ToolData {
Q_OBJECT
public:
    
    AutomaticSynchronizationToolData();
    ~AutomaticSynchronizationToolData();

    
    std::array<double, 3> getPosition(const QString &frameOfReferenceUID, const QString &view) const;

    
    bool hasPosition(QString frameOfReference, QString view);

    
    void setSelectedUID(QString uid);

    
    QString getSelectedUID();

    
    void setGroupForUID(QString uid, int group);

    
    int getGroupForUID(QString uid);

    
    int getNumberOfGroups();

    
    QString getSelectedView();

    
    int getSelectedGroup();

    
    void updateActiveViewer(QString uid, QString view);

public slots:
    
    void setPosition(const QString &frameOfReferenceUID, const QString &view, const std::array<double, 3> &position);

private:
    
    QHash<QString, QHash<QString, std::array<double, 3>>> m_positionForEachFrameOfReferenceAndReconstruction;

    
    QHash<QString, int> m_UIDgroup;

    
    QString m_selectedUID;

    
    int m_numberOfGroups;

    
    QString m_selectedView;
};

}

#endif 
