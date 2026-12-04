#include "ISystemBuilderDustyGas.h"

#include "PhysicalModelDustyGas_axl.h"

#include "IPhysicalSystemDustyGas.h"


#include "ArcGeoSim/Appli/AppService.h"

class PhysicalModelDustyGasModule
    : public ArcanePhysicalModelDustyGasObject
    , private IPhysicalSystemDustyGas 
{

public:
  PhysicalModelDustyGasModule(const Arcane::ModuleBuildInfo &mbi)
      : ArcanePhysicalModelDustyGasObject(mbi), m_initialized(false) {}

  ~PhysicalModelDustyGasModule() {}

public:
  void build();
  void init();

  // Destruction of the gump model
  void exit();

  Arcane::VersionInfo versionInfo() const {
    return Arcane::VersionInfo(1, 0, 0);
  }

  DustyGas::System system() const;

private:
  void _fatalIfNotInitialized() const;

private:
  bool m_initialized;

  DustyGas::System m_system;
};





void PhysicalModelDustyGasModule::_fatalIfNotInitialized() const {
  if (not m_initialized)
    fatal() << "DustyGas data model manager is not initialized, call init method before";
}

void PhysicalModelDustyGasModule::build() {
  ArcGeoSim::MutableAppService<IPhysicalSystemDustyGas>() = this;
}

void PhysicalModelDustyGasModule::init() {
  if (m_initialized)
    return;

  // Build the system if not yet build by using the UsersytemDustyGas defined
  if (options()->system.size() == 1)
    m_system = options()->system[0]->buildSystem();

  /** Create mesh */

  m_initialized = true;
}

DustyGas::System PhysicalModelDustyGasModule::system() const{
  _fatalIfNotInitialized();

  return  m_system;
}

void PhysicalModelDustyGasModule::exit() {
  _fatalIfNotInitialized();

  info() << "Destroy gump dusty gas model...";
  m_system.kill();
}

using namespace Arcane;
ARCANE_REGISTER_MODULE_PHYSICALMODELDUSTYGAS(PhysicalModelDustyGasModule);