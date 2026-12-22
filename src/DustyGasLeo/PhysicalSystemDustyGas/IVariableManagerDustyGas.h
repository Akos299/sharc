#ifndef DATAMODEL_IVARIABLEMANAGER_DUSTYGAS_H
#define DATAMODEL_IVARIABLEMANAGER_DUSTYGAS_H

#include "ArcGeoSim/Physics/Law2/Contribution/VariableFolder.h"

class IVariableManagerDustyGas{
public:
    virtual ~IVariableManagerDustyGas(){}

public:
    virtual void init() = 0;
    // variable manager to register properties on a group of cells.
    // If the support was a group of nodes the varable manager type would be VariableNodeFolder
    virtual Law::VariableCellFolder& domain()=0;
    virtual Law::VariableCellFolder& domainT0()=0;
};

#endif /* DATAMODEL_IVARIABLEMANAGER_DUSTYGAS_H*/