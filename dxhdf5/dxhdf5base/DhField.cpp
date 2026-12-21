//------------------------------------------------------------------
//
// File: DhField.cpp
//
// Purpose: Implementation of the DhField class
//
// Version: $Id: DhField.cpp,v 1.2 2003/10/08 04:49:46 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

#include "DhField.h"


DhField::DhField(DhDXDebug &_debugObj) :
  field(NULL), completed(false), debugObj(_debugObj) {

  create();
}


DhField::~DhField()
{
  if (!completed)
    {
      if (DXDelete((Object) field) == OK)
	debugObj.sendMessage("An uncompleted field deleted successfully.");
      else
	DhDXException(ERROR_INTERNAL,
		      "Problems with deleting an uncompleted field.");
    }
}


void DhField::create()
{
  assert(!field);

  debugObj.pushPrefix("DhField::create");

  // the function has not been called before
  field = DXNewField();
  
  if (field == NULL)
    throw DhDXException(ERROR_INTERNAL,
			"Unable to create an empty field.");
      
  debugObj.sendMessage("created an empty field");

  debugObj.popPrefix();
}


void DhField::complete() {  
  debugObj.pushPrefix("DhField::complete");
  if (DXEndField(field) == NULL)
    throw DhDXException(ERROR_INTERNAL,
			"Unable to complete the new OpenDX field.");
  completed = true;
  debugObj.sendMessage("OpenDX field is complete");
  debugObj.popPrefix();
}


Field DhField::getField() {
  return field;
}
