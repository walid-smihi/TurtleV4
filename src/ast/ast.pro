TEMPLATE = lib
CONFIG += staticlib
TARGET = ast

INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/../parser
INCLUDEPATH += $$PWD/../expressions
INCLUDEPATH += $$PWD/../GUI

HEADERS += ./BlockNode.hh ./ProgramNode.hh ./StmtNode.hh ./FunctionDefNode.hh ./MoveNode.hh ./TurnNode.hh ./ColorNode.hh ./DrawNode.hh ./CallNode.hh ./ControlNodes.hh ./CondNode.hh ./CellCondNode.hh ./NotCondNode.hh ./TargetNode.hh ./TargetCondNode.hh
SOURCES += ./BlockNode.cc ./ProgramNode.cc ./StmtNode.cc ./MoveNode.cc ./TurnNode.cc ./ColorNode.cc ./DrawNode.cc ./CallNode.cc ./ControlNodes.cc ./CellCondNode.cc ./NotCondNode.cc ./TargetNode.cc ./TargetCondNode.cc
DEFINES += MAKE_TEST_LIB
QT += widgets
