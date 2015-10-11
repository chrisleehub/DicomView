include(addlibrarydependency.pri)
include($$PWD/src/pri/extensions.pri)


contains(MAIN_EXTENSIONS, dvmpr2d): addLibraryDependency($$PWD/src/extensions, $$OUT_PWD/../../src/extensions, dvmpr2d, dviewmpr2d)
contains(MAIN_EXTENSIONS, dv2dviewer): addLibraryDependency($$PWD/src/extensions, $$OUT_PWD/../../src/extensions, dv2dviewer, dview2dviewer)
contains(MAIN_EXTENSIONS, dv3dviewer): addLibraryDependency($$PWD/src/extensions, $$OUT_PWD/../../src/extensions, dv3dviewer, dview3dviewer)
contains(MAIN_EXTENSIONS, dvpdf): addLibraryDependency($$PWD/src/extensions, $$OUT_PWD/../../src/extensions, dvpdf, dviewpdf)

addLibraryDependency($$PWD/src/thirdparty, $$OUT_PWD/../../src/thirdparty, easylogging++)


addLibraryDependency($$PWD/src, $$OUT_PWD/../../src, dvinterface, dviewinterface)
linux:LIBS += -Wl,--start-group
addLibraryDependency($$PWD/src, $$OUT_PWD/../../src, dvinputoutput, dviewinputoutput)
addLibraryDependency($$PWD/src, $$OUT_PWD/../../src, core)
linux:LIBS += -Wl,--end-group

win32{
  LIBS += -ladvapi32 \
          -lRpcrt4 \
          -lwbemuuid \
          -lIphlpapi
}

include($$PWD/src/pri/dcmtk.pri)
include($$PWD/src/pri/vtk.pri)
include($$PWD/src/pri/gdcm.pri)
include($$PWD/src/pri/cuda.pri)
include($$PWD/src/pri/compilationtype.pri)
include($$PWD/src/pri/threadweaver.pri)
