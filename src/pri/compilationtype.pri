CONFIG += debug_and_release c++11


linux:QMAKE_LFLAGS += -fuse-ld=gold

unix {
    QMAKE_CXXFLAGS_RELEASE += -Wno-deprecated
    QMAKE_CXXFLAGS_DEBUG += -Wno-deprecated

    !macx:LIBS += -lGLU
}

win32 {

    QMAKE_PLATFORM_TOOLSET = v143


    DEFINES += GLEW_STATIC

    DEFINES += NOMINMAX
    

    CONFIG(debug, debug|release) {
        CONFIG += console
    }
    else {
        CONFIG -= console
    }


    LIBS += opengl32.lib glu32.lib

    LIBS += gdi32.lib

    LIBS += -lWSock32



    QMAKE_CXXFLAGS += /MP



    QMAKE_CXXFLAGS -= -Zc:strictStrings
}

macx {
    QMAKE_CXXFLAGS += -stdlib=libc++
    QMAKE_LFLAGS += -stdlib=libc++
    LIBS += -framework Cocoa
    QMAKE_MACOSX_DEPLOYMENT_TARGET = 10.11
}


lite_version:DEFINES += DICOMVIEWER_LITE

ce_marking:DEFINES += DICOMVIEWER_CE


DEFINES += ELPP_THREAD_SAFE ELPP_NO_DEFAULT_LOG_FILE ELPP_DISABLE_DEFAULT_CRASH_HANDLING
