//-----------------------------------------------------------------------------
//
// File: DhDXExeption.cpp
//
// Purpose: Implementation of exeption objects that can be generated
//          while dealing with OpenDX.
//
// Version: $Id: DhDXException.cpp,v 1.1 2003/10/06 23:06:44 ijs Exp $
//
// dxhdf5 Project, University of Colorado
//
//-----------------------------------------------------------------------------

#include "DhDXException.h"

DhDXException::DhDXException(ErrorCode _errorCode,
			     const std::string &_errorMessage)
{
  errorMessage = _errorMessage;
  errorCode = _errorCode;
}

ErrorCode DhDXException::getErrorCode()
{
  return errorCode;
}

std::string DhDXException::getErrorMessage()
{
  return errorMessage;
}
 


