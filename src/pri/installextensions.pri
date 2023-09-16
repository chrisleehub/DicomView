





include(extensions.pri)

extensionsFileName = $$OUT_PWD/extensions.h
INCLUDEPATH += $$OUT_PWD



defineReplace(addExtensionInclude) {
    directoryName = $$1
    extensionDir = $$2
    mediatorBaseName = $$3
    exists($$directoryName/$$extensionDir) {
      win32:system(echo $${LITERAL_HASH}include \"$$directoryName/$$extensionDir/$$mediatorBaseName.h\">>$$extensionsFileName)
      unix:system(echo \'$${LITERAL_HASH}include \"$$directoryName/$$extensionDir/$$mediatorBaseName.h\"\'>>$$extensionsFileName)
    }

    return(0)
}


defineReplace(addExtensionResourcesInit) {
    directoryName = $$1
    extensionDir = $$2
    resourceName = $$3
    exists($$directoryName/$$extensionDir) {
      win32:system(echo "Q_INIT_RESOURCE($$resourceName);">>$$extensionsFileName)
      unix:system(echo '"Q_INIT_RESOURCE($$resourceName);"'>>$$extensionsFileName)
    }

    return(0)
}

win32:system(echo "$${LITERAL_HASH}ifndef EXTENSIONS_H"> $$extensionsFileName)
win32:system(echo "$${LITERAL_HASH}define EXTENSIONS_H">> $$extensionsFileName)
unix:system(echo '"$${LITERAL_HASH}ifndef EXTENSIONS_H"'> $$extensionsFileName)
unix:system(echo '"$${LITERAL_HASH}define EXTENSIONS_H"'>> $$extensionsFileName)



for(extensionName, MAIN_EXTENSIONS) {
    DUMMY = $$addExtensionInclude(../extensions, $$extensionName, $${MEDIATOR_$$extensionName})
}



win32:system(echo "void initExtensionsResources()">> $$extensionsFileName)
unix:system(echo '"void initExtensionsResources()"'>> $$extensionsFileName)
system(echo "{">> $$extensionsFileName)

for(extensionName, MAIN_EXTENSIONS) {
    DUMMY = $$addExtensionResourcesInit(../extensions, $$extensionName, $${RESOURCE_$$extensionName})
}

system(echo "}">> $$extensionsFileName)

win32:system(echo "$${LITERAL_HASH}endif" >> $$extensionsFileName)
unix:system(echo '"$${LITERAL_HASH}endif"' >> $$extensionsFileName)
