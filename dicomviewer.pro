




include(src/pri/compilationtype.pri)

SUBDIRS += src
TEMPLATE = subdirs
CONFIG += warn_on \
          qt \
          thread \
          ordered
