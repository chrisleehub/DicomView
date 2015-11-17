




TEMPLATE = subdirs 

include(pri/compilationtype.pri)




defineTest(addSubdirs) {
    for(subdirs, 1) {
        entries = $$files($$subdirs)
        for(entry, entries) {
            name = $$replace(entry, [/\\\\], _)
            SUBDIRS += $$name
            eval ($${name}.subdir = $$entry)
            for(dep, 2):eval ($${name}.depends += $$replace(dep, [/\\\\], _))
            export ($${name}.subdir)
            export ($${name}.depends)
        }
    }
    export (SUBDIRS)
}


addSubdirs(thirdparty)
addSubdirs(core)
addSubdirs(extensions, core dvinputoutput)
addSubdirs(main, dvinterface extensions thirdparty)

# dvinputoutput and dvinterface use explicit .pro files (not .subdir)
SUBDIRS += dvinputoutput dvinterface
dvinputoutput.file = dvinputoutput/dviewinputoutput.pro
dvinputoutput.depends = core
dvinterface.file = dvinterface/dviewinterface.pro
dvinterface.depends = core dvinputoutput
