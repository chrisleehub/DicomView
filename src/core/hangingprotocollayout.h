#ifndef DVIEWHANGINGPROTOCOLLAYOUT_H
#define DVIEWHANGINGPROTOCOLLAYOUT_H

#include <QStringList>

namespace dview {

class HangingProtocolLayout {

public:
    HangingProtocolLayout();

    ~HangingProtocolLayout();

    
    void setNumberOfScreens(int numberOfScreens);
    
    void setVerticalPixelsList(const QList<int> &verticalPixelsList);
    
    void setHorizontalPixelsList(const QList<int> &horizontalPixelsList);
    
    void setDisplayEnvironmentSpatialPositionList(const QStringList &displayEnvironmentSpatialPosition);
    
    int getNumberOfScreens() const;
    
    QList<int> getVerticalPixelsList() const;
    
    QList<int> getHorizontalPixelsList() const;
    
    QStringList getDisplayEnvironmentSpatialPositionList() const;

private:
    
    
    int m_numberOfScreens;
    
    QList<int> m_verticalPixelsList;
    
    QList<int> m_horizontalPixelsList;
    
    QStringList m_displayEnvironmentSpatialPosition;
};

}

#endif
