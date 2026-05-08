function addFiles(cpp,hpp)
    files { path.join(cpp, "**.cpp") }
    files { path.join(cpp, "**.c") }
    files { path.join(hpp, "**.hpp") }
    files { path.join(hpp, "**.h") }
end

function MakeProyect(project_name,test_route)

    project (project_name)
    dependson("Engine")
    targetdir "../bin/%{cfg.buildcfg}"
    includedirs {"../include/"}
    kind "ConsoleApp"
    location ("../build/" ..project_name)
    links {"Engine"}
    --conan_config_lib()
    conan_config_exec()      
    includedirs {"../include/Engine"}
    includedirs {"../include/Imgui"}
    
    files{
        (test_route)
    }
end

function MakeProyectWithLib(project_name,test_route)

    project (project_name)
    targetdir "../bin/%{cfg.buildcfg}"
    kind "ConsoleApp"
    location ("../build/" ..project_name)
    links {"../bin/%{cfg.buildcfg}/Engine"}
    --conan_config_lib()
    conan_config_exec()     
    linkoptions { conan_exelinkflags }
        includedirs{ conan_includedirs }
        libdirs{ conan_libdirs }
        links{ conan_libs, conan_system_libs , conan_frameworks } 
    includedirs {"../include/Engine"}
    
    files{
        (test_route),
        "../include/**.hpp",
        "../include/**.h"
    }
end
	

function conan_config_exec()
    configsDefine = {'DEBUG','NDEBUG','RDBInfo'}
	configs = {'Debug','Release','RelWithDebInfo'}
	for i = 1,3 do
		filter("configurations:"..configs[i])
		include("../build/deps/"..configs[i].."/conanbuildinfo.premake.lua")

			linkoptions { conan_exelinkflags }
			includedirs{ conan_includedirs }
			libdirs{ conan_libdirs }
			links{ conan_libs }
			links{ conan_system_libs }
			links{ conan_frameworks }
			defines{ conan_defines}
			defines (configsDefine[i])

            if(i == 1)then
                    symbols "On"
            
            elseif(i == 2)then
                optimize "On"
            
            elseif(i==3)then
                    symbols "On"
                optimize "On"
            
	        end
		filter{}
	end
end

function conan_config_lib()
    configsDefine = {'DEBUG','NDEBUG','RDBInfo'}
	configs = {'Debug','Release','RelWithDebInfo'}
	for i = 1,3 do
		filter("configurations:"..configs[i])
		include("../build/deps/"..configs[i].."/conanbuildinfo.premake.lua")

        defines (configsDefine[i])
		linkoptions { conan_sharedlinkflags }
		includedirs{ conan_includedirs }
		defines{ conan_defines }

            if(i == 1)then
            symbols "On"
            
            elseif(i == 2)then
                optimize "On"
            
            elseif(i==3)then
                    symbols "On"
                optimize "On"
            
	        end
		filter{}
	end
end

solution "KM_Graphics"
    location "../build"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    architecture "x86_64"

    configurations {"Debug", "Release","RelWithDebInfo"}
   
    files{
            "premake5.lua",
             files { path.join("../shaders", "**.fs") },
             files { path.join("../shaders", "**.vs") },
             files { path.join("../shaders", "**.shader") }


    }

    project "Engine"

        conan_config_lib()
    
        targetdir "../lib/%{cfg.buildcfg}"

        includedirs {
         "../include/Engine",
         "../include/Imgui",
        }

        kind "StaticLib"

        location "../build/Engine"
        addFiles("../src/Imgui/","../include/Imgui/")
        addFiles("../src/Engine/","../include/Engine/")

    --MakeProyect("Window_Test","../tests/window_test.cpp")
    --MakeProyect("Triangle_Test","../tests/triangle_test.cpp")
    --MakeProyect("Entities_Test","../tests/entities_test.cpp")
    --MakeProyect("Threads_Test","../tests/threads_test.cpp")
    --MakeProyect("Render_Component_Test","../tests/render_component_test.cpp")
    --MakeProyect("Shader_Test","../tests/shader_test.cpp")
    --MakeProyect("Shader_and_Render_Test","../tests/shader_and_render_test.cpp")
    --MakeProyect("Camera_Test","../tests/camera_test.cpp")
   -- MakeProyect("Resource_Manager_Test","../tests/resource_manager_test.cpp")
   
    --MakeProyect("Parent_And_Lights_test","../tests/parent_and_light_test.cpp")
    --MakeProyect("AssimpMesh_test","../tests/assimpmesh_test.cpp")
    MakeProyect("Lib_test","../tests/demo_scene.cpp")


   
