workspace "MainProjSol"
    architecture "x64"

    configurations {

        "Debug",
        "Release",
        "Dist"

    }

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project "OglProj1" 
    location "OglProj1"
    kind "ConsoleApp"
    language "C++"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    pchheader "pch.h"
    pchsource "%{prj.name}/src/pch.cpp" 

    files {
        "%{prj.name}/src/**.h",
        "%{prj.name}/src/**.cpp",
        "%{prj.name}/src/**.c"
    }
    
    -- Assuming your shaders/textures are in a folder named "assets" or "resources"
    -- Replace "assets" with whatever your folder is named
    postbuildcommands {
        "{COPYDIR} %{prj.location}/res %{cfg.targetdir}/res"
    }

    includedirs {
        "%{prj.name}/src",
        "%{prj.name}/vendor/includes"
    }

    libdirs {
        "%{prj.name}/vendor/lib"
    }

    links {
        "glfw3.lib",
        "opengl32.lib"
    }

    filter "system:windows"
        cppdialect "C++23"
        staticruntime "Off"
        systemversion "latest"

        defines "OGL_WINDOWS"

    filter "configurations:Debug"
        defines "OGL_DEBUG"
        symbols "On"
        runtime "Debug"

    filter "configurations:Release"
        defines "OGL_RELEASE"
        optimize "On"
        runtime "Release"

    filter "configurations:Dist"
        defines "OGL_DIST"
        optimize "On"
        runtime "Release"