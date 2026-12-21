## ############################################################
##
## File:        Makefile.am
##
## Version:     $Id: Makefile.am,v 1.9 2003/10/30 10:00:27 ijs Exp $
##
## dxhdf5 Project, University of Colorado
##
## ############################################################ 

DOXYGEN = @DOXYGEN@

datadir = $(prefix)/html/modules

data_DATA = ImportHDF5Field.html ImportHDF5Species.html	\
ImportHDF5FieldUsage1.jpg ImportHDF5FieldUsage2.jpg	\
ImportHDF5FieldUsage3.jpg ImportHDF5FieldUsage4.jpg	\
ImportHDF5FieldUsage5.jpg ImportHDF5FieldUsage6.jpg	\
ImportHDF5FieldUsage7.jpg ImportHDF5SpeciesUsage1.gif	\
ImportHDF5SpeciesUsage2.gif ImportHDF5SpeciesUsage3.gif	\
ImportHDF5SpeciesUsage4.gif

EXTRA_DIST = ImportHDF5Field.html.in ImportHDF5Species.html.in	\
ImportHDF5FieldUsage1.jpg ImportHDF5FieldUsage2.jpg		\
ImportHDF5FieldUsage3.jpg ImportHDF5FieldUsage4.jpg		\
ImportHDF5FieldUsage5.jpg ImportHDF5FieldUsage6.jpg		\
ImportHDF5FieldUsage7.jpg ImportHDF5SpeciesUsage1.gif		\
ImportHDF5SpeciesUsage2.gif ImportHDF5SpeciesUsage3.gif		\
ImportHDF5SpeciesUsage4.gif


DISTCLEANFILES = ImportHDF5Field.html ImportHDF5Species.html

# For building the C++ API documentation.
apidocs:
	@if test -n "$(DOXYGEN)"; then					\
	        $(DOXYGEN) ./dxhdf5.dox;				\
	else								\
		echo "doxygen was not found during configuration.";	\
		exit 1;							\
	fi

