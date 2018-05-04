



TARGET = dview3dviewer
FORMS += q3dviewerextensionbase.ui 
HEADERS += q3dviewerextensionmediator.h \
           q3dviewerextension.h \
           q3dviewerextensionsettings.h \
           renderingstyle.h 
SOURCES += q3dviewerextensionmediator.cpp \
           q3dviewerextension.cpp \
           q3dviewerextensionsettings.cpp \
           renderingstyle.cpp 
RESOURCES += q3dviewer.qrc

EXTENSION_DIR = $$PWD
include(../../pri/basicconfextensions.pri)
