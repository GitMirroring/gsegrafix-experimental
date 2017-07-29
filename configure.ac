################################################################################
#
# Copyright © 2008, 2009, 2010, 2011 Spencer A. Buckner
# http://savannah.gnu.org/projects/gsegrafix
#
# This file is part of GSEGrafix, a scientific and engineering plotting program.
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.
#
################################################################################

# Initialization
AC_PREREQ([2.63])
AC_INIT([gsegrafix-experimental], [1.0.7.2], [http://savannah.gnu.org/projects/gsegrafix])
AC_CONFIG_SRCDIR([src/DrawGraph.c])
AC_CONFIG_MACRO_DIRS([m4])
AC_CONFIG_HEADERS([config.h])
AM_INIT_AUTOMAKE
LT_INIT

# Checks for programs
AC_PROG_CC
AC_PROG_INSTALL

# Checks for libraries

# Checks for header files
AC_CHECK_HEADERS([float.h string.h])

# Checks for typedefs, structures, and compiler characteristics
AC_TYPE_SIZE_T

# Checks for library functions
AC_FUNC_MALLOC
AC_CHECK_FUNCS([memset snprintf strchr strrchr])
AC_SEARCH_LIBS([roundl], [m])
AC_SEARCH_LIBS([floor], [m])
AC_SEARCH_LIBS([ceil], [m])
AC_SEARCH_LIBS([sin], [m])
AC_SEARCH_LIBS([cos], [m])
AC_SEARCH_LIBS([pow], [m])
AC_SEARCH_LIBS([sqrt], [m])

# Checks for GNOME et. al.
GLIB_MODULES="glib-2.0 >= 2.42.0"
PKG_CHECK_MODULES(GLIB, $GLIB_MODULES)

GDK_MODULES="gdk-3.0 >= 3.14"
PKG_CHECK_MODULES(GDK, $GDK_MODULES)

GTK_MODULES="gtk+-3.0 >= 3.14"
PKG_CHECK_MODULES(GTK, $GTK_MODULES)

CAIRO_MODULES="cairo >= 1.14.0"
PKG_CHECK_MODULES(CAIRO, $CAIRO_MODULES)

PANGO_MODULES="pango >= 1.36.0, pangocairo >= 1.36.0"
PKG_CHECK_MODULES(PANGO, $PANGO_MODULES)

GDK_PIXBUF_MODULES="gdk-pixbuf-2.0 >= 2.31.0"
PKG_CHECK_MODULES(GDK_PIXBUF, $GDK_PIXBUF_MODULES)

AC_SUBST(GLIB_MODULES)
AC_SUBST(GDK_MODULES)
AC_SUBST(CAIRO_MODULES)
AC_SUBST(PANGO_MODULES)
AC_SUBST(GDK_PIXBUF_MODULES)

# Generate files
AC_CONFIG_FILES([Makefile])
AC_OUTPUT
