project "ThumbnailProvider"
    kind "SharedLib"
    language "C++"
	cppdialect "C++17"
	
    targetdir ("bin/" .. outputdir .. "")
	objdir ("bin-int/" .. outputdir .. "")

	defines
	{
		"_CRT_SECURE_NO_WARNINGS",
		
		"STIIF_INLINE",
		"STIIF_NO_BUILD_STBI"
	}

    files 
	{ 
		"src/**.h", 
		"src/**.cpp",
		"src/**.def"
	}

    includedirs 
	{ 
		"include",
		"%{wks.location}/stiif/src",
	}

    links { "Ole32.lib", "Shell32.lib", "Shlwapi.lib" }

    filter "system:windows"
		systemversion "latest"

	filter "configurations:Debug"
		defines "ST_DEBUG"
		runtime "Debug"
		optimize "off"
		symbols "on"

	filter "configurations:Release"
		defines "ST_RELEASE"
		runtime "Release"
		optimize "on"
		symbols "on"

	filter "configurations:Dist"
		defines "ST_DIST"
		runtime "Release"
		optimize "on"
		symbols "off"