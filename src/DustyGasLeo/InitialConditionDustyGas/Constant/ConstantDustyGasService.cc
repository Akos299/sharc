#include "../IInitialConditionDustyGas.h"

#include "ConstantDustyGas_axl.h"
#include "DustyGas/Entities/System.h"
#include "DustyGas/XPath.h"

#include "ArcGeoSim/Numerics/Expressions/ExpressionBuilder/ExpressionBuilderR3vR1Core.h"
#include "ArcGeoSim/Numerics/Expressions/FunctionParser/FunctionParser.h"
#include "ArcGeoSim/Numerics/Expressions/IExpressionMng.h"

#include "ArcGeoSim/Appli/AppService.h"

#include "ArcGeoSim/Mesh/Geometry/IGeometryMng.h"

#include "ArcGeoSim/Utils/ItemTools.h"

#include <arcane/IMesh.h>

class ConstantDustyGasService : public ArcaneConstantDustyGasObject {

public:
  ConstantDustyGasService(const Arcane::ServiceBuildInfo &sbi)
      : ArcaneConstantDustyGasObject(sbi), m_initialized(false) {}

  ~ConstantDustyGasService() {}

public:
  void init(DustyGas::System &system, Law::VariableCellFolder &domain);
  void revaluate(DustyGas::System &system, Law::VariableCellFolder &domain);

private:
  void _fatalIfNotInitialized() const;
  void _evaluate(DustyGas::System &system, Law::VariableCellFolder &domain);

private:
  bool m_initialized;
  Gump::ScalarRealProperty m_property;
};

/**
 *
 */
void ConstantDustyGasService::_fatalIfNotInitialized() const {
  if (not m_initialized)
    fatal() << "Constant dusty-gas service is not initialized, call init "
               "method before";
}

/**
 *
 */
void ConstantDustyGasService::init(DustyGas::System &system,
                                   Law::VariableCellFolder &domain) {
  if (m_initialized)
    return;
  _evaluate(system, domain);

  m_initialized = true;
}

/**
 *
 */
void ConstantDustyGasService::revaluate(DustyGas::System &system,
                                        Law::VariableCellFolder &domain) {
  _evaluate(system, domain);
}

/**
 *
 */
void ConstantDustyGasService::_evaluate(DustyGas::System &system,
                                        Law::VariableCellFolder &domain) {
  ArcGeoSim::AppService<IExpressionMng> expression_mng;
  ArcGeoSim::AppService<IGeometryMng> geometry_mng;

  IGeometryMng::Real3Variable cell_centers =
      geometry_mng->getReal3VariableProperty(allCells(),
                                             IGeometryProperty::PCenter);

  info() << "*********************** CHECK PATH constant[Dusty-Gas] Law  "
            "***********************";
  info() << options()->property();
  info() << "*********************** CHECK PATH constant[Dusty-Gas] Law  "
            "***********************";

  m_property = DustyGas::XPath::scalarRealProperty(system, options()->property());

  // Variable container for the current property
  auto variable = Law::values(domain, m_property);

  for (Arcane::Integer i = 0; i < options()->conditionDustyGas.size(); i++) {
    Arcane::ItemGroup g = allCells();

    if (g.itemKind() != Arcane::IK_Cell)
      fatal() << "Need a Cell group";

    // Expression parsing.
    // TODO: review the expression parser details.
    FunctionParser parser;
    parser.init(expression_mng, NULL, traceMng());
    parser.parseString("(x,y,z)->" + options()->conditionDustyGas[i]->value());
    ExpressionBuilderR3vR1Core expression(&parser);

    ENUMERATE_CELL(icell, g) {
      Arcane::Real3 center = cell_centers[icell];
      variable[icell] = expression.eval(center[0], center[1], center[2]);
    }
  }
}

using namespace Arcane;
ARCANE_REGISTER_SERVICE_CONSTANTDUSTYGAS(ConstantDustyGas, ConstantDustyGasService);
