#ifndef VOLUMEPIXELDATAITERATOR_H
#define VOLUMEPIXELDATAITERATOR_H

#include <cstddef>

namespace dview {

class VolumePixelData;

 
                                                                                                                            
  
class VolumePixelDataIterator {

public:

    
    explicit VolumePixelDataIterator(VolumePixelData *volumePixelData);
    
    explicit VolumePixelDataIterator(VolumePixelData *volumePixelData, int x, int y, int z);

    
    bool isNull() const;

    
    
    template <class T> T get() const;
    
    
    template <class T> void set(T value);

    
    VolumePixelDataIterator operator +(int i) const;
    
    VolumePixelDataIterator operator -(int i) const;
    
    VolumePixelDataIterator& operator ++();
    
    VolumePixelDataIterator operator ++(int);
    
    VolumePixelDataIterator& operator --();
    
    VolumePixelDataIterator operator --(int);

    
    bool operator ==(const VolumePixelDataIterator &it) const;
    
    bool operator !=(const VolumePixelDataIterator &it) const;
    
    bool operator >(const VolumePixelDataIterator &it) const;
    
    bool operator <(const VolumePixelDataIterator &it) const;
    
    bool operator >=(const VolumePixelDataIterator &it) const;
    
    bool operator <=(const VolumePixelDataIterator &it) const;

    
    VolumePixelDataIterator& operator +=(int i);
    
    VolumePixelDataIterator& operator -=(int i);

private:

    
    VolumePixelDataIterator(void *pointer, int scalarType);

    
    size_t scalarSize() const;

private:

    
    void *m_pointer;
    
    const int m_scalarType;

};

} 

#endif 
