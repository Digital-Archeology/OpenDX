/***********************************************************************/
/* Open Visualization Data Explorer                                    */
/* (C) Copyright IBM Corp. 1989,1999                                   */
/* ALL RIGHTS RESERVED                                                 */
/* This code licensed under the                                        */
/*    "IBM PUBLIC LICENSE - Open Visualization Data Explorer"          */
/***********************************************************************/

#include <dxconfig.h>
#include "../base/defines.h"




#include <string.h> 
#include "FindStack.h"

//
// FindStackElement class definition
//
class FindStackElement
{
  friend class FindStack;

  private:

    std::string name;
    std::string label;
    int instance;

  public:
    FindStackElement(const char* name, int instance, const char* label)
        : name(name), label(label), instance(instance) {}
};




void FindStack::push(const char* name, int instance, const char* label)
{
    FindStackElement* element = new FindStackElement(name, instance, label);
    this->Stack::push((const void*)element);
}

boolean FindStack::pop(std::string& name, int* instance, std::string& label)
{
    FindStackElement* element;

    element = (FindStackElement*)this->Stack::pop();
    if (element) {
       name.swap(element->name);
       label.swap(element->label);
       *instance = element->instance;
       delete element;
       return (TRUE); 
    }  

    return (FALSE);
}
    
void FindStack::clear()
{
    FindStackElement *element;

    while ( (element = (FindStackElement *)this->Stack::pop()) )
       delete element;

    this->Stack::clear();
}

