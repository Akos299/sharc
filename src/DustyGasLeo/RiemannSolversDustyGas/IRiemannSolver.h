#ifndef DUSTYGAS_RIEMANNSOLVER_H
#define DUSTYGAS_RIEMANNSOLVER_H

#include "ArcGeoSim/Physics/Law2/Contribution/VariableFolderAccessor.h"

class IRiemannSolver{
public:
    ~IRiemannSolver(){}

public:
    virtual void  compute_at_internal_face(DustyGas::System& system,Law::VariableCellFolder& domain, Real3& normal_vector, Face& _face_, Real& Flux_rho, 
    Real& Flux_momX, Real& Flux_momY, Real& Flux_momZ, Real& Flux_etot);

    virtual void compute_at_external_face(DustyGas::System& system, Law::PartialVariableFaceFolder& domain, Real3& normal_vector, Face& _face_, Real& Flux_rho, 
    Real& Flux_momX, Real& Flux_momY, Real& Flux_momZ, Real& Flux_etot);

};

#endif // DUSTYGAS_RIEMANNSOLVER_H