#ifndef DVIEW_SLICEORIENTEDVOLUMEPIXELDATA_H
#define DVIEW_SLICEORIENTEDVOLUMEPIXELDATA_H

#include "orthogonalplane.h"
#include "vector3.h"

#include <vtkSmartPointer.h>

class vtkMatrix4x4;

namespace dview {

class VolumePixelData;
class Voxel;
class VoxelIndex;

 
                                                                                                                                                            
                                                                                                               
  
class SliceOrientedVolumePixelData
{
public:
    SliceOrientedVolumePixelData();

    
    SliceOrientedVolumePixelData& setVolumePixelData(VolumePixelData *volumePixelData);
    
    SliceOrientedVolumePixelData& setOrthogonalPlane(OrthogonalPlane plane);
    
    SliceOrientedVolumePixelData& setDataToWorldMatrix(vtkMatrix4x4 *dataToWorldMatrix);

    
    const OrthogonalPlane& getOrthogonalPlane() const;
    
    vtkMatrix4x4* getDataToWorldMatrix() const;
    
    vtkMatrix4x4* getWorldToDataMatrix() const;

    
    std::array<int, 6> getExtent();
    
    Vector3 getSpacing();

    
    VoxelIndex getVoxelIndex(const Vector3 &worldCoordinate);
    
    Voxel getVoxelValue(const VoxelIndex &index);
    
    Voxel getVoxelValue(const Vector3 &worldCoordinate);
    
    Vector3 getWorldCoordinate(const VoxelIndex &index);

private:
    
    VolumePixelData *m_volumePixelData;
    
    OrthogonalPlane m_orthogonalPlane;
    
    vtkSmartPointer<vtkMatrix4x4> m_dataToWorldMatrix;
    
    vtkSmartPointer<vtkMatrix4x4> m_worldToDataMatrix;

};

} 

#endif 
