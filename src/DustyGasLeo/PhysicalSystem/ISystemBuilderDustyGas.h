#ifndef DATAMODEL_ISYSTEMBUILDER_DUSTYGAS_H
#define DATAMODEL_ISYSTEMBUILDER_DUSTYGAS_H

#include "DustyGas/Entities/System.h"

class ISystemBuilderDustyGas
{
public:
  
  virtual ~ISystemBuilderDustyGas() {}
  
public:
  
  virtual DustyGas::System buildSystem() = 0;
};


#endif /* DATAMODEL_ISYSTEMBUILDER_DUSTYGAS_H*/