#ifndef DVIEWVOLUMEBUILDER_H
#define DVIEWVOLUMEBUILDER_H

#include <QString>

namespace dview {

class Volume;

 
                                                                                                                       
                                                                    

                                                                                                                  
   
class VolumeBuilder {
public:
    VolumeBuilder();

    virtual ~VolumeBuilder();

    
    virtual Volume* build() = 0;

    
    void setSeriesDescription(QString description);
    QString getSeriesDescription() const;

protected:
    QString m_seriesDescription;
};

};  

#endif 
