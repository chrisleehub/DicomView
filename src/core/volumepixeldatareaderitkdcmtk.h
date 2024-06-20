// note: reviewed
﻿#ifndef UDGVOLUMEPIXELDATAREADERITKDCMTK_H
#define UDGVOLUMEPIXELDATAREADERITKDCMTK_H

#include "volumepixeldatareader.h"

#include "volume.h"

#include <itkImageSeriesReader.h>
#include <itkImageFileReader.h>
#include "itkDCMTKImageIO.h"

#include "itkQtAdaptor.h"

namespace dview {

 
                                        
                                                                       
   
class VolumePixelDataReaderITKDCMTK : public VolumePixelDataReader {
Q_OBJECT
public:
    VolumePixelDataReaderITKDCMTK(QObject *parent = 0);
    ~VolumePixelDataReaderITKDCMTK();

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
    typedef itk::DCMTKImageIO ImageIOType;

    
    SeriesReaderType::Pointer m_seriesReader;

    
    ImageIOType::Pointer m_dcmtkIO;

    
    
    itk::QtSignalAdaptor *m_progressSignalAdaptor;
};

} 

#endif
