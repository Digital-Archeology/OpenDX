//------------------------------------------------------------------
//
// File: DhDXPtclField.h
//
// Purpose: Definition of the class that handles particle fields.
//
// Version: $Id: DhDXPtclField.h,v 1.2 2003/10/08 04:49:46 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHDXPTCLFIELD_H
#define _DHDXPTCLFIELD_H

#include "DhOpenDX.h"
#include "DhGeneral.h"
#include "DhDXDebug.h"
#include "DhDXException.h"
#include "DhField.h"
#include <vector>

/**
 * This class creates a particle field.  Each particle has a position
 * and data.
 *
 * The OpenDX field encapsulated in an object is created at the time
 * of creating this object.  
 */

class DhDXPtclField : public DhField
{
 public:
  /**
   * Creates an empty field.
   *
   * @param _debugObj the debug object
   */
  DhDXPtclField(DhDXDebug &_debugObj);

  ~DhDXPtclField();
 
  /**
   * Creates a field.
   *
   * @param _type the type of the data, can be only TYPE_FLOAT or
   * TYPE_DOUBLE
   *
   * @param _numSpatialDim the number of coordinates of a particle
   * 
   * @param _ptclLength the number of elements in a particle
   * describtion
   */
  void create(Type _type, 
	      unsigned int _numSpatialDim, 
	      unsigned int _ptclLength);
  
  /**
   * Prints information about the field.
   */
  void printDebugInfo();

  /**
   * Adds all particles from the given buffer.  No selection is done
   * here.
   *
   * @param number the number of particles to be added
   *
   * @param positions the pointer to memory with positions
   *
   * @param data the pointer to memory with data */
  void addPtcls(unsigned int number, Pointer positions, Pointer data);

  /**
   * Returns the number of particles of the field.
   */
  unsigned int getNparticles();

  /**
   * Completes the field.
   *
   * Here the 'positions' and 'data' components are added to the
   * field.  Also the field is completed.
   */
  void complete();

 private:
  /**
   * Disabled.  Not implemented.
   */
  DhDXPtclField(const DhDXPtclField &);

  /**
   * Disabled.  Not implemented.
   */
  DhDXPtclField &operator=(const DhDXPtclField &);

  /**
   * Creates an array for positions.
   */
  void createPositions();

  /**
   * Verifies if the passed arguments are correct.
   */
  void verifyArgs();
  
  /**
   * Creates an array for data.
   */
  void createData();

  /**
   * Stores the type of the field.
   */
  Type type;

  /**
   * Stores the number of particles.
   */
  unsigned int nparticles;

  /**
   * Stores the the number of elements in a particle description.  
   */
  unsigned int ptclLength;

  /**
   * Stores the number of coordinates of a particle.
   */
  unsigned int positionLength;

  /**
   * Stores the number of elements of a particle's data.
   */
  unsigned int dataLength;

  /**
   * Stores the "positions" array.
   */
  Array positionsArray;

  /**
   * Stores the "data" array.
   */
  Array dataArray;

  /**
   * Stores the debug object.
   */
  DhDXDebug &debugObj;
};

#endif

