################################################################################
##
## Source-directory Makefile.am
## Processing Makefile.am with automake produces Makefile.in
##
## Copyright © 2008, 2009, 2010 Spencer A. Buckner
## http://savannah.gnu.org/projects/gsegrafix
##
## This file is part of GSEGrafix, a scientific and engineering plotting program.
##
## This program is free software: you can redistribute it and/or modify
## it under the terms of the GNU General Public License as published by
## the Free Software Foundation, either version 3 of the License, or
## (at your option) any later version.
##
## This program is distributed in the hope that it will be useful,
## but WITHOUT ANY WARRANTY; without even the implied warranty of
## MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
## GNU General Public License for more details.
##
## You should have received a copy of the GNU General Public License
## along with this program.  If not, see <http://www.gnu.org/licenses/>.
##
################################################################################

bin_PROGRAMS = gsegraf gsegrafix nsa


noinst_LIBRARIES = libgsegrafix.a

libgsegrafix_a_CFLAGS = $(GNOME_CFLAGS) $(PANGO_CAIRO_CFLAGS)


libgsegrafix_a_SOURCES = \
AutoScale.c \
AutoScale.h \
AxesEqual.c \
AxesEqual.h \
AxisLimits.c \
AxisLimits.h \
CheckParamData.c \
CheckParamData.h \
Clip.c \
Clip.h \
ColorPlot2d.c \
ColorPlot2d.h \
ColorPlot3d.c \
ColorPlot3d.h \
ContourPlot2d.c \
ContourPlot2d.h \
ContourPlot3d.c \
ContourPlot3d.h \
DataMinMax.c \
DataMinMax.h \
DataMinMax3d.c \
DataMinMax3d.h \
DrawAxisLabels.c \
DrawAxisLabels.h \
DrawBackgroundImage.c \
DrawBackgroundImage.h \
DrawContours3d.c \
DrawContours3d.h \
DrawDateTime.c \
DrawDateTime.h \
DrawGraph.c \
DrawGraph.h \
DrawGrid.c \
DrawGrid.h \
DrawGrid2d.c \
DrawGrid2d.h \
DrawGrid3d.c \
DrawGrid3d.h \
DrawGridLog.c \
DrawGridLog.h \
DrawImage.c \
DrawImage.h \
DrawLabels3d.c \
DrawLabels3d.h \
DrawLegend.c \
DrawLegend.h \
DrawLines.c \
DrawLines.h \
DrawLines2d.h \
DrawSymbols.c \
DrawSymbols.h \
DrawText.c \
DrawText.h \
DrawTickLabels.c \
DrawTickLabels.h \
DrawTickLabels2d.c \
DrawTickLabels2d.h \
DrawTickLabelsLog.c \
DrawTickLabelsLog.h \
DrawTickMarks.c \
DrawTickMarks.h \
DrawTickMarks3d.c \
DrawTickMarks3d.h \
FileRead.c \
FileRead.h \
FileRead3d.c \
FileRead3d.h \
GetAxisLabelPixbufs.c \
GetAxisLabelPixbufs.h \
GetWindowCoords.c \
GetWindowCoords.h \
Histogram.c \
Histogram.h \
Initialize3d.c \
Initialize3d.h \
InitializePlot.c \
InitializePlot.h \
InitializeVariables.c \
InitializeVariables.h \
MeshPlot3d.c \
MeshPlot3d.h \
Misc.c \
Misc.h \
PlotBox.h \
PlotData2d.c \
PlotData2d.h \
PlotData3d.c \
PlotData3d.h \
PlotEllipses.c \
PlotEllipses.h \
PlotInterp3d.c \
PlotInterp3d.h \
PlotLines.c \
PlotLines.h \
PlotNormal3d.c \
PlotNormal3d.h \
PlotPoints3d.c \
PlotPoints3d.h \
PlotRectangles.c \
PlotRectangles.h \
PlotSymbols.c \
PlotSymbols.h \
PolarPlot.c \
PolarPlot.h \
ReadParamFile.c \
ReadParamFile.h \
ZoomIn.c \
ZoomIn.h \
ZoomOut.c \
ZoomOut.h \
gse-cairo.c \
gse-cairo.h \
gse-context.c \
gse-context.h \
gsegraf.h






gsegraf_LDADD = libgsegrafix.a

gsegraf_CFLAGS = $(GNOME_CFLAGS) \
	 $(GNOME_PRINT_CFLAGS) \
	-DPREFIX=\""$(prefix)"\" \
	-DSYSCONFDIR=\""$(prefix)/etc"\" \
	-DDATADIR=\""$(prefix)/share"\" \
	-DLIBDIR=\""$(prefix)/lib"\"


gsegraf_LDFLAGS = $(GNOME_LIBS) \
	 $(GNOME_PRINT_LIBS) -lm


gsegraf_SOURCES = \
 CreateMenuBar.c \
 CreateMenuBar.h \
 Dialogs.c \
 Dialogs.h \
 EditMenu.c \
 EditMenu.h \
 EventHandler.c \
 EventHandler.h \
 FileMenu.c \
 FileMenu.h \
 GSEGraf.c \
 HelpMenu.c \
 HelpMenu.h \
 ViewMenu.c \
 ViewMenu.h \
 gse-ui.h





gsegrafix_CFLAGS = $(GNOME_CFLAGS) \
	 $(GNOME_PRINT_CFLAGS) \
  -DPREFIX=\""$(prefix)"\" \
  -DDATADIR=\""$(prefix)/share"\" \
  -DSYSCONFDIR=\""$(prefix)/etc"\" \
  -DLIBDIR=\""$(prefix)/lib"\"\
  -I$(top_srcdir)

gsegrafix_LDFLAGS = $(GNOME_LIBS)


gsegrafix_SOURCES = \
 Dialogs.c \
  Dialogs.h \
  GSEGrafix.c \
  HelpMenu.c \
  HelpMenu.h \
  gsegrafix.h






# New simple application

nsa_LDADD = libgsegrafix.a

nsa_CFLAGS = $(GTK_CFLAGS) $(GNOME_CFLAGS)

nsa_LDFLAGS = $(GTK_LIBS) -lm $(GNOME_LIBS)


nsa_SOURCES = nsa.c
