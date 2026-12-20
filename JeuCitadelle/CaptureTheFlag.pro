TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle qt

TARGET = CaptureTheFlag

SOURCES += \
    main.cpp \
    labyrinthe.cpp \
    affichage.cpp \
    jeu.cpp \
    chemin.cpp \
    scores.cpp

HEADERS += \
    type.h \
    constantes.h \
    labyrinthe.h \
    affichage.h \
    jeu.h \
    chemin.h \
    scores.h

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

# Dossier contenant regles.txt, scores.yaml et niveaux/ :
# Qt Creator lance le programme depuis le dossier de build, il faut donc un chemin absolu.
DEFINES += DATA_DIR=\\\"$$PWD/\\\"

DISTFILES += \
    regles.txt \
    scores.yaml \
    config.yaml \
    niveaux/niveau1.yaml \
    niveaux/niveau2.yaml \
    niveaux/niveau3.yaml \
    niveaux/niveau4.yaml \
    niveaux/niveau5.yaml
