//------------------------------------------------------------------
//
// File: DhDXInput.h
//
// Purpose: Header file for the class handling the inputs
//          from OpenDX
//
// Version: $Id: DhDXInput.h,v 1.2 2003/10/13 23:35:33 cary Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHDXINPUT_H
#define _DHDXINPUT_H

#include "DhOpenDX.h"
#include "DhDXGeneral.h"
#include "DhDXException.h"

#include <string>
#include <vector>
#include <sstream>

/**
 * This class is responsible for loading and storing inputs from
 * OpenDX.  It handles the integer, string and a list of integers
 * input types.  
 */

template < class T >
class DhDXInput {

  public:
/**
 * Constructor
 *
 * Creates an object and reads in the value of the input.
 *
 * @param _name the name of the input
 * @param _index the index of the input
 * @param in the pointer to the array of inputs
 */
    DhDXInput(const char *_name, int _index, Object *in);

/**
 * Returns the value of the input.
 *
 * @return the value of the input
 */
    T getValue(){
      return value;
    }

/**
 * Tells if the input was NULL, i.e. (null)
 *
 * @return 0 if the input was given, 1 if the input was NULL 
 */
    int isNull(){
      return null;
    }

/**
 * Produces a string of the form:
 * <input_name> = <value>
 */
    std::string print();

 private:
/**
 * Stores the value of the input.
 */
  T value;

/**
 * Stores the name of the input.
 */
  std::string name;

/**
 * Stores the index of the variable
 */
  int index;

/**
 * If the input was NULL, i.e. (null), then the value of this
 * variable is 1, otherwise it's 0.
 */
  int null;  
};

typedef DhDXInput< int > DhDXIntInput;
typedef DhDXInput< float > DhDXFloatInput;
typedef DhDXInput< std::string > DhDXStringInput;
typedef DhDXInput< std::vector< int > > DhDXIntVecInput;

/*
//------------------------------------------------------------------
// Section of member functions for the 'int' type
//------------------------------------------------------------------

// constructor for the integer input
template<>
DhDXInput< int >::DhDXInput(const char *_name, int _index, Object *in) {


  name = _name;
  index = _index;

  null = (in[index] == NULL);
// This is the default value if the parameter is left blank.
  value = 0;

  if (!null && (DXExtractInteger(in[index], &value) == NULL))
    throw DhDXException(ERROR_BAD_PARAMETER, "Input '" + name +
			"' must be null or an integer.");
}

// print the input to a string
// template<>
std::string DhDXInput< int >::print() {

  std::ostringstream toPrint;
  toPrint << "'" << name.c_str() << "'=";
  if (null) toPrint << "(null)";
  else toPrint << value;
  return toPrint.str();

}

//------------------------------------------------------------------
// Section of member functions for the 'float' type
//------------------------------------------------------------------

// constructor for the float input
template<>
DhDXInput< float >::DhDXInput(const char *_name, int _index, Object *in) {


  name = _name;
  index = _index;

  null = (in[index] == NULL);
// This is the default value if the parameter is left blank.
  value = 0;

  if (!null && (DXExtractFloat(in[index], &value) == NULL))
    throw DhDXException(ERROR_BAD_PARAMETER, "Input '" + name +
			"' must be null or a float.");
}

// print the input to a string
// template<>
std::string DhDXInput< float >::print() {

  std::ostringstream toPrint;

  toPrint << "'" << name.c_str() << "'=";

  if (null)
    toPrint << "(null)";
  else
    toPrint << value;

  return toPrint.str();
}

//------------------------------------------------------------------
// Section of member functions for the 'vector< int >' type
//------------------------------------------------------------------

// constructor for the input of the type 'list of integers'
template<>
DhDXInput< std::vector < int > >::DhDXInput(const char *_name,
					    int _index, Object *in) {  

  name = _name;  
  index = _index;

  null = (in[index] == NULL);

  if (!null)    
    {
      if (DXGetObjectClass( in[index] ) == CLASS_ARRAY)
	{
	  Type type;
	  Array array = (Array) in[index];
	  int n_elem;

	  DXGetArrayInfo(array, &n_elem, &type, NULL, NULL, NULL);  

	  // if the array has integers, then finaly copy them
	  if (type == TYPE_INT)
	    {
	      int *data;
	      data = (int *)DXGetArrayData(array);
	      value.resize(n_elem);
	      for (;n_elem--;)
		value[n_elem] = data[n_elem];

	      goto end;
	    }
	}
      
      throw DhDXException(ERROR_BAD_PARAMETER, "Input '" + name +
			  "' must be null or a list of integers.");
    }

 end:  
  return;
}

// print the input to a string
// template<>
std::string DhDXInput< std::vector< int > >::print() {
  
  std::string s = "'" + name + "'=";
  if (null) s += "(null)";
  else s += "{" + DhPrintVector(value) + "}";
  return s;

}


//------------------------------------------------------------------
// Section of member functions for the 'string' type
//------------------------------------------------------------------

// constructor for the string type
template<>
DhDXInput< std::string >::DhDXInput(const char *_name,
				    int _index, Object *in) {

  name = _name;
  index = _index;

  null = (in[index] == NULL);

  if (!null)
    {
      char *p_char;
      
      if (DXExtractString(in[index], &p_char) == NULL)
	throw DhDXException(ERROR_BAD_PARAMETER, "Input '" + name +
			    "' must be null or a string.");

      value = p_char;
    }
}


// print the input to a string
// template<>
std::string DhDXInput< std::string >::print() {
  
  std::string s = "'" + name + "'=";
  
  if (null)
    s += "(null)";
  else
    s += value;
  
  return s;
}


template < class T >
T DhDXInput< T >::getValue() {
  return value;
}

template < class T >
int DhDXInput< T >::isNull() {
  return null;
}
*/

#endif
