#ifndef ARPO_LAB_CONSTRUCTORS_H
#define ARPO_LAB_CONSTRUCTORS_H

#include "EcoObject.h"

int16_t lab_allocate(IEcoUnknown* system, IEcoUnknown* outer, EcoObject** result);
int16_t lab_initialize(EcoObject* object);

#endif
