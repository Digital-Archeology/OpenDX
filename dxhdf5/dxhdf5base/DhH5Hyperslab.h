//------------------------------------------------------------------
//
// File: DhHyperslab.h
//
// Purpose: Header file of the DhHyperslab class
//
// Version: $Id: DhH5Hyperslab.h,v 1.2 2006/11/11 18:53:41 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHH5HYPERSLAB_H
#define _DHH5HYPERSLAB_H

#include "DhGeneral.h"
#include "DhBasicException.h"
#include "DhDXGeneral.h"
#include "DhH5Slab.h"
#include <H5Cpp.h>
#include <vector>

/**
 * This type of exeption can be thrown at the time of constricting an
 * object, when the ndims of the slab and the size of the 'dims'
 * vector differ.  The number of dimensions of the slab is passed as
 * the 1st entry in the vector of the exception.  The number of
 * elements of the 'dims' vector is in the 2nd entry of the vector.
 */
#define DHH5HYPERSLAB_NE_NDIMS 2000

/**
 * This type of exception can be thrown when in the slab object there
 * is a too big value.  Using the 'getParameters' method of the thrown
 * object, one can get vector of integers that describes what was
 * wrong.  The 1st entry of the vector tells which array contained
 * wrong data (0 - lower corner, 1 - thickness, 2 - stride).  The 2nd
 * tells the wrong value, and the 3rd element tells the maximum
 * allowed value.
 */

#define DHH5HYPERSLAB_TOOBIG_VALUE 2001

/**
 * The class for handling hyperslab information.  It is responsible
 * for creating an object based on the information from the slab
 * object and the dimensions of the space.
 *
 * The hyperslab notion is taken from the HDF5 library.  */

class DhH5Hyperslab
{
 public:
  /**
   * Constructor
   *
   * Constructs an empty hyperslab.*/
  DhH5Hyperslab();

  /**
   * Constructor
   *
   * Constructs a hyperslab based on the slab and sizes of dimensions.
   *
   * @param slab the slab object
   *
   * @param dims a vector of sizes in each dimension */
  DhH5Hyperslab(const DhH5Slab &slab,
		const std::vector < hsize_t > &dims);
  
  /**
   * Sets the new values of the hyperslab.
   *
   * @param slab the slab
   * 
   * @dims sizez of dimensions */
  void set(const DhH5Slab &slab,
	   const std::vector < hsize_t > &dims);
  
  /**
   * Returns the vector of start.
   *
   * @return the vector of start */
  std::vector < hsize_t > getStart() const;

  /**
   * Returns the vector of stride.
   *
   * @return the vector of stride */
  std::vector < hsize_t > getStride() const;

  /**
   * Returns the vector of count.
   *
   * @return the vector of count */
  std::vector < hsize_t > getCount() const;

  /**
   * Returns the vector of block.
   *
   * @return the vector of block */
  std::vector < hsize_t > getBlock() const; 

  /**
   * Returns the ndims of the space described by the hyperslab.  */
  int getNdims() const;

  /**
   * Returns string that contains values of start.  The string is
   * formated in this way: "'start'={..}"  */
  std::string printStart() const;

  /**
   * Returns string that contains values of stride.  The string is
   * formated in this way: "'stride'={..}"  */
  std::string printStride() const;

  /**
   * Returns string that contains values of count.  The string is
   * formated in this way: "'count'={..}"  */
  std::string printCount() const;

  /**
   * Returns string that contains values of block.  The string is
   * formated in this way: "'block'={..}"
   *
   * @return the formated string */
  std::string printBlock() const;

  /**
   * Returns a string that contains description of the hyperslab. */
  std::string print() const;
   
  /**
   * Returns the number of points in the hyperslab.
   */
  hssize_t getNpoints();
 
 private:
  /**
   * Converts the data from the slab to hyperslab
   */
  void convert();

  /**
   * Checks the slab data for consistency with the dimension sizes.
   */
  void checkSlab() const;

  /**
   * Ascribes dafault data to vectors of the slab.
   */
  void ascribeDefault();

  /**
   * Works the number of points in the hyperslab.
   */
  void workNpoints();
  
  /**
   * Stores the number of dimensions.
   */
  int ndims;
  
  /**
   * Stores the sizes of dimensions.
   */
  std::vector < hsize_t > dims;
  
  /**
   * Stores the number of points.
   */
  hssize_t npoints;

  /**
   * Stores the values of the start vector.
   */
  std::vector < hsize_t > start;

  /**
   * Stores the values of the stride vector.
   */
  std::vector < hsize_t > stride;

  /**
   * Stores the values of the count vector.
   */
  std::vector < hsize_t > count;

  /**
   * Stores the values of the block vector.
   */
  std::vector < hsize_t > block;

  /**
   * The following store a copy of block's arrays.  We need the
   * copies, because we might need to write some values, if no values
   * were provided by the block. */

  std::vector < hssize_t > lowerCorner;
  std::vector < hsize_t > thickness;
  std::vector < hsize_t > slabStride;
};

#endif
