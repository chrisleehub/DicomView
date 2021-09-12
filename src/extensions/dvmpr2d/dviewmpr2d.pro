



TARGET = dviewmpr2d
FORMS += qmprextensionbase.ui

HEADERS += qmprextension.h \
           mprsettings.h \
           mpr2dextensionmediator.h

SOURCES += qmprextension.cpp \
           mprsettings.cpp \
           mpr2dextensionmediator.cpp

RESOURCES += mpr2d.qrc

EXTENSION_DIR = $$PWD
include(../../pri/basicconfextensions.pri)
