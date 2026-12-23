#include "../IRiemannSolver.h"

#include "HLLRiemannSolver_axl.h"
#include "DustyGas/Entities/System.h"
#include "DustyGas/XPath.h"

#include "ArcGeoSim/Appli/AppService.h"

#include "ArcGeoSim/Physics/Law2/Contribution/VariableFolderAccessor.h"

#include "ArcGeoSim/Appli/AppService.h"
#include "ArcGeoSim/Mesh/Geometry/IGeometryMng.h"

#include <arcane/IMesh.h>
#include <arcane/ItemVector.h>
#include <arcane/utils/StringBuilder.h>





class HLLRiemannSolverService : public ArcaneHLLRiemannSolverObject{

public:
    HLLRiemannSolverService(const Arcane::ServiceBuildInfo& sbi):
        ArcaneHLLRiemannSolverObject(sbi),
        m_is_external_face(false),
        m_is_internal_face(false){}
    
    ~HLLRiemannSolverService(){}

    void compute_at_internal_face(DustyGas::System& system, Law::VariableCellFolder& domain, Real3& normal_vector, Face& _face_,  Real& Flux_rho, 
    Real& Flux_momX, Real& Flux_momY, Real& Flux_momZ, Real& Flux_etot);

    void compute_at_external_face(DustyGas::System& system, Law::VariableCellFolder& domain, Law::PartialVariableFaceFolder& face_folder, Real3& normal_vector, Face& _face_, Real& Flux_rho, 
    Real& Flux_momX, Real& Flux_momY, Real& Flux_momZ, Real& Flux_etot);


private:
Face m_Face;
Cell m_cell;
bool m_is_internal_face;
bool m_is_external_face;


private:
    void _davis_wave_speed_estimation(const Real vel_front, const Real vel_back, const Real cs_front, const Real cs_back, Real& S_front, Real& S_back);
    void _normal_velocity(Real& normal_vel, const Real vel_x, const Real vel_y, const Real vel_z, const Real3& nF);
    
    void _computeGasNormalFlux( Real &f_rho, Real &f_mom_x, Real &f_mom_y, Real &f_mom_z, Real &f_E,
    const Real rho, const Real mom_x, const Real mom_y, const Real mom_z,
    const Real E_tot, const Real press, const Real vel_normal,
    const Real3 &normal_vector);


};



void HLLRiemannSolverService::_davis_wave_speed_estimation(const Real vel_front, const Real vel_back, const Real cs_front, const Real cs_back, Real& S_front, Real& S_back){
   S_back  = math::min(vel_back - cs_back, vel_front - cs_front);
   S_front = math::max(vel_back + cs_back, vel_front + cs_front);
}


void HLLRiemannSolverService::_normal_velocity(Real& normal_vel, const Real vel_x, const Real vel_y, const Real vel_z, const Real3& nF){
    normal_vel =  (nF[0]*vel_x + nF[1]*vel_y + nF[2]*vel_z);
}

void HLLRiemannSolverService::_computeGasNormalFlux( Real &f_rho, Real &f_mom_x, Real &f_mom_y, Real &f_mom_z, Real &f_E,
    const Real rho, const Real mom_x, const Real mom_y, const Real mom_z,
    const Real E_tot, const Real press, const Real vel_normal,
    const Real3 &normal_vector){
        f_rho = rho * vel_normal;
        f_mom_x = mom_x * vel_normal + press * normal_vector[0];
        f_mom_y = mom_y * vel_normal + press * normal_vector[1];
        f_mom_z = mom_z * vel_normal + press * normal_vector[2];
        f_E = (E_tot + press) * vel_normal;
    }


void HLLRiemannSolverService::compute_at_internal_face(DustyGas::System& system,Law::VariableCellFolder& domain, Real3& normal_vector, Face& _face_, Real& Flux_rho, 
    Real& Flux_momX, Real& Flux_momY, Real& Flux_momZ, Real& Flux_etot){

    info() << "[Gas] HLL Riemann solver at internal faces." ;

    DustyGas::GasFlow gas = system.gasFlow();

    auto rho_gas = Law::values<DustyGas::Density>(domain, gas);

    auto mom_gas_x = Law::values<DustyGas::MomentumX>(domain, gas);
    auto mom_gas_y = Law::values<DustyGas::MomentumY>(domain, gas);
    auto mom_gas_z = Law::values<DustyGas::MomentumZ>(domain, gas);

    auto total_energy = Law::values<DustyGas::TotalEnergy>(domain, gas);

    auto vel_gas_x = Law::values<DustyGas::VelocityX>(domain, gas);
    auto vel_gas_y = Law::values<DustyGas::VelocityY>(domain, gas);
    auto vel_gas_z = Law::values<DustyGas::VelocityZ>(domain, gas);

    auto press_gas = Law::values<DustyGas::GasPressure>(domain, gas);
    auto cs_gas = Law::values<DustyGas::SoundSpeed>(domain, gas);

    const Cell& back_cell = _face_.backCell();
    const Cell& front_cell = _face_.frontCell();

    Real n_vel_back = 0.0, n_vel_front = 0.0, S_front = 0.0, S_back = 0.0;

    _normal_velocity(n_vel_back, vel_gas_x[back_cell], vel_gas_y[back_cell], vel_gas_z[back_cell], normal_vector);
    _normal_velocity(n_vel_front, vel_gas_x[front_cell], vel_gas_y[front_cell], vel_gas_z[front_cell], normal_vector);

    _davis_wave_speed_estimation(n_vel_front, n_vel_back, cs_gas[front_cell], cs_gas[back_cell], S_front, S_back);

    Real F_rho_back = 0.0, F_momX_back = 0.0, F_momY_back = 0.0, F_momZ_back = 0.0, F_etot_back = 0.0;  
    Real F_rho_front = 0.0, F_momX_front = 0.0, F_momY_front = 0.0, F_momZ_front = 0.0, F_etot_front = 0.0;

    _computeGasNormalFlux(F_rho_back, F_momX_back, F_momY_back, F_momZ_back, F_etot_back, rho_gas[back_cell], mom_gas_x[back_cell], mom_gas_y[back_cell], mom_gas_z[back_cell], total_energy[back_cell], press_gas[back_cell], n_vel_back, normal_vector);
    _computeGasNormalFlux(F_rho_front, F_momX_front, F_momY_front, F_momZ_front, F_etot_front, rho_gas[front_cell], mom_gas_x[front_cell], mom_gas_y[front_cell], mom_gas_z[front_cell], total_energy[front_cell], press_gas[front_cell], n_vel_front, normal_vector);


    if(S_back >= 0.0){
        Flux_rho = F_rho_back;
        Flux_momX = F_momX_back;
        Flux_momY = F_momY_back;
        Flux_momZ = F_momZ_back;
        Flux_etot  = F_etot_back;
    }
    else if(S_front <= 0.0){
        Flux_rho   = F_rho_front;
        Flux_momX = F_momX_front;
        Flux_momY = F_momY_front;
        Flux_momZ = F_momZ_front;
        Flux_etot  = F_etot_front;
    }
    else 
    {
        const auto den = 1.0 / (S_front - S_back);
        Flux_rho   = (F_rho_back * S_front - F_rho_front * S_back +
           S_back * S_front * (rho_gas[front_cell] - rho_gas[back_cell])) * den;
        
        Flux_momX =
          (F_momX_back * S_front - F_momX_front * S_back +
           S_back * S_front * (mom_gas_x[front_cell] - mom_gas_x[back_cell])) * den;

        Flux_momY =
          (F_momY_back * S_front - F_momY_front * S_back +
           S_back * S_front * (mom_gas_y[front_cell] - mom_gas_y[back_cell])) * den;

         Flux_momZ =
          (F_momZ_back * S_front - F_momZ_front * S_back +
           S_back * S_front * (mom_gas_z[front_cell] - mom_gas_z[back_cell])) * den;

        Flux_etot  = (F_etot_back * S_front - F_etot_front * S_back +
                   S_back * S_front *
                       (total_energy[front_cell] - total_energy[back_cell])) * den;
    }
}

void HLLRiemannSolverService::compute_at_external_face(DustyGas::System& system, Law::VariableCellFolder& domain, Law::PartialVariableFaceFolder& face_folder, Real3& normal_vector, Face& _face_,  Real& Flux_rho, 
    Real& Flux_momX, Real& Flux_momY, Real& Flux_momZ, Real& Flux_etot){

    info() << "[Gas] HLL Riemann solver at external faces." ;

    DustyGas::GasFlow gas = system.gasFlow();

    auto rho_gas = Law::values<DustyGas::Density>(domain, gas);
    auto mom_gas_x = Law::values<DustyGas::MomentumX>(domain, gas);
    auto mom_gas_y = Law::values<DustyGas::MomentumY>(domain, gas);
    auto mom_gas_z = Law::values<DustyGas::MomentumZ>(domain, gas);
    auto total_energy = Law::values<DustyGas::TotalEnergy>(domain, gas);
    auto vel_gas_x = Law::values<DustyGas::VelocityX>(domain, gas);
    auto vel_gas_y = Law::values<DustyGas::VelocityY>(domain, gas);
    auto vel_gas_z = Law::values<DustyGas::VelocityZ>(domain, gas);
    auto press_gas = Law::values<DustyGas::GasPressure>(domain, gas);
    auto cs_gas = Law::values<DustyGas::SoundSpeed>(domain, gas);

    //
    auto rho_gas_face = Law::values<DustyGas::Density>(face_folder, gas);
    auto mom_gas_x_face = Law::values<DustyGas::MomentumX>(face_folder, gas);
    auto mom_gas_y_face = Law::values<DustyGas::MomentumY>(face_folder, gas);
    auto mom_gas_z_face = Law::values<DustyGas::MomentumZ>(face_folder, gas);
    auto total_energy_face = Law::values<DustyGas::TotalEnergy>(face_folder, gas);
    auto vel_gas_x_face = Law::values<DustyGas::VelocityX>(face_folder, gas);
    auto vel_gas_y_face = Law::values<DustyGas::VelocityY>(face_folder, gas);
    auto vel_gas_z_face = Law::values<DustyGas::VelocityZ>(face_folder, gas);
    auto press_gas_face = Law::values<DustyGas::GasPressure>(face_folder, gas);
    auto cs_gas_face = Law::values<DustyGas::SoundSpeed>(face_folder, gas);

    const Cell &back_cell = _face_.boundaryCell();

    Real n_vel_back = 0.0, n_vel_front = 0.0, S_front = 0.0, S_back = 0.0;

    _normal_velocity(n_vel_back, vel_gas_x[back_cell], vel_gas_y[back_cell], vel_gas_z[back_cell], normal_vector);
    _normal_velocity(n_vel_front, vel_gas_x_face[_face_], vel_gas_y_face[_face_], vel_gas_z_face[_face_], normal_vector);
    
    _davis_wave_speed_estimation(n_vel_front, n_vel_back, cs_gas_face[_face_], cs_gas[back_cell], S_front, S_back);

    Real F_rho_back = 0.0, F_momX_back = 0.0, F_momY_back = 0.0, F_momZ_back = 0.0, F_etot_back = 0.0;  
    Real F_rho_front = 0.0, F_momX_front = 0.0, F_momY_front = 0.0, F_momZ_front = 0.0, F_etot_front = 0.0;

    _computeGasNormalFlux(F_rho_back, F_momX_back, F_momY_back, F_momZ_back, F_etot_back, rho_gas[back_cell], mom_gas_x[back_cell], mom_gas_y[back_cell], mom_gas_z[back_cell], total_energy[back_cell], press_gas[back_cell], n_vel_back, normal_vector);
    _computeGasNormalFlux(F_rho_front, F_momX_front, F_momY_front, F_momZ_front, F_etot_front, rho_gas_face[_face_], mom_gas_x_face[_face_], mom_gas_y_face[_face_], mom_gas_z_face[_face_], total_energy_face[_face_], press_gas_face[_face_], n_vel_front, normal_vector);

    if(S_back >= 0.0){
        Flux_rho  = F_rho_back;
        Flux_momX = F_momX_back;
        Flux_momY = F_momY_back;
        Flux_momZ = F_momZ_back;
        Flux_etot = F_etot_back;
    }
    else if (S_front <= 0.0)
    {
        Flux_rho  = F_rho_front;
        Flux_momX = F_momX_front;
        Flux_momY = F_momY_front;
        Flux_momZ = F_momZ_front;
        Flux_etot = F_etot_front;
    }
    else {
        const auto den = 1.0 / (S_front - S_back);
        Flux_rho =
            (F_rho_back * S_front - F_rho_front * S_back +
            S_back * S_front * (rho_gas_face[_face_] - rho_gas[back_cell])) * den;
        Flux_momX =
            (F_momX_back * S_front - F_momX_front * S_back +
            S_back * S_front * (mom_gas_x_face[_face_] - mom_gas_x[back_cell])) * den;
        Flux_momY =
            (F_momY_back * S_front - F_momY_front * S_back +
            S_back * S_front * (mom_gas_y_face[_face_] - mom_gas_y[back_cell])) * den;
        Flux_momZ =
            (F_momZ_back * S_front - F_momZ_front * S_back +
            S_back * S_front * (mom_gas_z_face[_face_] - mom_gas_z[back_cell])) * den;
        Flux_etot = (F_etot_back * S_front - F_etot_front * S_back +
                    S_back * S_front *
                        (total_energy_face[_face_] - total_energy[back_cell])) * den;
    }
}


using namespace Arcane;
ARCANE_REGISTER_SERVICE_HLLRIEMANNSOLVER(HLLRiemannSolver, HLLRiemannSolverService);