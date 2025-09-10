-- Implement the solution_items command for solution-scope files
require('vstudio')

local function add_win_setup_solution(prj)
	local project_type_GUID = "{840C416C-B8F3-42BC-B0DD-F6BB14C9F8CB}"
	local projectName = prj.name
	local projLocation = prj.location .. "/" .. projectName .. ".aiproj"
	local uuid = prj.uuid
	
	premake.push("Project(\"" .. project_type_GUID .. "\") = \"".. projectName .. "\", \"" .. projLocation .. "\", \"{" .. uuid .. "}\"")
	premake.pop("EndProject")

	printf("%s Registered at: %s", projectName, prj.location)
end

local p = premake
local vstudio = p.vstudio
local sln2005 = p.vstudio.sln2005
local tree = p.tree

premake.override(premake.vstudio.sln2005, "projects", function(base, wks)
	local tr = p.workspace.grouptree(wks)
	tree.traverse(tr, {
		onleaf = function(n)
			local prj = n.project
			if prj.location:endswith("Setup") then
				add_win_setup_solution(prj)
				premake.tree.remove(n)
			else
				p.x('Project("{%s}") = "%s", "%s", "{%s}"', vstudio.tool(prj), prj.name, sln2005.buildRelativePath(prj), prj.uuid)
				p.push()
				sln2005.projectdependencies(prj)
				p.pop('EndProject')
			end
		end,

		onbranch = function(n)
			p.push('Project("{2150E333-8FDC-42A3-9474-1A3956D46DE8}") = "%s", "%s", "{%s}"', n.name, n.name, n.uuid)
			p.pop('EndProject')
		end,
	})

end)