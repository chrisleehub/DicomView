#ifndef DVIEWWINDOWLEVEL_H
#define DVIEWWINDOWLEVEL_H

#include <QString>

class vtkLookupTable;

namespace dview {

 
                                                     
   
class WindowLevel {

public:
    WindowLevel();
    WindowLevel(double width, double center, const QString &name = QString());
    ~WindowLevel();

    
    void setName(const QString &name);
    const QString& getName() const;
    
    
    void setWidth(double width);
    double getWidth() const;
    
    
    void setCenter(double center);
    double getCenter() const;

    
    
    bool isValid() const;

    
    
    bool valuesAreEqual(const WindowLevel &windowLevel) const;

    
    bool operator==(const WindowLevel &windowLevelToCompare) const;

    
    vtkLookupTable* toVtkLookupTable() const;

private:
    QString m_name;
    double m_width;
    double m_center;
};

}

#endif
