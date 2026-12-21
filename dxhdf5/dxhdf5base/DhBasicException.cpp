//-----------------------------------------------------------------------------
//
// File: DhBasicExeption.cpp
//
// Purpose: Implementation of exeption objects that can be generated
//          while doing some basic stuff (anything that is not related
//          to OpenDX or HDF5).
//
// Version: $Id: DhBasicException.cpp,v 1.1 2003/10/06 23:06:44 ijs Exp $
//
// dxhdf5 Project, University of Colorado
//
//-----------------------------------------------------------------------------

#include "DhBasicException.h"

DhBasicException::DhBasicException(int _errorCode)
{
  errorCode = _errorCode;
  parameter = -1;
}

DhBasicException::DhBasicException(const std::string &_errorText)
{
  errorCode = DH_STRING_EXCEPTION;
  errorText = _errorText;
  parameter = -1;
}

DhBasicException::DhBasicException(int _errorCode, int _parameter)
{
  errorCode = _errorCode;
  parameter = _parameter;
}

DhBasicException::DhBasicException(int _errorCode,
				   const std::vector< int > &_parameters)
{
  errorCode = _errorCode;
  parameter = -1;
  parameters = _parameters;
}

int DhBasicException::getErrorCode() const
{
  return errorCode;
}

int DhBasicException::getParameter() const
{
  return parameter;
}

std::vector< int > DhBasicException::getParameters() const
{
  return parameters;
}


