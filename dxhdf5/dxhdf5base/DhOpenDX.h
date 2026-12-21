//-----------------------------------------------------------------------------
//
// File: DhOpenDX.h
//
// Purpose: Include OpenDX header file so that it can be use
//          without identifier clashes.
//
// Version: $Id: DhOpenDX.h,v 1.1 2003/10/06 23:06:44 ijs Exp $
//
// dxhdf5 Project, University of Colorado
//
//-----------------------------------------------------------------------------

// This file always should be included before anything else gets
// included, like the standard library.

// There are identifiers defined in the OpenDX header files
// that clash with some identifiers defined in standard
// libraries.

#ifndef _DHOPENDX_H
#define _DHOPENDX_H

#define string DXstring
#define Group DXGroup
#include <dx/dx.h>
#include <dx/modflags.h>
#undef string
#undef Group

#endif
