<?xml version="1.0"?>
<case codename="ShArc" xml:lang="en" codeversion="1.0">
    <arcane>
        <title> Toy dataset to test the implementation of the new added test module</title>
        <timeloop>DustyGasTimeLoop</timeloop>
    </arcane>


    <mesh>
        <file internal-partition="true">mesh-32x32x32.vt2</file>
    </mesh>



    <sh-arc>
      <time-manager name="TimeLine">
      <init-time>0.</init-time>
      <end-time>86400e8</end-time>
      <init-time-step>86400e4</init-time-step>
      <min-time-step>86400e2</min-time-step>
      <max-time-step>86400e6</max-time-step>
    </time-manager>
    <time-step-policy name="TimeStepEvolutionPolicy">
      <type>Geometric</type>
      <increase-factor>1.5</increase-factor>
      <decrease-factor>0.5</decrease-factor>
    </time-step-policy>
        <max-iteration>5</max-iteration>
        <geometry name="Euclidian3Geometry"/>
        <expression-mng name="ExpressionMng"/>
    </sh-arc>
    
    <physical-model-dusty-gas>
        <system name="UserSystemDustyGas">
            <name>SystemDustyGas</name>
            <gas-flow>
                <name>gasFluid</name>
            </gas-flow>

            <dust-flow>
                <name>dustFluid</name>
                <dust-species>species0</dust-species>
                <!-- <dust-species>species1</dust-species>
                <dust-species>species2</dust-species> -->
            </dust-flow>

        </system>
    </physical-model-dusty-gas>

    <dusty-gas>
        <!-- <initial-condition>
            <gas-density>1.0</gas-density>
            <dust-density>
                <value>1.0</value>
            </dust-density>
            <dust-density>
                <value>2.0</value>
            </dust-density>
            <dust-density>
                <value>0.5</value>
            </dust-density>
           
        </initial-condition> -->

        <!-- Gas fluid initial condition -->
        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[GasFlow]gasFluid::Density</property>
            <condition-dusty-gas>
                <value> 1.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>


        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[GasFlow]gasFluid::MomentumX</property>
            <condition-dusty-gas>
                <value> 0.2</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[GasFlow]gasFluid::MomentumY</property>
            <condition-dusty-gas>
                <value> 0.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[GasFlow]gasFluid::MomentumZ</property>
            <condition-dusty-gas>
                <value> 0.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[GasFlow]gasFluid::TotalEnergy</property>
            <condition-dusty-gas>
                <value> 1.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <!-- Dust fluid initial condition -->
        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[DustFlow]dustFluid::DustRatio</property>
            <condition-dusty-gas>
                <value> 0.01</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[DustSpecies]species0::Density</property>
            <condition-dusty-gas>
                <value> 0.5</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[DustSpecies]species0::MomentumX</property>
            <condition-dusty-gas>
                <value> 0.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[DustSpecies]species0::MomentumY</property>
            <condition-dusty-gas>
                <value> 0.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

        <initial-condition-dusty-gas name="ConstantDustyGas">
            <property>[DustSpecies]species0::MomentumZ</property>
            <condition-dusty-gas>
                <value> 0.0</value>
            </condition-dusty-gas>
        </initial-condition-dusty-gas>

    <!-- Boundary conditions -->
        <boundary-condition-dusty-gas name="ReflectiveBCManager">
            <reflective-boundary>
                <face-group>XMIN</face-group>
                <limit-condition>
                    <property>[GasFlow]gasFluid::Density</property>
                    <property>[GasFlow]gasFluid::MomentumX</property>
                    <property>[GasFlow]gasFluid::MomentumY</property>
                    <property>[GasFlow]gasFluid::MomentumZ</property>
                    <property>[GasFlow]gasFluid::TotalEnergy</property>
                    <property>[GasFlow]gasFluid::VelocityX</property>
                    <property>[GasFlow]gasFluid::VelocityY</property>
                    <property>[GasFlow]gasFluid::VelocityZ</property>
                    <property>[GasFlow]gasFluid::GasPressure</property>
                </limit-condition>
            </reflective-boundary>

            <reflective-boundary>
                <face-group>XMAX</face-group>
                <limit-condition>
                    <property>[GasFlow]gasFluid::Density</property>
                    <property>[GasFlow]gasFluid::MomentumX</property>
                    <property>[GasFlow]gasFluid::MomentumY</property>
                    <property>[GasFlow]gasFluid::MomentumZ</property>
                    <property>[GasFlow]gasFluid::TotalEnergy</property>
                    <property>[GasFlow]gasFluid::VelocityX</property>
                    <property>[GasFlow]gasFluid::VelocityY</property>
                    <property>[GasFlow]gasFluid::VelocityZ</property>
                    <property>[GasFlow]gasFluid::GasPressure</property>
                </limit-condition>
            </reflective-boundary>

            <reflective-boundary>
                <face-group>YMIN</face-group>
                <limit-condition>
                    <property>[GasFlow]gasFluid::Density</property>
                    <property>[GasFlow]gasFluid::MomentumX</property>
                    <property>[GasFlow]gasFluid::MomentumY</property>
                    <property>[GasFlow]gasFluid::MomentumZ</property>
                    <property>[GasFlow]gasFluid::TotalEnergy</property>
                    <property>[GasFlow]gasFluid::VelocityX</property>
                    <property>[GasFlow]gasFluid::VelocityY</property>
                    <property>[GasFlow]gasFluid::VelocityZ</property>
                    <property>[GasFlow]gasFluid::GasPressure</property>
                </limit-condition>
            </reflective-boundary>

            <reflective-boundary>
                <face-group>YMAX</face-group>
                <limit-condition>
                    <property>[GasFlow]gasFluid::Density</property>
                    <property>[GasFlow]gasFluid::MomentumX</property>
                    <property>[GasFlow]gasFluid::MomentumY</property>
                    <property>[GasFlow]gasFluid::MomentumZ</property>
                    <property>[GasFlow]gasFluid::TotalEnergy</property>
                    <property>[GasFlow]gasFluid::VelocityX</property>
                    <property>[GasFlow]gasFluid::VelocityY</property>
                    <property>[GasFlow]gasFluid::VelocityZ</property>
                    <property>[GasFlow]gasFluid::GasPressure</property>
                </limit-condition>
            </reflective-boundary>

            <reflective-boundary>
                <face-group>ZMIN</face-group>
                <limit-condition>
                    <property>[GasFlow]gasFluid::Density</property>
                    <property>[GasFlow]gasFluid::MomentumX</property>
                    <property>[GasFlow]gasFluid::MomentumY</property>
                    <property>[GasFlow]gasFluid::MomentumZ</property>
                    <property>[GasFlow]gasFluid::TotalEnergy</property>
                    <property>[GasFlow]gasFluid::VelocityX</property>
                    <property>[GasFlow]gasFluid::VelocityY</property>
                    <property>[GasFlow]gasFluid::VelocityZ</property>
                    <property>[GasFlow]gasFluid::GasPressure</property>
                </limit-condition>
            </reflective-boundary>

            <reflective-boundary>
                <face-group>ZMAX</face-group>
                <limit-condition>
                    <property>[GasFlow]gasFluid::Density</property>
                    <property>[GasFlow]gasFluid::MomentumX</property>
                    <property>[GasFlow]gasFluid::MomentumY</property>
                    <property>[GasFlow]gasFluid::MomentumZ</property>
                    <property>[GasFlow]gasFluid::TotalEnergy</property>
                    <property>[GasFlow]gasFluid::VelocityX</property>
                    <property>[GasFlow]gasFluid::VelocityY</property>
                    <property>[GasFlow]gasFluid::VelocityZ</property>
                    <property>[GasFlow]gasFluid::GasPressure</property>
                </limit-condition>
            </reflective-boundary>
        </boundary-condition-dusty-gas>

        <gas-riemann-solver name="HLLRiemannSolver">
            <hll-riemann-solver>
                <wave-estimation-type>Davis</wave-estimation-type>
            </hll-riemann-solver>
        </gas-riemann-solver>
    </dusty-gas>

    <law name="EpsteinStoppingTimeLawConfig">
        <output>
            <stoppingTime>[DustSpecies]species0::StoppingTime</stoppingTime>
        </output>

        <input>
            <gas-sound-speed>[GasFlow]gasFluid::Density</gas-sound-speed>
            <gas-density>[GasFlow]gasFluid::SoundSpeed</gas-density>
        </input>

        <parameters>
            <grainR0>1.e-6</grainR0>
            <inD0>3.</inD0>
        </parameters>
    </law>
<!-- 
    <law name="EpsteinStoppingTimeLawConfig">
        <output>
            <stoppingTime>[DustSpecies]species1::StoppingTime</stoppingTime>
        </output>

        <input>
            <gas-sound-speed>[GasFlow]gasFluid::Density</gas-sound-speed>
            <gas-density>[GasFlow]gasFluid::SoundSpeed</gas-density>
        </input>

        <parameters>
            <grainR0>1.e-3</grainR0>
            <inD0>3.</inD0>
        </parameters>
    </law>

    <law name="EpsteinStoppingTimeLawConfig">
        <output>
            <stoppingTime>[DustSpecies]species2::StoppingTime</stoppingTime>
        </output>

        <input>
            <gas-sound-speed>[GasFlow]gasFluid::Density</gas-sound-speed>
            <gas-density>[GasFlow]gasFluid::SoundSpeed</gas-density>
        </input>

        <parameters>
            <grainR0>1.e-9</grainR0>
            <inD0>3.</inD0>
        </parameters>
    </law> -->
</case>