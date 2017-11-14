

lite_version {
	TARGET_DICOMVIEWER = dicomviewer_lite
} else {
	TARGET_DICOMVIEWER = dicomviewer
}




exesHeaderDir = $$OUT_PWD
INCLUDEPATH += $$OUT_PWD
exesHeader = executablesnames.h
exesDefine = EXECUTABLESNAMES_H


defineTest(createOrTruncateExesHeader) {
    win32:system(echo. 2> $$exesHeaderDir\\$$exesHeader)
    unix:system(> $$exesHeaderDir/$$exesHeader)

    return(true)
}


defineTest(appendToExesHeader) {
    string = $$1

    win32:system(echo $$string >> $$exesHeaderDir\\$$exesHeader)
    unix:system(echo \'$$string\' >> $$exesHeaderDir/$$exesHeader)

    return(true)
}

defineReplace(getDefineString) {
    return("$${LITERAL_HASH}define $$1 \"$$2\"")
}

macx {
    dicomviewerExe = ../../../$${TARGET_DICOMVIEWER}
}
linux* {
    dicomviewerExe = $${TARGET_DICOMVIEWER}
}
win32 {
    dicomviewerExe = $${TARGET_DICOMVIEWER}.exe
}

createOrTruncateExesHeader()
appendToExesHeader("$${LITERAL_HASH}ifndef $$exesDefine")
appendToExesHeader("$${LITERAL_HASH}define $$exesDefine")
appendToExesHeader($$getDefineString(DICOMVIEWER_EXE, $$dicomviewerExe))
appendToExesHeader($${LITERAL_HASH}endif)
