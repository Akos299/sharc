
#include "../IInitialConditionDustyGas.h"

#include "ArcGeoSim/Numerics/Expressions/ExpressionBuilder/ExpressionBuilderR3vR1Core.h"

#include "ExpressionDustyGas_axl.h"

#include "DustyGas/Entities/System.h"
#include "DustyGas/XPath.h"
#include "ArcGeoSim/Appli/AppService.h"
#include "ArcGeoSim/Mesh/Geometry/IGeometryMng.h"

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

class ExpressionDustyGasService
  : public ArcaneExpressionDustyGasObject
{
public:
  
  ExpressionDustyGasService(const Arcane::ServiceBuildInfo & sbi)
    : ArcaneExpressionDustyGasObject(sbi) {}
  
  ~ExpressionDustyGasService() {}
  
public:

  void init(DustyGas::System& system, Law::VariableCellFolder& domain);

  void revaluate(DustyGas::System& system, Law::VariableCellFolder& domain);

private:

  void _evaluate(DustyGas::System& system, Law::VariableCellFolder& domain) ;

private:

  Gump::ScalarRealProperty m_property;
};

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

void
ExpressionDustyGasService::
init(DustyGas::System& system, Law::VariableCellFolder& domain)
{
  _evaluate(system, domain);
}

/*---------------------------------------------------------------------------*/

void 
ExpressionDustyGasService::
revaluate(DustyGas::System& system, Law::VariableCellFolder& domain)
{
  _evaluate(system, domain) ;
}

/*---------------------------------------------------------------------------*/

void 
ExpressionDustyGasService::
_evaluate(DustyGas::System& system, Law::VariableCellFolder& domain){
  ArcGeoSim::AppService<IGeometryMng> geometryMng ;

  IGeometryMng::Real3Variable cellCenters =
      geometryMng -> getReal3VariableProperty(allCells(), IGeometryProperty::PCenter) ;

  m_property = DustyGas::XPath::scalarRealProperty(system, options()->property()) ;

  auto variable = Law::values(domain,m_property) ;

  const Arcane::ItemGroup& g(variable.itemGroup()) ;

  if(g.itemKind() != Arcane::IK_Cell)
    fatal() << "Needs a cell group" ;

  const auto& condition(options()->conditionDustyGas()) ;
  condition->init() ;

  ENUMERATE_CELL(icell, g) {
    Arcane::Real3& center(cellCenters[icell]) ;
    variable[icell] = condition->eval(center[0], center[1], center[2]) ;
  }
}

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

using namespace Arcane;
ARCANE_REGISTER_SERVICE_EXPRESSIONDUSTYGAS(ExpressionDustyGas,ExpressionDustyGasService);
