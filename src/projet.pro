TEMPLATE = subdirs

SUBDIRS += expressions ast tortue

expressions.subdir = expressions
ast.subdir = ast

tortue.subdir = .
tortue.file = tortue.pro
tortue.depends = expressions ast
