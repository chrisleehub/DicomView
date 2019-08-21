DESTDIR = $$OUT_PWD

INCLUDEPATH += ../../core \
               ../../dvinputoutput

win32 {
    OBJECTS_DIR = ../../../tmp/obj/$${TARGET}
} else {
    OBJECTS_DIR = ../../../tmp/obj
}
MOC_DIR = ../../../tmp/moc
UI_DIR = ../../../tmp/ui
RCC_DIR = ../../../tmp/rcc
CONFIG += warn_on \
          qt \
          opengl \
          thread \
          x11 \
          staticlib \
          exceptions \
          stl
TEMPLATE = lib

include(vtk.pri)
include(itk.pri)
include(gdcm.pri)
include(dcmtk.pri)
include(threadweaver.pri)
include(compilationtype.pri)

QT += widgets
