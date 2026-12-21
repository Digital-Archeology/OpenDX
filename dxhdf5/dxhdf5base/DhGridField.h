//------------------------------------------------------------------
//
// File: DhGridField.h
//
// Purpose: Definition of the class that handles fields based on 
//          uniform grids.
//
// Version: $Id: DhGridField.h,v 1.2 2003/10/08 04:49:47 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHGRIDFIELD_H
#define _DHGRIDFIELD_H

#include "DhOpenDX.h"
#include "DhGeneral.h"
#include "DhDXDebug.h"
#include "DhDXException.h"
#include "DhField.h"
#include <sstream>
#include <vector>

/**
 * This class creates a field based on a uniform grid.
 *
 * The OpenDX field encapsulated in an object is created at the time
 * of creating this object.  The complete field is created when the
 * member function #create is called.
 *
 * The OpenDX field can be obtained with the method 'getField', and
 * the address to the memory area that stores the data of the field
 * can be obtained with the method 'getData'.  */

class DhGridField : public DhField
{
 public:
  /**
   * Creates an empty field.
   *
   * @param _debugObj the debug object
   */
  DhGridField(DhDXDebug &_debugObj);
 
  /**
   * Creates a field based on a uniform grid.
   *
   * @param _type the format of data of the field; can be either
   * OpenDX types: TYPE_FLOAT or TYPE_DOUBLE 
   *
   * @param _dims the vector of integers that provides sizes of
   * dimensions; the number of entries in the vector tells the rank of
   * the field
   *
   * @param _origin coordinates of the lower corner; the number of
   * elements in this vector must equal to the rank of the field
   * 
   * @param _delta stores delta in each dimension; the number of
   * elements in this vector must equal to the rank of the field 
   */ 
  void create(Type _type, Category _category,
	      int _element_rank, int *_shape,
	      const std::vector < unsigned int > &_dims,
	      const std::vector< float > &_origin, 
	      const std::vector< float > &_delta);

  /**
   * Returns the pointer to the data of the field.  The returned value
   * is always up-to-date, even though there might have been some
   * operations executed that change the size of the "data" component
   * of the field.
   *
   * @return the pointer to memory where the data of the field is
   * stored */
  void *getData();
  
 private:
  /**
   * Verifies the arguments which were passed with the create method.
   */
  void verifyArgs();

  /**
   * Computes other member variables of the class.  
   */
  void compute();

  /**
   * Prints information about the field.
   */
  void printDebugInfo();

  /**
   * Disabled.  Not implemented.
   */
  DhGridField(const DhGridField &);

  /**
   * Disabled.  Not implemented.
   */
  DhGridField &operator=(const DhGridField &);
  
  /**
   * Creates the 'data' component of the field.
   */
  void createData();
  
  /**
   * Creates the 'connections' component of the field.
   */
  void createConnections();

  /**
   * Creates the 'positions' component of the field.
   */
  void createPositions();

  /**
   * If 'true' then the member function 'compute' was called.
   */
  bool computed;

  /**
   * If 'true' then the class stores a constructed field.
   */
  bool created;


  /******************************************************
   * THIS IS A SECTION WITH THE PARAMETERS OF THE FIELD *
   ******************************************************/

  /**
   * Stores the type of a field element.
   */
  Type type;
  
  /**
   * Stores the category of a field element.
   */
  Category category;
  
  /**
   * Stores the rank of a field element.
   */
  int element_rank;
  
  /**
   * Stores the pointer to the sizes of a filed element.
   */
  int *shape;
  
  /**
   * Stores the original "dims" which was passed to the "create"
   * member function.
   */
  std::vector < unsigned int > dims;

  /**
   * Stores the original "origin" which was passed to the "create"
   * member function.  */
  std::vector < float > origin;

  /**
   * Stores the original "delta" which was passed to the "create"
   * member function.  */
  std::vector < float > delta;

  /**
   * Stores the debug object.
   */
  DhDXDebug &debugObj;

  /*******************************************************************
   * THE FOLLOWING CAN BE USED AFTER THE "compute" MEMBER WAS CALLED *
   *******************************************************************/

  /**
   * Stores the rank of the field.
   */
  unsigned int rank;

  /**
   * Stores the number of grid positions (points) of the field which
   * is size_0 * size_1 * ... * size_{rank - 1}.
   */
  unsigned int npoints;

  /**
   * Stores sizes of dimensions as they are passed to OpenDX
   */
  std::vector < int > openDXDims;
  
  /**
   * Stores the "origin" attribute as it is passed to OpenDX.
   */
  std::vector < float > openDXOrigin;

  /**
   * Stores the "delta" attribute as it is passed to OpenDX.
   */
  std::vector < float > openDXDelta;
};

#endif

