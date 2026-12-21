//------------------------------------------------------------------
//
// File: DhH5Slab.h
//
// Purpose: Header file of the DhH5Slab class
//
// Version: $Id: DhH5Slab.h,v 1.1 2003/10/06 23:06:44 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHH5SLAB_H
#define _DHH5SLAB_H

#include "DhBasicException.h"
#include <H5Cpp.h>
#include <vector>

/**
 * Tells that there are Not Equal RANKS of the vectors (actually sizes).
 */
#define DHH5SLAB_NE_NDIMS 1000

// Tells that there is a negative value in one of the vectors.  The
// number of the vector is passed as a parameter of the thrown object:
// 0 - lowerCorner, 1 - thickness, 2 - stride
#define DHH5SLAB_NEGATIVE_VALUE 1001

// Tells that there is a nonpositive value in one of the vectors.  The
// number of the vector is passed as a parameter of the thrown object:
// 0 - lowerCorner, 1 - thickness, 2 - stride
#define DHH5SLAB_NONPOSITIVE_VALUE 1002

/**
 * The class for handling slab information.  It is responsible for
 * creating an object that has meaningful information about a slab.
 * 
 * All values passed in the constructor are expressed in grid points.
 *
 * Stride is the number by which a coordinate is increased before
 * taking next grid value.  For example, let the grid be
 * two-dimensional, and stride be {1, 2}.  That after having taken the
 * value of the grid at {0, 0}, the next grid positions will be 
 * {0, 2}, {0, 4}, ... , {1, 0}, {1, 2}, etc.
 */

class DhH5Slab
{
 public:
  /**
   * Constructor
   *
   * Creates an empty slab.
   */
  DhH5Slab();
  
  /**
   * Constructor
   *
   * @param _lowerCorner a vector which contains coordinates of the
   * lower corner
   *
   * @param _thickness a vector which contains thickness of the slab
   *
   * @param _stride a vector which contains the stride
   */

  DhH5Slab(const std::vector < hssize_t > &_lowerCorner,
	   const std::vector < hsize_t > &_thickness,
	   const std::vector < hsize_t > &_stride);
  
  /**
   * Sets values of the slab.
   *
   * @param _lowerCorner a vector which contains coordinates of the
   * lower corner
   *
   * @param _thickness a vector which contains thickness of the slab
   *
   * @param _stride a vector which contains the stride
   */
  void set(const std::vector < hssize_t > &_lowerCorner,
	   const std::vector < hsize_t > &_thickness,
	   const std::vector < hsize_t > &_stride);

  /**
   * Returns the vector of the lower corner.
   *
   * @return the vector of the lower corner
   */
  std::vector < hssize_t > getLowerCorner() const;

  /**
   * Returns the vector of thickness.
   *
   * @return the vector of thickness
   */
  std::vector < hsize_t > getThickness() const;

  /**
   * Returns the vector of stride.
   *
   * @return the vector of stride
   */
  std::vector < hsize_t > getStride() const;

  /**
   * Returns the rank of the space described by the slab.
   */
  int getNdims() const;

 private:
  /**
   * Figures out the rank of the space from lengths of the input
   * vectors.
   */
  void workNdims();

  /**
   * Checks if the values in the lists are correct.
   */
  void validate() const;

  /**
   * Stores the value of rank.
   */
  int ndims;
  
  /**
   * Stores: 1) the vector of the lower corner as data[0], the vector
   * of thickness as data[1] and the vector of stride as data[2]
   */

  std::vector < hssize_t > lowerCorner;
  std::vector < hsize_t > thickness;
  std::vector < hsize_t > stride;
};


#endif
