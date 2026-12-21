//------------------------------------------------------------------
//
// File: DhDXDebug.cpp
//
// Purpose: Implements the debug class for the dxhdf5 project.
//
// Version: $Id: DhDXDebug.cpp,v 1.3 2003/10/08 04:49:46 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#include "DhDXDebug.h"

DhDXDebug::DhDXDebug()
{
  guessDebugFlag();
}


DhDXDebug::DhDXDebug(int _debugFlag)
{
  debugFlag = _debugFlag;
}


int DhDXDebug::getDebugFlag() const
{
  return debugFlag;
}


void DhDXDebug::setDebugFlag(int _debugFlag)
{
  debugFlag = _debugFlag;
}


void DhDXDebug::sendMessage(const char *message) const
{
  if (debugFlag)
    DXMessage("%s%s", fullPrefix.c_str(), message);
}


void DhDXDebug::sendMessage(const std::string &message) const
{
  sendMessage(message.c_str());
}


void DhDXDebug::sendWarning(const char *message) const
{
  DXWarning("%s%s", fullPrefix.c_str(), message);
}


void DhDXDebug::sendWarning(const std::string &message) const
{
  sendWarning(message.c_str());
}


void DhDXDebug::guessDebugFlag()
{
  debugFlag = DXQueryDebug("d");
}


void DhDXDebug::makeFullPrefix()
{
  fullPrefix = "";

  for(std::list<std::string>::iterator i = prefixList.begin();
      i != prefixList.end(); i++)
    fullPrefix += *i + ": ";
}


void DhDXDebug::pushPrefix(const char *prefix)
{
  prefixList.push_back(prefix);
  makeFullPrefix();
  sendMessage("entering");
}


void DhDXDebug::pushPrefix(const std::string &prefix)
{
  pushPrefix(prefix.c_str());
}


void DhDXDebug::popPrefix()
{
  assert(!(prefixList.empty()));
  sendMessage("leaving");
  prefixList.pop_back();
  makeFullPrefix();
}




