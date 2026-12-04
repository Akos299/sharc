createLibrary(ShArc)

generateCMakeLists(ShArc)

generateGumpModel(TwoPhaseFlowSimulation/DataModel/ArcRes.gump)

# generated my data model
generateGumpModel(DustyGasLeo/DataModel/DustyGas.gump)

linkLibraries(ShArc arcres dustygas)

# pour windows
linkLibraries(ShArc
              ArcGeoSim::ArcGeoSim_mesh
              ArcGeoSim::ArcGeoSim_physics
              ArcGeoSim::ArcGeoSim_tests
             )

linkLibraries(ShArc CAWF)

commit(ShArc)
