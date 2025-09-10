vulkanSDK = os.getenv("VULKAN_SDK")

ProjectDir = {}
ProjectDir["SDG"] = "%{wks.location}/Viewer/SDG"

IncludeDir = {}
IncludeDir["GLFW"] = "%{ProjectDir.SDG}/vendor/GLFW/include"
IncludeDir["Glad"] = "%{ProjectDir.SDG}/vendor/Glad/include"
IncludeDir["ImGui"] = "%{ProjectDir.SDG}/vendor/imgui"
IncludeDir["glm"] = "%{ProjectDir.SDG}/vendor/glm"
IncludeDir["stb_image"] = "%{ProjectDir.SDG}/vendor/stb_image"

group "Viewer-Dependencies"
include "SDG/vendor/GLFW"
include "SDG/vendor/Glad"
include "SDG/vendor/imgui"
include "SDG"
group ""

project "STIIF-Viewer"
	kind "ConsoleApp"
	language "C++"
	cppdialect "C++17"
	staticruntime "on"
	targetdir ("bin/" .. outputdir .. "")
	objdir ("bin-int/" .. outputdir .. "")
	defines
	{
		"_CRT_SECURE_NO_WARNINGS",
		
		"STIIF_INLINE",
		"STIIF_NO_BUILD_STBI"
	}
	defines
	{
		--"ST_DYNAMIC_LINK",
	}
	files
	{
		"src/**.h",
		"src/**.cpp"
	}

	includedirs
	{
		"src",
		"%{wks.location}/stiif/src",
		"%{ProjectDir.SDG}/src/Stulu/",
		"%{ProjectDir.SDG}/vendor",
		"%{IncludeDir.glm}",
		"%{IncludeDir.ImGui}"
	}
	
	links
	{
		"SDG"
	}
	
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
		kind "WindowedApp"
		runtime "Release"
		optimize "on"
		symbols "off"
