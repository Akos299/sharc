<?xml version="1.0"?>
<case codename="ShArc" xml:lang="en" codeversion="1.0">
    <arcane>
        <title> Toy dataset to test the implementation of the new added test module</title>
        <timeloop>DustyGasTimeLoop</timeloop>
    </arcane>

    <meshes>
        <!-- create a 3D structured grid-->
        <mesh>
            <generator name="Cartesian3D">
                <!--A grid with 1 subdomain in the x direction-->
                <nb-part-x>1</nb-part-x>
                <nb-part-y>1</nb-part-y>
                <nb-part-z>1</nb-part-z>

                <!--Set the mesh origin to (0,0,0)-->
                <origin>0.0 0.0 0.0</origin>

                <generate-sod-groups>false</generate-sod-groups>

                <!--In the x direction I required 10 blocks of cells.
                    with each block of length 64.0 (code unit) and the lenght of a given cell inside a block being of 0.5.
                    Hence, in the x direction I have in all Nb_blocks * ceil(length_block / size_cell),
                    which here give 10 * 64 * 2 cells -->
                <x><n>10</n><length>64.0</length><progression>0.5</progression></x>
                <y><n>15</n><length>0.3</length><progression>1.0</progression></y>
                <z><n>15</n><length>0.3</length><progression>1.0</progression></z>
            </generator>
        </mesh>
    </meshes>

    <sh-arc>
        <max-iteration>5</max-iteration>
    </sh-arc>
    
    <physical-model-dusty-gas>
        <system name="UserSystemDustyGas">
            <name>SystemDustyGas</name>
            <gas-flow>
                <name>gas-fluid</name>
            </gas-flow>

            <dust-flow>
                <name>dust-fluid</name>
                <dust-species>species0</dust-species>
                <dust-species>species1</dust-species>
                <dust-species>species2</dust-species>
            </dust-flow>

        </system>
    </physical-model-dusty-gas>
</case>