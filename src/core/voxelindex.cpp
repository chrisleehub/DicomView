#include "voxelindex.h"

namespace dview {

VoxelIndex::VoxelIndex()
    : VoxelIndex(-1, -1, -1)
{
}

VoxelIndex::VoxelIndex(int x, int y, int z)
{
    m_index[0] = x;
    m_index[1] = y;
    m_index[2] = z;
}

bool VoxelIndex::isValid() const
{
    return x() >= 0 && y() >= 0 && z() >= 0;
}

int VoxelIndex::x() const
{
    return m_index[0];
}

int VoxelIndex::y() const
{
    return m_index[1];
}

int VoxelIndex::z() const
{
    return m_index[2];
}

int VoxelIndex::operator[](int i) const
{
    return m_index[i];
}

int& VoxelIndex::operator[](int i)
{
    return m_index[i];
}

bool VoxelIndex::operator==(const VoxelIndex &index) const
{
    return this->x() == index.x() && this->y() == index.y() && this->z() == index.z();
}

} 
