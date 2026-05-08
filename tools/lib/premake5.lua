function addFiles(cpp,hpp)
    files { path.join(cpp, "**.cpp") }
    files { path.join(cpp, "**.c") }
    files { path.join(hpp, "**.hpp") }
    files { path.join(hpp, "**.h") }
end

function MakeProyectWithLib(project_name,test_route)

    project (project_name)
    targetdir "../bin/%{cfg.buildcfg}"
    kind "ConsoleApp"
    location ("../build/" ..project_name)
    links {"../lib/%{cfg.buildcfg}/Engine"}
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

    MakeProyectWithLib("Lib_test","../tests/demo_scene.cpp")


   
