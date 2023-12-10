#ifndef DVIEWSCREEN_H
#define DVIEWSCREEN_H

#include <QRect>

namespace dview {

 
                                                                                                            
                                                                                          
  
class Screen {
public:
    Screen();
    Screen(const QRect &geometry, const QRect &availableGeometry);
    ~Screen();

    
    void setGeometry(const QRect &geometry);
    QRect getGeometry() const;

    
    
    void setAvailableGeometry(const QRect &geometry);
    QRect getAvailableGeometry() const;

    
    void setAsPrimary(bool isPrimary);
    bool isPrimary() const;

    
    void setID(int ID);
    int getID() const;

    
    QString toString() const;
    
    
    
    bool isHigher(const Screen &screen);
    bool isLower(const Screen &screen);
    
    
    
    bool isMoreToTheLeft(const Screen &screen);
    bool isMoreToTheRight(const Screen &screen);

    
    bool isOver(const Screen &screen) const;
    
    
    bool isUnder(const Screen &screen) const;
    
    
    bool isOnLeft(const Screen &screen) const;
    
    
    bool isOnRight(const Screen &screen) const;
    
    
    
    bool isTop(const Screen &screen) const;
    
    
    
    bool isBottom(const Screen &screen) const;
    
    
    
    bool isLeft(const Screen &screen) const;
    
    
    
    bool isRight(const Screen &screen) const;
    
    
    
    bool isTopLeft(const Screen &screen) const;
    
    
    
    bool isTopRight(const Screen &screen) const;
    
    
    
    bool isBottomLeft(const Screen &screen) const;
    
    
    
    bool isBottomRight(const Screen &screen) const;
    
    
    bool operator==(const Screen &screen) const;
    
    
    static const int NullScreenID;

private:
    
    static const int MaximumDistanceInBetween;
    
    
    void initializeValues();

private:
    
    bool m_isPrimary;

    
    QRect m_geometry;
    QRect m_availableGeometry;

    
    int m_ID;
};

} 

#endif
