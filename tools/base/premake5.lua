function addFiles(cpp,hpp)
    files { path.join(cpp, "**.cpp") }
    files { path.join(cpp, "**.c") }
    files { path.join(hpp, "**.hpp") }
    files { path.join(hpp, "**.h") }
end
function addShader(location)
    files { path.join(location, "**.fs") }
    files { path.join(location, "**.vs") }
    files { path.join(location, "**.shader") }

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
    includedirs {"../include/Audio"}
    files{
        (test_route)
    }
end
	
configsDefine = {'DEBUG','NDEBUG','RDBInfo'}
configs = {'Debug','Release','RelWithDebInfo'}

function conan_config_exec()
    configsDefine = {'DEBUG','NDEBUG','RDBInfo'}
	configs = {'Debug','Release','RelWithDebInfo'}
	for i = 1, #configs do
		include("../build/deps/"..configs[i].."/conanbuildinfo.premake.lua")
		filter("configurations:"..configs[i])
		    linkoptions { conan_exelinkflags }
		    includedirs{ conan_includedirs }
		    libdirs{ conan_libdirs }
		    links{ conan_libs }
		    links{ conan_system_libs }
		    links{ conan_frameworks }
		    defines{ conan_defines}
		    defines (configsDefine[i])
           

		filter{}
	end
end

function conan_config_lib()
    configsDefine = {'DEBUG','NDEBUG','RDBInfo'}
	configs = {'Debug','Release','RelWithDebInfo'}
    for i = 1, #configs do
        include("../build/deps/" .. configs[i] .. "/conanbuildinfo.premake.lua")
        filter("configurations:" .. configs[i])
            defines(configsDefine[i])
            linkoptions { conan_sharedlinkflags }
            includedirs { conan_includedirs }
            defines { conan_defines }
            
        filter {}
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
     addShader("../shaders/"),      
    }

    project "Engine"

        conan_config_lib()
    
        targetdir "../bin/%{cfg.buildcfg}"

        includedirs {
         "../include/Engine",
         "../include/Imgui",
         "../include/Audio"
        }

        kind "StaticLib"

        location "../build/Engine"
        addFiles("../src/Imgui/","../include/Imgui/")
        addFiles("../src/Engine/","../include/Engine/")
        addFiles("../src/Audio/","../include/Audio/")

    MakeProyect("DemoScene Test","../tests/demo_scene.cpp")




   
