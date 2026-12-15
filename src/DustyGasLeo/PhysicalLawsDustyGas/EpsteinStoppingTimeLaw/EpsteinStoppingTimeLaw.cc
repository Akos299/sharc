#include "EpsteinStoppingTimeLaw.h"
#include <cmath>

void EpsteinStoppingTimeLaw::eval(const Real Cs, const Real Rhog, Real &Ts, Real& dTs_dCs, Real& dTs_dRhog) const{
    
    Real fct = std::sqrt((m_pi * m_gamma) / 8.0)*m_grainR0 * m_inD0;
    Real den = Rhog * Cs;
    if (den < 0.0)
        throw Arcane::FatalErrorException("Fraction Denominator closed to 0");

    Ts = fct * 1.0/ den; 
    
    dTs_dCs = -fct * -1.0/(Cs*Cs*Rhog);
    dTs_dRhog = -fct * -1.0/(Cs*Rhog*Rhog);
}



void EpsteinStoppingTimeLaw::setParameters(const Real grainR0, const Real inD0, const Real gamma, const Real _pi){
    m_grainR0 = grainR0;
    m_inD0 = inD0;
    m_gamma = gamma;
    m_pi = _pi;
}


void EpsteinStoppingTimeLaw::initParameters(){

    const Real grainR0 = 0.0;
    const Real inD0  = 0.0;
    const Real gamma = 0.0;
    const Real _pi = 0.0;  

    setParameters(grainR0, inD0, gamma,_pi);

}