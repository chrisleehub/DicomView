#ifndef UDGVOLUMEPIXELDATAREADERITKGDCM_H
#define UDGVOLUMEPIXELDATAREADERITKGDCM_H

#include "volumepixeldatareader.h"

#include "volume.h"

#include <itkImageSeriesReader.h>
#include <itkImageFileReader.h>
#include <itkGDCMImageIO.h>

#include "itkQtAdaptor.h"

namespace dview {

 
                                        
                                                                      
   
class VolumePixelDataReaderITKGDCM : public VolumePixelDataReader {
Q_OBJECT
public:
    VolumePixelDataReaderITKGDCM(QObject *parent = 0);
    ~VolumePixelDataReaderITKGDCM();

    int read(const QStringList &filenames);

    virtual void requestAbort();

private:
    
    
    
    int readMultipleFiles(const QStringList &filenames);

    
    
    
    int readSingleFile(const QString &fileName);

    
    
    
    
    void readDifferentSizeImagesIntoOneVolume(const QStringList &filenames);

    
    int identifyErrorMessage(const QString &errorMessage);

    
    
    void setData(Volume::ItkImageTypePointer itkImage);

    
    
    
    void checkZeroSpacingException();

private slots:
    
    void slotProgress();

private:
    typedef itk::ImageFileReader<Volume::ItkImageType> ReaderType;
    typedef ReaderType::Pointer ReaderTypePointer;

    typedef itk::ImageSeriesReader<Volume::ItkImageType> SeriesReaderType;
    typedef itk::GDCMImageIO ImageIOType;

    
    SeriesReaderType::Pointer m_seriesReader;

    
    ImageIOType::Pointer m_gdcmIO;

    
    
    itk::QtSignalAdaptor *m_progressSignalAdaptor;
};

} 

#endif
