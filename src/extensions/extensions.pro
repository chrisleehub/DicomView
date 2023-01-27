
TEMPLATE = subdirs 

SUBDIRS = dvmpr2d \
          dv2dviewer \
          dv3dviewer \
          dvpdf


dvmpr2d.file = dvmpr2d/dviewmpr2d.pro
dv2dviewer.file = dv2dviewer/dview2dviewer.pro
dv3dviewer.file = dv3dviewer/dview3dviewer.pro
dvpdf.file = dvpdf/dviewpdf.pro

include(../pri/extensions.pri)

for(dir, SUBDIRS) {
    !exists($$dir) {
        SUBDIRS -= $$dir
    }
    !contains(MAIN_EXTENSIONS, $$dir) {
        SUBDIRS -= $$dir
    }
}

include(../pri/compilationtype.pri)
