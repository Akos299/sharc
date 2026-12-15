#ifndef DUSTYGAS_INITIALCONDITION_H
#define DUSTYGAS_INITIALCONDITION_H

#include "DustyGas/Entities/System.h"

#include "ArcGeoSim/Physics/Law2/Contribution/VariableFolderAccessor.h"

class IInitialConditionDustyGas{
public:
    virtual ~IInitialConditionDustyGas(){}

public:
    virtual void init(DustyGas::System& system, Law::VariableCellFolder& domain)= 0;
    virtual void revaluate(DustyGas::System& system, Law::VariableCellFolder& domain)= 0;
};

#endif // DUSTYGAS_INITIALCONDITION_H