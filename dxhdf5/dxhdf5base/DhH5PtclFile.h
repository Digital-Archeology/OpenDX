//------------------------------------------------------------------
//
// File: DhH5PtclFile.h
//
// Purpose: Definition of the class for handling an HDF5 file that
//          contains particle description.
//
// Version: $Id: DhH5PtclFile.h,v 1.4 2006/11/11 18:53:41 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHH5PTCLFILE_H
#define _DHH5PTCLFILE_H

#include "DhOpenDX.h"

#include "DhGeneral.h"
#include "DhH5General.h"
#include "DhDXDebug.h"
#include "DhDXException.h"

#include <H5Cpp.h>
#include <stdlib.h>
#include <algorithm>

/**
 * The class for handling an HDF5 file that contains the description
 * of particles. */

class DhH5PtclFile
{
 public:
  /**
   * Constructor
   *
   * @param _debugObj the debug object
   */
  DhH5PtclFile(DhDXDebug &_debugObj);

  /**
   * Opens a file, and a dataset with the slab conditions.
   *
   * @param _fileName the file name
   *
   * @param _datasetName the dataset name
   */
  void open(const std::string _fileName,
	    const std::string _datasetName = std::string());

  /**
   * Returns the data type of the dataset.
   *
   * @return the data type of the dataset
   */
  H5::FloatType getDataType() const;

  /**
   * Returns the number of spatial dimensions of particles.
   *
   * @return a vector with sizes of dimensions
   */
  int getNumSpatialDims() const;
  
  /**
   * Returns the number of elements (of the type returned by the
   * function getDataType) that compose one particle.
   *
   * @return the number of elements */
  int getPtclLength() const;

  /**
   * Returns the name of the dataset.
   *
   * @return the name of the dataset
   */
  std::string getDatasetName() const;

  /**
   * Returns the number of particles of the dataset.
   */
  hsize_t getNparticles();

  /**
   * Reads the data.
   *
   * @param ptr pointer to memory where the data will be loaded
   *
   * @param type the type to which the dataset data will be converted
   * when reading
   *
   * @param start the number of the particle in the dataset from which
   * the loading will start
   *
   * @param length the lenght of the block to load
   */
  unsigned int read(void *ptr, H5::FloatType type, 
		    hsize_t start, hsize_t length);

  /**
   * Prints the debug information.
   */
  void printDebugInfo();
  

 private:
  /**
   * Disabled.  Not implemented.
   */
  DhH5PtclFile(const DhH5PtclFile &);

  /**
   * Disabled.  Not implemented.
   */
  DhH5PtclFile &operator=(const DhH5PtclFile &);

  /**
   * Checks if the field data is of the H5T_FLOAT class
   */
  void check();

  /**
   * Opens the file, and gets the dataset and the dataspace.
   */
  void openFile();

  /**
   * Gets the file's attributes.
   */
  void getFileAttr();

  /**
   * Stores the file name;
   */
  std::string fileName;

  /**
   * Stores the dataset name.
   */
  std::string datasetName;

  /**
   * The HDF5 file object.
   */
  H5::H5File file;

  /**
   * The HDF5 dataset object.
   */
  H5::DataSet dataset;

  /**
   * The HDF5 dataspace object.
   */
  H5::DataSpace dataspace;

  /**
   * Stores the number of dimensions of the dataset.
   */
  int ndims;

  /**
   * Stores the sizes of dimensions of the dataset.
   */
  std::vector< hsize_t > dims;

  /**
   * Stores the value of the attribute "numSpatialDims".
   */
  int numSpatialDims;

  /**
   * Stores the debug object
   */
  DhDXDebug &debugObj;
};

#endif
