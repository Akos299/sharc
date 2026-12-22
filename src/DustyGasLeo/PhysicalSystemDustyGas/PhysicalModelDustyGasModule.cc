#include "ISystemBuilderDustyGas.h"

#include "PhysicalModelDustyGas_axl.h"

#include "IPhysicalSystemDustyGas.h"

#include "IVariableManagerDustyGas.h"

#include "ArcGeoSim/Appli/AppService.h"

class PhysicalModelDustyGasModule
    : public ArcanePhysicalModelDustyGasObject
    , private IPhysicalSystemDustyGas
    , private IVariableManagerDustyGas
{

public:
  PhysicalModelDustyGasModule(const Arcane::ModuleBuildInfo &mbi)
      : ArcanePhysicalModelDustyGasObject(mbi)
      , m_initialized(false)
      ,m_domain_("Domain_dusty_gas", mesh())
      ,m_domainT0_("Domain_dusty_gasT0", mesh())
      {}

  ~PhysicalModelDustyGasModule() {}

public:
  void build();
  void init();

  // Destruction of the gump model
  void exit();

  Arcane::VersionInfo versionInfo() const {
    return Arcane::VersionInfo(1, 0, 0);
  }

  // Get the physical system 
  DustyGas::System system() const;

  // Get Variable folder on the mesh
  Law::VariableCellFolder& domain(){return m_domain_;}
  Law::VariableCellFolder& domainT0(){return m_domainT0_;}


private:
  void _fatalIfNotInitialized() const;

private:
  bool m_initialized;

  DustyGas::System m_system;
  Law::VariableCellFolder m_domain_;
  Law::VariableCellFolder m_domainT0_;
};




/**
*
*/
void PhysicalModelDustyGasModule::_fatalIfNotInitialized() const {
  if (not m_initialized)
    fatal() << "DustyGas data model manager is not initialized, call init method before";
}


/**
*
*/
void PhysicalModelDustyGasModule::build() {
  ArcGeoSim::MutableAppService<IPhysicalSystemDustyGas>()  = this;
  ArcGeoSim::MutableAppService<IVariableManagerDustyGas>() = this;
}


/**
*
*/
void PhysicalModelDustyGasModule::init() {
  if (m_initialized)
    return;

  // Build the system if not yet build by using the UserSytemDustyGas defined.
  // 
  if (options()->system.size() == 1)
    m_system = options()->system[0]->buildSystem();

  // set variables support for variable manager. By using only interior cells of the current subdomain.
  auto active_cell_lids = mesh()->allActiveCells().view().localIds();
  Arcane::CellGroup domain_cells = mesh()->cellFamily()->createGroup("DomainCells", active_cell_lids);
  // without (setting the support for the folder) this, it will not be possible to register properties in the variable manager.
  m_domain_.setSupport(domain_cells);
  m_domainT0_.setSupport(domain_cells);


  // mark model as already initialized
  m_initialized = true;
}




/**
*
*/
DustyGas::System PhysicalModelDustyGasModule::system() const{
  _fatalIfNotInitialized();

  return  m_system;
}


/**
*
*/
void PhysicalModelDustyGasModule::exit() {
  _fatalIfNotInitialized();

  info() << "Destroy gump dusty gas model...";
  m_system.kill();
}

using namespace Arcane;
ARCANE_REGISTER_MODULE_PHYSICALMODELDUSTYGAS(PhysicalModelDustyGasModule);