#ifndef VOLUMEPIXELDATAREADERFACTORY_H
#define VOLUMEPIXELDATAREADERFACTORY_H

#include <QSharedPointer>
#include <QQueue>

namespace dview {

class Postprocessor;
class SettingsInterface;
class Volume;
class VolumePixelDataReader;

 
                                                                                                         
  
class VolumePixelDataReaderFactory {

public:
    
    enum PixelDataReaderType { VTKDCMTKPixelDataReader, VTKGDCMPixelDataReader, VTKPixelDataReader };

    
    void setVolume(Volume *volume);

    
    VolumePixelDataReader* getReader() const;

    
    QQueue< QSharedPointer<Postprocessor> > getPostprocessors() const;

private:
    
    PixelDataReaderType getSuitableReader(Volume *volume) const;

    
    
    
    
    
    bool mustForceReaderLibraryBackdoor(Volume *volume, PixelDataReaderType &forcedReaderLibrary) const;

    
    virtual SettingsInterface* getSettings() const;

private:
    
    PixelDataReaderType m_chosenReaderType;

};

} 

#endif
