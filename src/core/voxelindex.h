#ifndef DVIEW_VOXELINDEX_H
#define DVIEW_VOXELINDEX_H

namespace dview {

 
                                                                                           
  
class VoxelIndex
{
public:
    
    VoxelIndex();
    
    VoxelIndex(int x, int y, int z);

    
    bool isValid() const;

    
    int x() const;
    
    int y() const;
    
    int z() const;

    
    int operator[](int i) const;
    
    int& operator[](int i);

    
    bool operator==(const VoxelIndex &index) const;

private:
    int m_index[3];

};

} 

#endif 
