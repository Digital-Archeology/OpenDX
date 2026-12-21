//------------------------------------------------------------------
//
// File: DhDXDebug.h
//
// Purpose: Header file of the class handling debugging information
//
// Version: $Id: DhDXDebug.h,v 1.3 2003/10/08 04:49:46 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#ifndef _DHDXDEBUG_H
#define _DHDXDEBUG_H

#include <assert.h>
#include "DhOpenDX.h"
#include <string>
#include <list>

/**
 * The class that handles debugging information of an OpenDX module.
 * Each debugging message should be sent by the sendMessage compound
 * function of this class.
 *
 * The messages will be displayed in the OpenDX "Message Window" as
 * 'debugName: message', if the debug flag of the object is set to a
 * nonzero value. The debug name is given when the debug object is
 * created.
 *  */

class DhDXDebug {
  
 public:
  
  /**
   *
   * Constructor
   * 
   * Creates a debug object.  The object prints the messages if the
   * debug flad "d" is set.  A user can set this flag with the Trace
   * module this way Trace("d", 1).
   */
  DhDXDebug();

  /**
   * Constuctor
   *
   * Creates a debug object.  The object is assigned the debug flag
   * explicitely.
   *
   * @param _debugFlag the value of the flag; nonzero for debugging
   */

  DhDXDebug(int _debugFlag);

  /**
   * Sends a message.
   * 
   * @param message the message to send
   * */
  void sendMessage(const char *message) const;

  /**
   * Sends a message.
   * 
   * @param message the message to send
   * */
  void sendMessage(const std::string &message) const;

  /**
   * Sends a warning message.
   * 
   * @param message the warning message to send
   * */
  void sendWarning(const char *message) const;

  /**
   * Sends a warning message.
   * 
   * @param message the warning message to send
   * */
  void sendWarning(const std::string &message) const;


  /**
   * Returns the value of the debug flag.
   *
   * @return the value of the debug flag
   */
  int getDebugFlag() const;

  /**
   * Sets the new value of the debug flag.
   *
   * @_debugFlag the new value of the debug flag
   *
   */
  void setDebugFlag(int _debugFlag);

  /**
   * This functions queries OpenDX to find out if messages should be
   * printed.
   */
  void guessDebugFlag();

  /**
   * Pushes a prefix on the prefix list.
   */
  void pushPrefix(const char *prefix);

  /**
   * Pushes a prefix on the prefix list.
   */
  void pushPrefix(const std::string &prefix);

  /**
   * Pops a prefix from the prefix list.
   */
  void popPrefix();
  
 private:
  /**
   * Makes the value for the fullPrefix based on the list of
   * prefixes.
   */
  void makeFullPrefix(); 

  /**
   * Stores the value of the debug flag.
   */
  int debugFlag;

  /**
   * Stores the full value of the prefix.
   */
  std::string fullPrefix;

  /**
   * Stores the list of prefixes.
   */
  std::list<std::string> prefixList;
};

#endif
