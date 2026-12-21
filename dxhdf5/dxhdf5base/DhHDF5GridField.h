//------------------------------------------------------------------
//
// File: DhHDF5GridField.h
//
// Purpose: Definition of the class that loads from an HDF5 file a
//          field based on a uniform grid.
//
// Version: $Id: DhHDF5GridField.h,v 1.2 2003/10/08 04:49:47 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHHDF5GRIDFIELD_H
#define _DHHDF5GRIDFIELD_H

#include "DhOpenDX.h"

#include "DhGeneral.h"
#include "DhDXGeneral.h"
#include "DhH5General.h"
#include "DhDXDebug.h"
#include "DhDXException.h"
#include "DhH5Hyperslab.h"
#include "DhH5Slab.h"
#include "DhGridField.h"
#include "DhH5FieldFile.h"

#include <H5Cpp.h>
#include <string>

/**
 * The class reads a field based on a uniform grid from an HDF5 file
 * and creates an OpenDX field.  */

class DhHDF5GridField : public DhGridField
{
 public: 
  /**
   * Creates an empty field, and sets the debug object.
   *
   * @param _debugObj the debug object
   */
  DhHDF5GridField(DhDXDebug &_debugObj);

  /**
   * Cretes a field, and reads in the data.
   *
   * @param _fileName the file name
   *
   * @param _datasetName the name of the dataset with the field desctiption
   *
   * @param _slab the desctipion of the slab
   *
   */
  void create(const std::string &_fileName,
	      const std::string &_datasetName,
	      const DhH5Slab &_slab,
	      bool _vectorImport);

  /**
   * Prints debug information.
   */
  void printDebugInfo();


 private:
  DhHDF5GridField(const DhHDF5GridField &);
  DhHDF5GridField &operator=(const DhHDF5GridField &);
  
  std::string fileName;
  std::string datasetName;
  DhH5Slab slab;
  DhH5FieldFile file;
  Type elementDXType;
  bool vectorImport;

  /**
   * Stores the debug object.
   */
  DhDXDebug &debugObj;
};

#endif
