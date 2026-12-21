//-----------------------------------------------------------------------------
//
// File: DhBasicExeption.h
//
// Purpose: Header file of the class taking care of exceptions that
//          can be generated while doing some basic stuff (anything
//          that is not related to OpenDX or HDF5).
//
// Version: $Id: DhBasicException.h,v 1.1 2003/10/06 23:06:44 ijs Exp $
//
// dxhdf5 Project, University of Colorado
//
//-----------------------------------------------------------------------------

#ifndef _DHBASICEXCEPTION_H
#define _DHBASICEXCEPTION_H

#include <vector>
#include <string>

#define DH_STRING_EXCEPTION 500

class DhBasicException
{
 public:
  DhBasicException(int error);
  DhBasicException(const std::string &);
  DhBasicException(int error, int parameter);
  DhBasicException(int error, const std::vector< int > &parameters);
  int getErrorCode() const;
  int getParameter() const;
  std::vector < int > getParameters() const;
  
 private:
  int errorCode;
  int parameter;
  std::vector < int > parameters;
  std::string errorText;
};

#endif
