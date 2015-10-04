


defineTest(addLibraryDependency) {
    directoryName = $$1
    outputDirectoryName = $$2
    subdirName = $$3
    targetName = $$4
    isEmpty(targetName): targetName = $$subdirName

    exists($$directoryName/$$subdirName) {
        unix:PRE_TARGETDEPS += $$outputDirectoryName/$$subdirName/lib$${targetName}.a
        win32:PRE_TARGETDEPS += $$outputDirectoryName/$$subdirName/$${targetName}.lib
        LIBS += -L$$outputDirectoryName/$$subdirName -l$${targetName}
        INCLUDEPATH += $$directoryName/$$subdirName
    }


    export(PRE_TARGETDEPS)
    export(LIBS)
    export(INCLUDEPATH)

    return(true)
}
