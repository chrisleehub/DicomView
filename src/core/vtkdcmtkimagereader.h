#ifndef VTKDCMTKIMAGEREADER_H
#define VTKDCMTKIMAGEREADER_H

#include <stdexcept>

#include <vtkImageReader2.h>

#include <QList>

class DicomImage;

namespace dview {

class DICOMTagReader;

 
                                                         
  
class VtkDcmtkImageReader : public vtkImageReader2 {

public:

    class CantReadImageException;

public:

    vtkTypeMacro(VtkDcmtkImageReader, vtkImageReader2);

    
    static VtkDcmtkImageReader *New();

    
    
    virtual void PrintSelf(std::ostream &os, vtkIndent indent);

    
    void setFrameNumbers(const QList<int> &frameNumbers);

protected:

    VtkDcmtkImageReader();

    
    virtual int RequestInformation(vtkInformation *request, vtkInformationVector **inputVector, vtkInformationVector *outputVector);
    
    virtual int RequestData(vtkInformation *request, vtkInformationVector **inputVector, vtkInformationVector *outputVector);

private:

    VtkDcmtkImageReader(const VtkDcmtkImageReader &);   
    void operator=(const VtkDcmtkImageReader &);        

    
    bool readInformation(const QString &filename);
    
    void readExtent(const DICOMTagReader &dicomTagReader);
    
    void readSpacing(const DICOMTagReader &dicomTagReader);
    
    void readPixelSpacing(const DICOMTagReader &dicomTagReader);
    
    void readSpacingBetweenSlices(const DICOMTagReader &dicomTagReader);
    
    void readOrigin(const DICOMTagReader &dicomTagReader);
    
    void readPerFrameRescale(const DICOMTagReader &dicomTagReader);
    
    
    
    bool decideInitialScalarTypeAndNumberOfComponents();
    
    
    bool decideInitialScalarTypeAndNumberOfComponents(const char *filename);

    
    bool loadData(int updateExtent[6]);
    
    void loadSingleFrameFile(const char *filename, void *buffer);
    
    void loadMultiframeFile(const char *filename, void *buffer, int updateExtent[6]);
    
    void copyDcmtkImageToBuffer(void *buffer, DicomImage &dicomImage);

private:

    
    struct Rescale
    {
        double intercept;
        double slope;
    };

    
    QList<int> m_frameNumbers;

    
    bool m_isMultiframe;
    
    bool m_hasPerFrameRescale;
    
    QList<Rescale> m_perFrameRescale;
    
    bool m_isMonochrome;
    
    size_t m_frameSize;
    
    double m_maximumVoxelValue;
    
    bool m_needsFloatScalarType;

};


class VtkDcmtkImageReader::CantReadImageException : public std::runtime_error {

public:

    explicit CantReadImageException(const std::string& what);

};

} 

#endif 
