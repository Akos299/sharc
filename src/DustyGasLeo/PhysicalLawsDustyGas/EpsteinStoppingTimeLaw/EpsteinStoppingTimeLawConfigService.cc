
#include "../ILawConfiguratorDustyGas.h"

#include "EpsteinStoppingTimeLawConfig_axl.h"

#include "DustyGas/Entities/System.h"
#include "DustyGas/XPath.h"

#include "EpsteinStoppingTimeLaw.h"
#include "EpsteinStoppingTimeLawType_law.h"
#include <memory>

class EpsteinStoppingTimeLawConfigService
    : public ArcaneEpsteinStoppingTimeLawConfigObject {
public:
  EpsteinStoppingTimeLawConfigService(const Arcane::ServiceBuildInfo &sbi)
      : ArcaneEpsteinStoppingTimeLawConfigObject(sbi), m_pi(std::acos(-1.))  {}

  ~EpsteinStoppingTimeLawConfigService(){}

public:
    void configure(Law::FunctionManager& function_mng, DustyGas::System& system);

private:
    EpsteinStoppingTimeLaw m_law;
    Real m_pi;
};


void EpsteinStoppingTimeLawConfigService::configure(Law::FunctionManager&  function_mng, DustyGas::System& system){
    // Set Law parameters

    m_law.setParameters(options()->parameters().grainR0(),
                        options()->parameters().inD0(),
                        options()->parameters().gamma0(),
                        m_pi);

    // set Law arguments
    EpsteinStoppingTimeLawType::Signature signature;

    signature.gasSoundSpeed = DustyGas::XPath::property(system, options()->input().gasSoundSpeed());
    signature.gasDensity = DustyGas::XPath::property(system, options()->input().gasDensity());
    signature.stoppingTime = DustyGas::XPath::property(system, options()->output().stoppingTime());
    

    // registered the law
    function_mng << std::make_shared<EpsteinStoppingTimeLawType::Function>(signature, m_law, &EpsteinStoppingTimeLaw::eval);
}

using namespace Arcane;
ARCANE_REGISTER_SERVICE_EPSTEINSTOPPINGTIMELAWCONFIG(EpsteinStoppingTimeLawConfig, EpsteinStoppingTimeLawConfigService);