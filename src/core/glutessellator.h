#ifndef DVIEWGLUTESSELLATOR_H
#define DVIEWGLUTESSELLATOR_H

#include "vector3.h"

#include <QList>
#include <QtOpenGL>

#ifdef Q_OS_MACX
   #include <OpenGL/glu.h>
#else
#include <GL/glu.h>
#endif

#ifdef Q_OS_WIN32
#define GLU_TESS_CALLBACK __stdcall
#else
#define GLU_TESS_CALLBACK
#endif

namespace dview {

 
                                                                                                             
  
class GluTessellator {

public:

    
    struct Triangle
    {
        int indices[3];
    };

public:

    GluTessellator();
    ~GluTessellator();

    
    void tessellate(const QList<Vector3> &vertices);
    
    const QList<Vector3>& getVertices() const;
    
    const QList<Triangle>& getTriangles() const;

private:

    
    
    static void GLU_TESS_CALLBACK nextVertex(int index, GluTessellator *tessellator);
    static void GLU_TESS_CALLBACK edgeFlag(GLboolean flag);
    static void GLU_TESS_CALLBACK newVertex(GLdouble coordinates[3], int neighbourIndices[4], GLfloat neighbourWeights[4], int *newIndex, GluTessellator *tessellator);
    static void GLU_TESS_CALLBACK error(GLenum errorNumber);
    

    
    void registerCallbacks();

private:

    
    GLUtesselator *m_tessellator;

    
    QList<Vector3> m_vertices;
    
    QList<Triangle> m_triangles;

    
    Triangle m_currentTriangle;
    
    int m_currentTriangleCurrentIndex;

};

}

#endif
