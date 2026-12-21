//------------------------------------------------------------------
//
// File: ImportHDF5Field.cpp
//
// Purpose: the entry point for OpenDX that registers both modules
//
// Version: $Id: dxhdf5.cpp,v 1.3 2003/10/06 03:58:14 ijs Exp $
//
// dxhdf5 project, University of Colorado
//
//------------------------------------------------------------------

void r_ImportHDF5Field();
void r_ImportHDF5Species();

extern "C" void DXEntry()
{
  r_ImportHDF5Field();
  r_ImportHDF5Species();
}
