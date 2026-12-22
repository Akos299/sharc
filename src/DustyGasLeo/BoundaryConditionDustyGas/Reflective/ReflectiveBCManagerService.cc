

#include "../BCTypes.h"
#include "../IBoundaryManagerDustyGas.h"

#include "DustyGas/XPath.h"

#include "ArcGeoSim/Appli/AppService.h"

#include "ArcGeoSim/Physics/Law2/Contribution/VariableFolderAccessor.h"

#include "ArcGeoSim/Numerics/Expressions/ExpressionBuilder/ExpressionBuilderR3vR1Core.h"
#include "ArcGeoSim/Numerics/Expressions/ExpressionBuilder/ExpressionBuilderR4vR1Core.h"
#include "ArcGeoSim/Numerics/Expressions/FunctionParser/FunctionParser.h"
#include "ArcGeoSim/Numerics/Expressions/IExpressionMng.h"

#include "ArcGeoSim/Mesh/Geometry/IGeometryMng.h"

#include <arcane/IMesh.h>
#include <arcane/ItemVector.h>
#include <arcane/utils/StringBuilder.h>

#include "ReflectiveBCManager_axl.h"



class ReflectiveBCManagerService : public ArcaneReflectiveBCManagerObject {
public:
  ReflectiveBCManagerService(const Arcane::ServiceBuildInfo &sbi)
      : ArcaneReflectiveBCManagerObject(sbi), m_initialized(false) {}

  ~ReflectiveBCManagerService() {
    for (Arcane::Integer i = 0; i < m_boundaries.size(); i++) {
      delete m_boundaries[i];
    }
  }

public:
  void init(DustyGas::System &system);
  void update(DustyGas::System &system, Law::VariableCellFolder &domain);
  bool exists() const { return options()->reflectiveBoundary.size() > 0; }

  IBoundaryManagerDustyGas::BoundaryEnumerator boundaryEnumerator() const {
    return IBoundaryManagerDustyGas::BoundaryEnumerator(m_boundaries,
                                                        m_boundary_names);
  }

private:
  void _checkSize();
  void _fatalIfNotInitialized() const;
  void _compute(DustyGas::System &system, Law::VariableCellFolder &domain);
  void _initAllPropertyToZero(DustyGas::System& system);

private:
  bool m_initialized;
  Arcane::UniqueArray<Law::PartialVariableFaceFolder *> m_boundaries;
  Arcane::UniqueArray<Arcane::String> m_boundary_names;
};



// void ReflectiveBCManagerService::_checkSize(){
//     for(Arcane::Integer i = 0; i < options()->reflectiveBoundary.size(); i++){
//         for(Arcane::Integer j = 0; i < options()->reflectiveBoundary[i]->limitCondition.size(); j++){
//             Arcane::Integer num_prop  = options()->reflectiveBoundary[i]->limitCondition[j].property.size();
//             Arcane::Integer num_value = options()->reflectiveBoundary[i]->limitCondition[j].value.size();

//             if(num_value != num_prop){
//                 fatal() << "Error ReflectiveBCManager" << " Boundary = " << i 
//                     << " LimitCondition = " << j << " zone = " << options()->reflectiveBoundary[i]->faceGroup()
//                     << " Number of values = " << num_value 
//                     << " Number of properties = " << num_prop;
//             }
//         }
//     }
// }


/**
* @brief
*/
void ReflectiveBCManagerService::_fatalIfNotInitialized() const{
    if( not m_initialized){
        fatal() << "ReflectiveBCManager service is not initialized, call beginInit and endInit method before";
    }
}


/**
* @brief
*/
void ReflectiveBCManagerService::init(DustyGas::System& system){
    if(m_initialized) return;

    info() << "In the reflective initialization ()";
    for(Arcane::Integer i = 0; i < options()->reflectiveBoundary.size();i++){
        auto model_name = Arcane::String::format("Reflective_{0}", i);

        const Arcane::String face_group_name = options()->reflectiveBoundary[i].faceGroup();
        ItemGroup group = mesh()->faceFamily()->findGroup(face_group_name);
        if(group.null()){
            fatal() << "Required reflective cells zone " << face_group_name << " not exists";
        }
        auto name = Arcane::String::format("{0}_{1}", model_name, group.name());
        auto* folder = new Law::PartialVariableFaceFolder(name, mesh());
        m_boundaries.add(folder);
        folder->setSupport(group);
        // name tag value is optional so if set use it else use modl name
        if(options()->reflectiveBoundary[i]->name.isPresent()){
            m_boundary_names.add(options()->reflectiveBoundary[i]->name());
        } else {
            m_boundary_names.add(model_name);
        }

        for(Arcane::Integer j = 0; j < options()->reflectiveBoundary[i]->limitCondition.size(); j++){
            Arcane::Integer num_prop = options()->reflectiveBoundary[i]->limitCondition[j]->property.size();
        
            for(Arcane::Integer iprop = 0; iprop < num_prop; iprop++){
                auto p = DustyGas::XPath::scalarRealProperty(system, options()->reflectiveBoundary[i]->limitCondition[j]->property[iprop]);
                folder->addVariable(p);
            }
        }
    }

    // set all property to zero
    _initAllPropertyToZero(system);

    m_initialized = true;
}


/**
*@brief
*/
void ReflectiveBCManagerService::update(DustyGas::System &system, Law::VariableCellFolder &domain){
    _fatalIfNotInitialized();
    _compute(system, domain);
}


/**
* @brief
*/
void ReflectiveBCManagerService::_initAllPropertyToZero(DustyGas::System &system){

    for(Arcane::Integer i = 0; i < options()->reflectiveBoundary.size(); ++i) {

        auto& boundary = *(m_boundaries[i]);

        auto group = boundary.support();

        for(Arcane::Integer j = 0; j < options()->reflectiveBoundary[i]->limitCondition.size(); ++j) {

            Arcane::Integer num_prop  = options()->reflectiveBoundary[i]->limitCondition[j]->property.size();

            for ( Arcane::Integer iprop = 0 ; iprop < num_prop; iprop++ )
            {
                    auto bp = DustyGas::XPath::scalarRealProperty(system, options()->reflectiveBoundary[i]->limitCondition[j]->property[iprop]);
                    auto variable = Law::values(boundary,bp);
                    ENUMERATE_FACE(iface, group) {
                    variable[iface] = 0.0;
                }
            }
        }

    }
}



/**
*@brief
*/
void ReflectiveBCManagerService::_compute(DustyGas::System& system, Law::VariableCellFolder &domain){

    ArcGeoSim::AppService<IGeometryMng> geometry_mng;

    const IGeometryMng::Real3Variable& f_normals = geometry_mng->getReal3VariableProperty(allFaces(), IGeometryProperty::PNormal);

    
        for(Arcane::Integer i = 0; i < options()->reflectiveBoundary.size(); ++i) {

        auto& boundary = *(m_boundaries[i]);

        auto group = boundary.support();

        DustyGas::GasFlow gas = system.gasFlow();
        auto rho_faces_gas = Law::values<DustyGas::Density>(boundary, gas);
        auto vel_faces_gas_x = Law::values<DustyGas::VelocityX>(boundary, gas);
        auto vel_faces_gas_y = Law::values<DustyGas::VelocityY>(boundary, gas);
        auto vel_faces_gas_z = Law::values<DustyGas::VelocityZ>(boundary, gas);
        auto press_faces_gas = Law::values<DustyGas::GasPressure>(boundary, gas); 

        auto cs_faces_gas = Law::values<DustyGas::SoundSpeed>(boundary, gas);

        auto mom_faces_gas_x = Law::values<DustyGas::MomentumX>(boundary, gas);
        auto mom_faces_gas_y = Law::values<DustyGas::MomentumY>(boundary, gas);
        auto mom_faces_gas_z = Law::values<DustyGas::MomentumZ>(boundary, gas);
        auto etot_faces_gas = Law::values<DustyGas::TotalEnergy>(boundary, gas);

        /** This suppose IvariableManagerDustyGas::init() method is called before */
      
        // auto* cells_folder = new Law::VariableCellFolder("Domain_dusty_gas", mesh());
        // cells_folder->setSupport(allCells());

        auto rho_gas = Law::values<DustyGas::Density>(domain, gas);
        auto vel_gas_x = Law::values<DustyGas::VelocityX>(domain, gas);
        auto vel_gas_y = Law::values<DustyGas::VelocityY>(domain, gas);
        auto vel_gas_z = Law::values<DustyGas::VelocityZ>(domain, gas);
        auto press_gas = Law::values<DustyGas::GasPressure>(domain, gas); 

        auto cs_gas = Law::values<DustyGas::SoundSpeed>(domain, gas);

        auto mom_gas_x = Law::values<DustyGas::MomentumX>(domain, gas);
        auto mom_gas_y = Law::values<DustyGas::MomentumY>(domain, gas);
        auto mom_gas_z = Law::values<DustyGas::MomentumZ>(domain, gas);
        auto etot_gas  = Law::values<DustyGas::TotalEnergy>(domain, gas);

        /** TODO: Take into account dust properties later */

        for(Arcane::Integer j = 0; j < options()->reflectiveBoundary[i]->limitCondition.size(); ++j) {

            ENUMERATE_FACE(iF, group){
                const Face& F = *iF;
                Real3 nF = f_normals[F];

                // normalized nF
                Real nFnF =  math::scaMul(nF, nF);
                nF /= nFnF;

                // see arcane/core/Item.h
                const Cell& cell_ = F.boundaryCell();
                rho_faces_gas[iF] = rho_gas[cell_];
                press_faces_gas[iF] = press_gas[cell_];
    

                // compute the normal velocity module
                Real mod_vel_normal = (vel_gas_x[cell_]*nF[0] + vel_gas_y[cell_]*nF[1] + vel_gas_z[cell_]*nF[2]);
                
                // U_ext = U_{tangential} - U_{normal} = U - 2 * U_{normal}
                vel_faces_gas_x[iF] = vel_gas_x[cell_] - 2.0* mod_vel_normal * nF[0];
                vel_faces_gas_y[iF] = vel_gas_y[cell_] - 2.0* mod_vel_normal * nF[1];
                vel_faces_gas_z[iF] = vel_gas_z[cell_] - 2.0* mod_vel_normal * nF[2];

                // 
                mom_faces_gas_x[iF] = mom_gas_x[cell_];
                mom_faces_gas_y[iF] = mom_gas_y[cell_];
                mom_faces_gas_z[iF] = mom_gas_z[cell_];
                etot_faces_gas[iF]  = etot_gas[cell_];
                cs_faces_gas[iF]    = cs_gas[cell_];

            }
        }

    }
    
}


using namespace Arcane;
ARCANE_REGISTER_SERVICE_REFLECTIVEBCMANAGER(ReflectiveBCManager,ReflectiveBCManagerService);