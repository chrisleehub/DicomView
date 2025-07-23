// note: reviewed
include(defaultdirectories.pri)

INCLUDEPATH += $${VTKINCLUDEDIR}

INCLUDEPATH += $$DEPENDS_INSTALL_PREFIX/VTK/include/vtk-8.1

VTKLIBSUFFIX = -8.1

VTKLIBS = \
    vtksys \
    vtkCommonCore \
    vtkCommonDataModel \
    vtkCommonExecutionModel \
    vtkCommonMath \
    vtkCommonMisc \
    vtkCommonSystem \
    vtkCommonTransforms \
    vtkCommonColor \
    vtkFiltersCore \
    vtkFiltersGeneral \
    vtkFiltersGeometry \
    vtkFiltersSources \
    vtkGUISupportQt \
    vtkGUISupportQtOpenGL \
    vtkImagingCore \
    vtkImagingGeneral \
    vtkImagingHybrid \
    vtkImagingMath \
    vtkInteractionStyle \
    vtkInteractionWidgets \
    vtkIOImage \
    vtkpng \
    vtkjpeg \
    vtktiff \
    vtkzlib \
    vtkmetaio \
    vtkRenderingAnnotation \
    vtkRenderingCore \
    vtkRenderingFreeType \
    vtkfreetype \
    vtkRenderingImage \
    vtkRenderingOpenGL2 \
    vtkRenderingVolume \
    vtkRenderingVolumeOpenGL2 \
    vtkglew

LIBS += -L$${VTKLIBDIR}

for(lib, VTKLIBS) {
    LIBS += -l$${lib}$${VTKLIBSUFFIX}
}
