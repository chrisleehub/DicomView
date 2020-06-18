#ifndef DVIEWSEEDTOOLDATA_H
#define DVIEWSEEDTOOLDATA_H

#include "tooldata.h"

#include <QVector>

namespace dview {

class DrawerPoint;
class Volume;

class SeedToolData : public ToolData {
Q_OBJECT
public:
    SeedToolData(QObject *parent = 0);
    ~SeedToolData();

    void setSeedPosition(QVector<double> pos);

    QVector<double> getSeedPosition();
    DrawerPoint* getPoint();
    void setPoint(DrawerPoint *p = NULL);
    Volume* getVolume();
    void setVolume(Volume *vol);

private:
    
    QVector<double> m_position;

    
    DrawerPoint *m_point;

    
    Volume* m_volume;

};

}

#endif
