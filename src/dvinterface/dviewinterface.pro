



TARGET = dviewinterface
FORMS += qconfigurationdialogbase.ui \
        qaboutdialogbase.ui \
        qlicensedialogbase.ui

HEADERS += qapplicationmainwindow.h \
           interfacesettings.h \
           appimportfile.h \
           extensionhandler.h \
           extensionworkspace.h \
           qconfigurationdialog.h \
           dicomviewerapplicationcommandline.h \
           qaboutdialog.h \
           qlicensedialog.h

SOURCES += qapplicationmainwindow.cpp \
           interfacesettings.cpp \
           appimportfile.cpp \
           extensionhandler.cpp \
           extensionworkspace.cpp \
           qconfigurationdialog.cpp \
           dicomviewerapplicationcommandline.cpp \
           qaboutdialog.cpp \
           qlicensedialog.cpp

ce_marking {
    FORMS += \
        qceaboutcontentbase.ui \
        qmedicaldeviceinformationdialogbase.ui
    HEADERS += \
        qceaboutcontent.h \
        qmedicaldeviceinformationdialog.h
    SOURCES += \
        qceaboutcontent.cpp \
        qmedicaldeviceinformationdialog.cpp
}

INCLUDEPATH += ../dvinputoutput \
               ../core
TEMPLATE = lib

DESTDIR = ./

CONFIG += staticlib

include(../pri/corelibsconfiguration.pri)
include(../pri/vtk.pri)
include(../pri/dcmtk.pri)
include(../pri/threadweaver.pri)
include(../pri/compilationtype.pri)

QT += widgets
