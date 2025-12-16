#ifndef INIDAQ_H_INCLUDED
#define INIDAQ_H_INCLUDED

#include "cbw.h"

#define MAXNUMDAQS 50

int inidaq(int *NumDAQS, DaqDeviceDescriptor* listaDAQS);

#endif // INIDAQ_H_INCLUDED
