

include(../pri/applicationstargetnames.pri)

TARGET = $${TARGET_DICOMVIEWER}
DESTDIR = ../../bin
TEMPLATE = app

DEFINES += NO_CRASH_REPORTER

SOURCES += main.cpp \
           syncactionsregister.cpp \
           applicationtranslationsloader.cpp
HEADERS += applicationtranslationsloader.h \
           syncactionsregister.h \
           diagnosistests.h \
           vtkinit.h
RESOURCES = main.qrc ../qml/qml.qrc

ce_marking:RESOURCES += ../external/external.qrc

official_release {
    win32:RESOURCES += qtconf/win/qtconf.qrc


}

win32{
RC_FILE = dicomviewer.rc
}
macx {
    ICON = images/logo/logo.icns
}




win32-msvc2013:QMAKE_LFLAGS += /LARGEADDRESSAWARE

include(../../sourcelibsdependencies.pri)



include(../pri/corelibsconfiguration.pri)
include(../thirdparty/qtsingleapplication/src/qtsingleapplication.pri)

include(../pri/installextensions.pri)

QT += xml opengl network xmlpatterns qml concurrent quick quickwidgets sql


INCLUDEPATH += ../../tmp/ui


unix {
    RELNOTESDIR = $$PWD/../../releasenotes/
    releasenoteshtml.target = releasenoteshtml
    releasenoteshtml.commands = xsltproc $$RELNOTESDIR/changelog.xsl $$RELNOTESDIR/changelog.xml > $$RELNOTESDIR/changelog.html ; \
                                xsltproc --stringparam fullChangelog changelog.html $$RELNOTESDIR/recentchangelog.xsl $$RELNOTESDIR/changelog.xml > $$RELNOTESDIR/recentchangelog.html

    QMAKE_EXTRA_TARGETS += releasenoteshtml
    POST_TARGETDEPS += releasenoteshtml
}
