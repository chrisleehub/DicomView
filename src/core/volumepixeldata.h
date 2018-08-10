#ifndef DVIEWVOLUMEPIXELDATA_H
#define DVIEWVOLUMEPIXELDATA_H

#include <QObject>
#include <QVector>

#include <vtkSmartPointer.h>
#include "vtkImageData.h"

namespace dview {

class VolumePixelDataIterator;
class Voxel;

 
                                                                           
                                                                                                            
   
class VolumePixelData {

public:

    static const unsigned int VDimension = 3;

    VolumePixelData();

    
    void setData(vtkImageData *vtkImage);
    vtkImageData* getVtkData();

    
    
    
    
    
    void setData(unsigned char *data, int extent[6], int bytesPerPixel, bool deleteData = false);

    
    
    
    void setNumberOfPhases(int numberOfPhases);
    
    
    bool isLoaded() const;

    
    void* getScalarPointer(int x, int y, int z);
    
    void* getScalarPointer();

    
    VolumePixelDataIterator getIterator(int x, int y, int z);
    
    VolumePixelDataIterator getIterator();

    
    
    
    
    
    bool computeCoordinateIndex(const double coordinate[3], int index[3], int phaseNumber = 0);

    
    
    
    
    Voxel getVoxelValue(double coordinate[3], int phaseNumber = 0);

    
    Voxel getVoxelValue(int index[3]);

    
    
    void convertToNeutralPixelData();

    
    void setOrigin(double origin[3]);
    void setOrigin(double x, double y, double z);
    void getOrigin(double origin[3]);

    
    void setSpacing(double spacing[3]);
    void setSpacing(double x, double y, double z);
    void getSpacing(double spacing[3]);

    
    void getExtent(int extent[6]);

    
    int getNumberOfScalarComponents();

    
    int getScalarSize();
    
    
    int getScalarType();

    
    int getNumberOfPoints();
   
private:
    
    vtkSmartPointer<vtkImageData> m_imageDataVTK;

    
    bool m_loaded;

    
    int m_numberOfPhases;
};

}

#endif 
