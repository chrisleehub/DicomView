#ifndef DVIEWVOLUME_H
#define DVIEWVOLUME_H

#include "identifier.h"
#include "volumepixeldata.h"
#include "anatomicalplane.h"
#include "orthogonalplane.h"

#include <QPixmap>
#include <QVector>

class vtkImageData;

namespace dview {

class Image;
class Series;
class Study;
class Patient;
class VolumeReader;
class ImagePlane;

 
                                                                                                                       
                                                                                  
   
class Volume : public QObject {
Q_OBJECT
public:
    static const unsigned int VDimension = VolumePixelData::VDimension;

    Volume(QObject *parent = 0);
    ~Volume();

    
    void setData(vtkImageData *vtkImage);
    vtkImageData* getVtkData();

    
    
    void setPixelData(VolumePixelData *pixelData);
    VolumePixelData* getPixelData();

    
    
    bool isPixelDataLoaded() const;

    
    void getOrigin(double xyz[3]);
    double* getOrigin();

    
    void getSpacing(double xyz[3]);
    double* getSpacing();

    
    void getExtent(int extent[6]);
    int* getExtent();

    
    int* getDimensions();
    void getDimensions(int dims[3]);

    
    void getScalarRange(double range[2]);

    
    void setIdentifier(const Identifier &id);
    Identifier getIdentifier() const;

    
    void setThumbnail(const QPixmap &thumbnail);
    QPixmap getThumbnail() const;

    
    void setNumberOfPhases(int phases);
    int getNumberOfPhases() const;
    Volume* getPhaseVolume(int index);
    QList<Image*> getPhaseImages(int index);
    void setNumberOfSlicesPerPhase(int slicesPerPhase);
    int getNumberOfSlicesPerPhase() const;

    
    QString getModality() const;

    
    void addImage(Image *image);

    
    void setImages(const QList<Image*> &imageList);

    
    QList<Image*> getImages() const;

    
    int getNumberOfFrames() const;

    
    bool isMultiframe() const;

    
    Series* getSeries() const;
    Study* getStudy() const;
    Patient* getPatient() const;

    
    QString toString(bool verbose = false);

    
    
    
    
    
    Image* getImage(int sliceNumber, int phaseNumber = 0) const;

    
    
    
    
    ImagePlane* getImagePlane(int sliceNumber, const OrthogonalPlane &plane, bool vtkReconstructionHack = false);
    
    
    QString getPixelUnits();
    
    
    void getSliceRange(int &min, int &max, const OrthogonalPlane &plane);

    
    int getMaximumSlice(const OrthogonalPlane &plane);
    int getMinimumSlice(const OrthogonalPlane &plane);

    
    
    
    
    
    
    
    
    
    void getStackDirection(double direction[3], int stack = 0);

    
    void* getScalarPointer(int x = 0, int y = 0, int z = 0);
    
    void* getScalarPointer(int index[3]);

    
    VolumePixelDataIterator getIterator(int x, int y, int z);
    
    VolumePixelDataIterator getIterator();

    
    double getScalarValue(int x, int y, int z);

    
    
    
    
    
    void convertToNeutralVolume();

    
    
    
    
    AnatomicalPlane getAcquisitionPlane() const;

    
    OrthogonalPlane getCorrespondingOrthogonalPlane(const AnatomicalPlane &anatomicalPlane) const;

    
    int getImageIndex(int sliceNumber, int phaseNumber) const;

    
    
    
    bool computeCoordinateIndex(const double coordinate[3], int index[3]);

    
    int getNumberOfScalarComponents();

     
    int getScalarSize();

    
    QByteArray getImageScalarPointer(int imageNumber);

    
    bool areAllImagesInTheSameAnatomicalPlane() const;
    
signals:
    
    
    void progress(int);

private:

    virtual VolumeReader* createVolumeReader();

    
    QString getPTPixelUnits(const Image *image);

private:

    
    QList<Image*> m_imageSet;
    
    mutable bool m_checkedImagesAnatomicalPlane;
    
    mutable bool m_allImagesAreInTheSameAnatomicalPlane;

    
    Identifier m_identifier;

    
    QPixmap m_thumbnail;

    
    VolumePixelData *m_volumePixelData;

    
    int m_numberOfPhases;
    int m_numberOfSlicesPerPhase;

    
    QString m_PTPixelUnits;
};

}  

#endif
