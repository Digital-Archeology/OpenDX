/***********************************************************************/
/* Open Visualization Data Explorer                                    */
/* (C) Copyright IBM Corp. 1989,1999                                   */
/* ALL RIGHTS RESERVED                                                 */
/* This code licensed under the                                        */
/*    "IBM PUBLIC LICENSE - Open Visualization Data Explorer"          */
/***********************************************************************/

#include <dxconfig.h>
#include "../base/defines.h"


#include "DXTensor.h"
#include "DXValue.h"
#include "DXStrings.h"
#include "lex.h"
#include <memory>

//
//  This does not need to be a member function.
//  It checks to see if the string in s represents a valid Tensor.
//  index is set to point to the character following the lexed tensor.
//
boolean
IsTensor(const char *s, int& index )
{
	DXTensor t;

	return (t.setValue(s,index));
}

//
//  This does not need to be a member function.
//  It checks to see if the string in s represents a valid vector.
//  index is set to point to the character following the lexed vector.
//
boolean
IsVector(const char *s, int& index, int& tuple)
{
        DXTensor t;
	int tindex = index;

        if (t.setValue(s, tindex) && (t.getDimensions() == 1)) {
		tuple = t.getDimensionSize(1);
		index = tindex;
                return TRUE;
	}

        return FALSE;
}



DXTensor::~DXTensor()
{
    for (size_t i = 0; i < tensors.size(); ++i)
        delete tensors[i];
}

DXTensor* DXTensor::dup()
{
    std::unique_ptr<DXTensor> t(new DXTensor);
    t->dimensions = dimensions;
    t->dim_sizes = dim_sizes;
    t->scalars = scalars;
    for (size_t i = 0; i < tensors.size(); ++i) {
        std::unique_ptr<DXTensor> child(tensors[i]->dup());
        t->tensors.push_back(child.get());
        child.release();
    }
    return t.release();
}

//
// Set the value of this according to the value parsed from s.
// Return TRUE on success, FALSE on failure.
// On successful return, index points to the character following the
// the last character in the successfully parsed value found in s.
// On failure, index is unchanged.
//
boolean
DXTensor::setValue(const char *s, int& index)
{
    DXTensor parsed;
    int next = index;
    if (!s || !parsed.parseValue(s, next))
        return FALSE;
    scalars.swap(parsed.scalars);
    tensors.swap(parsed.tensors);
    dim_sizes.swap(parsed.dim_sizes);
    dimensions = parsed.dimensions;
    strval.clear();
    index = next;
    return TRUE;
}

boolean
DXTensor::parseValue(const char *s, int& index)
{
	int j;
	int components = 0;
	int ndim = 1, loc_index = index;
	char c;
	boolean saw_value = FALSE, saw_right_bracket = FALSE;
	DXTensor *subv = NUL(DXTensor*); 

	SkipWhiteSpace(s,loc_index);

	if (s[loc_index] != '[')
		return FALSE;
	loc_index++;

	while (s[loc_index]) {
		SkipWhiteSpace(s,loc_index);
		c = s[loc_index];
		if (c == '[') {
			/* Vectors are not allowed if we already saw a scalar  */
			if (!scalars.empty())
				goto error;
            std::unique_ptr<DXTensor> child(new DXTensor);
            subv = child.get();
            if (!subv->setValue(s, loc_index))
                goto error;
            this->tensors.push_back(subv);
            child.release();
            ++components;
            if (ndim == 1) {
                ndim += subv->dimensions;
                dim_sizes.resize(ndim);
                for (j = 0; j < subv->dimensions; ++j)
                    dim_sizes[j+1] = subv->dim_sizes[j];
            } else {
                if (subv->dimensions != ndim-1)
                    goto error;
                for (j = 1; j < ndim; ++j)
                    if (dim_sizes[j] != subv->dim_sizes[j-1])
                        goto error;
            }
			saw_value = TRUE;
		} else if (c == ']') {
			if (saw_value == FALSE)
				goto error;
			saw_right_bracket = TRUE;
			loc_index++;
			break;
		} else if (c == ',') {
			if (!saw_value)	/* This checks for ',,' */
				goto error;
			saw_value = FALSE;
			loc_index++;
		} else {
			/* Scalars are not allowed if we already saw a sub-vector */
			double val;
			int matches, tmp = loc_index;
			if (ndim != 1) goto error;
			if (!IsScalar(s,tmp)) 
				goto error;

			matches = sscanf(&s[loc_index],"%lg", &val);
			if ((matches == 0) || (matches == EOF)) 
				goto error;
			loc_index = tmp;

            scalars.push_back(val);
            ++components;
			saw_value = TRUE;
		}
	}

	if ((components == 0) || !saw_right_bracket)
		goto error;

	/* Set the dimension at this level of brackets */
    dim_sizes.resize(ndim);
    dim_sizes[0] = components;
    dimensions = ndim;
    strval.clear();

	index = loc_index;
	return TRUE;

error:
	return FALSE;

}

void
DXTensor::printValue()
{
    int i;

    printf("Dimensions (%d) Dim Sizes (", this->dimensions);
    for (i=0 ; i<this->dimensions ; i++)
	printf("%d ",this->dim_sizes[i]);

    printf(")\n  Value : '%s'\n",this->getValueString());

}

//
// Parse a string that represents an (N x M x...)-dimensional Tensor and set 
// the value represented into this->scalars[].
// Return TRUE on success, FALSE otherwise.
//
//
boolean
DXTensor::setValue(const char *s)
{
    int i;

    i = 0;
    return this->setValue(s, i);
}

// Append a tensor using the established scalar and bracket formatting.
void DXTensor::formatTensor(std::string& s)
{
    s += "[ ";
    for (int i = 0; i < dim_sizes[0]; ++i) {
        if (i) s += ' ';
        if (dimensions > 1)
            tensors[i]->formatTensor(s);
        else {
            char buf[128];
            DXValue::FormatDouble(scalars[i], buf);
            s += buf;
        }
    }
    s += " ]";
}

//
// Return the a pointer to a string value of a Tensor.  
// If you intend to use the string after the Tensor is destroyed or its value
// has changed you should make a copy of the string passed back.
//
const char *
DXTensor::getValueString()
{
    if (strval.empty() && dimensions > 0)
        formatTensor(strval);
    return strval.c_str();
}

boolean DXTensor::setVectorComponentValue(int component, double val)
{
    if (dimensions != 1 || component <= 0 || component > dim_sizes[0])
        return FALSE;
    scalars[component-1] = val;
    strval.clear();
    return TRUE;
}

//
// Get the number of items in the given dimension.
// Dimensions are indexed from 1.
//
int DXTensor::getDimensionSize(int dim)
{
    ASSERT(dim > 0);
    ASSERT(this->getDimensions() >= dim);
    ASSERT(!this->dim_sizes.empty());
    
    return this->dim_sizes[dim-1];
}
