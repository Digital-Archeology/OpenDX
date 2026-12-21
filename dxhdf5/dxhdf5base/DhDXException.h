//-----------------------------------------------------------------------------
//
// File: DhDXExeption.h
//
// Purpose: Header file of exeptions that can be generated while 
//          dealing with OpenDX.
//
// Version: $Id: DhDXException.h,v 1.1 2003/10/06 23:06:44 ijs Exp $
//
// dxhdf5 Project, University of Colorado
//
//-----------------------------------------------------------------------------

#ifndef _DHDXEXCEPTION_H
#define _DHDXEXCEPTION_H

#include "DhOpenDX.h"
#include <string>

class DhDXException
{
 public:
  DhDXException(ErrorCode error, const std::string &_text);
  ErrorCode getErrorCode();
  std::string getErrorMessage();
  
 private:
  ErrorCode errorCode;
  std::string errorMessage;
};

#endif
