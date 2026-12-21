//-----------------------------------------------------------------------------
//
// File: DhGeneral.h
//
// Purpose: Contains macros, defines and global functions
//
// Version: $Id: DhGeneral.h,v 1.2 2003/10/09 01:02:37 ijs Exp $
//
// dxhdf5 Project, University of Colorado
//
//-----------------------------------------------------------------------------

#ifndef _DHGENERAL_H
#define _DHGENERAL_H

#include "DhBasicException.h"

#include <vector>
#include <string>
#include <sstream>

#define DH_DIR_SEPARATOR ':'

template < class T >
inline std::string DhPrintVector(const std::vector< T > &vec)
{
  std::ostringstream toPrint;     
  
  typename std::vector< T >::const_iterator i = vec.begin();
  
  if (vec.size())
    {
      toPrint << *i;
      
      while( (++i) != vec.end() )
	toPrint << ", " << *i;
    }

  return toPrint.str();
}

template < class T>
inline std::string DhToString(const T &value) {

  std::ostringstream toPrint;

  toPrint << value;

  return toPrint.str();
}

template < class T >
inline int DhFromString(const std::string &_ascii, 
			 T &value) {

  std::istringstream ascii(_ascii.c_str());

  ascii >> value;
  if (ascii.fail())
    return -1;

  // Here we check if there is something after the
  // number.  If there is, then it's wrong.
  char extra;
  ascii >> extra;
  if (!(ascii.fail()))
    return -1;

  return 0;
}

#endif
