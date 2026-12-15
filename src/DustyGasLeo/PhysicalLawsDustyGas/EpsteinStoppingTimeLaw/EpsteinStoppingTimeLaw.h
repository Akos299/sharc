#ifndef EPSTEINSTOPPINGTIMELAW_H_
#define EPSTEINSTOPPINGTIMELAW_H_

#include "ArcGeoSim/Utils/Utils.h"

class EpsteinStoppingTimeLaw {
public:
  EpsteinStoppingTimeLaw() { initParameters(); };

  void eval( const Real Cs, const Real Rhog,
            Real &Ts, Real& dTs_dCs, Real& dTs_dRhog) const;

  void setParameters(const Real grainR0, const Real inD0, const Real gamma, const Real _pi);

private:
  void initParameters();

private:
  Real m_grainR0;
  Real m_inD0;
  Real m_gamma;
  Real m_pi;
};

#endif /*  EPSTEINSTOPPINGTIMELAW_H_ */