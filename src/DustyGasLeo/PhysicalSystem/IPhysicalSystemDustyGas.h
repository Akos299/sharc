#ifndef DATAMODEL_TOOLS_IPHYSICALSYSTEM_DUSTYGAS_H
#define DATAMODEL_TOOLS_IPHYSICALSYSTEM_DUSTYGAS_H

#include "DustyGas/Entities/System.h"

class IPhysicalSystemDustyGas
{
public:
  
  virtual ~IPhysicalSystemDustyGas() {}
  
public:

  virtual void init() = 0;
  
  virtual DustyGas::System system() const = 0;
};

#endif /*DATAMODEL_TOOLS_IPHYSICALSYSTEM_DUSTYGAS_H*/