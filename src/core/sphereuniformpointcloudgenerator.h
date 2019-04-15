#ifndef DVIEWSPHEREUNIFORMPOINTCLOUDGENERATOR_H
#define DVIEWSPHEREUNIFORMPOINTCLOUDGENERATOR_H

#include <QVector>

#include "vector3.h"

namespace dview {

 
                                                                             
                                                                            
                               

                                                                           

                                                                
   
class SphereUniformPointCloudGenerator {

public:
    
    
    
    
    SphereUniformPointCloudGenerator(float radius = 10.0, unsigned char depth = 0);
    ~SphereUniformPointCloudGenerator();

    
    void createPOVCloud();
    
    const QVector<Vector3> & getVertices() const;
    
    const QVector<Vector3> & getGeographicVertices() const;
    
    QVector<QVector<int> > getNeighbours() const;

private:
    typedef QVector<unsigned short> FaceList;

    
    float m_radius;
    
    unsigned char m_depth;

    
    QVector<Vector3> m_vertices;
    
    FaceList m_faces;
    
    QVector<Vector3> m_normals;
    
    QVector<Vector3> m_geographicVertices;

    
    void createIcosahedronVertices();
    
    void createIcosahedronFaces();
    
    bool findSphereCloudVertex(const Vector3 &v, unsigned short &position) const;
    
    void createSphereCloudTriangle(const Vector3 &v1, const Vector3 &v2, const Vector3 &v3);
    
    void subdivide(Vector3 v1, Vector3 v2, Vector3 v3, unsigned short depth);
    
    void createGeographicVertices();

};

}

#endif
