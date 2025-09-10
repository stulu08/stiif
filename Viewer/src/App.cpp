#include "SDG/SDG.h"
#include "SDG/EntryPoint.h"

#include <stiif/stiif.h>
#include <stiif/extra/to_string.h>

#include "Tools.h"

inline std::string initalFile = "";

class MainLayer : public SDG::Layer {
private:
	SDG::Ref<SDG::Texture> m_texture;
	stiif::image* m_img;

	Tool* m_enabledTool;
	std::vector<SDG::Scope<Tool>> m_tools;
	ImGuiWindowFlags m_viewWindowFlags = 0;
	bool m_newImg = false;
	glm::vec2 m_viewPos = glm::vec2(-1.0f, -1.0f);
public:
	virtual void onAttach() override {
		ImGuiIO& io = ImGui::GetIO();
		io.IniFilename = NULL;
		io.ConfigFlags &= ~ImGuiConfigFlags_DockingEnable;
		ImGui::GetStyle().WindowRounding = 0.0f;

		// load all tools
		m_tools.push_back(SDG::createScope<InteractTool>());
		m_tools.push_back(SDG::createScope<ZoomTool>());
		m_tools.push_back(SDG::createScope<MoveTool>());

		m_enabledTool = m_tools.front().get();

		if (!initalFile.empty()) {
			LoadSTIFFImage(initalFile.c_str());
		}
	}
	virtual void onRender() override {
		ImGuiViewport* viewport = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(viewport->Pos);
		ImGui::SetNextWindowSize(viewport->Size);

		if (ImGui::Begin("##Main", (bool*)0, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_MenuBar)) {
			DrawMenuBar();
			DrawTooslMenu();
			ImGui::SameLine();
			DrawMainFrame();
		}
		ImGui::End();
	}

	void DrawTooslMenu() {
		ImGuiViewport* viewport = ImGui::GetMainViewport();
		const float toolsBarWidth = viewport->Size.x / 10.0f;
		if (ImGui::BeginChild("##Tools", ImVec2(toolsBarWidth, 0.0f), true)) {
			const float frameWidth = toolsBarWidth - (ImGui::GetStyle().ItemSpacing.x * 2.0f);
			for (auto&& tool : m_tools) {

				bool disabled = m_enabledTool == tool.get();

				if (disabled) {
					ImGui::PushItemFlag(ImGuiItemFlags_Disabled, true);
					ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * 0.5f);
				}

				if (ImGui::Button(tool->get_name(), { frameWidth, 0.0f }) && !disabled) {
					if(m_enabledTool)
						m_enabledTool->onDisable();

					m_enabledTool = tool.get();
					m_enabledTool->onEnable();
				}

				if (disabled) {
					ImGui::PopItemFlag();
					ImGui::PopStyleVar();
				}
			}

			ImGui::Separator();

			if (m_img && ImGui::TreeNode("Properties")) {
				
				ImGui::Text("Width:  %d", (int)m_img->head.width);
				ImGui::Text("Height: %d", (int)m_img->head.height);
				ImGui::Text("Format: %s", std::to_string(m_img->head.format).c_str());
				
				constexpr auto KB_20 = 1024 * 20;
				constexpr auto MB_20 = 1024 * 1024 * 20;
				constexpr auto B_TO_KB = 1.0f / (1024);
				constexpr auto MB_TO_KB = 1.0f / (1024 * 1024);

				int size = m_img->head.width * m_img->head.height * (int)stiif::get_pixel_size(m_img->head.format);
				if (size > MB_20) {
					ImGui::Text("Data Size: %.2f mb", size * MB_TO_KB);
				}
				else if (size > KB_20) {
					ImGui::Text("Data Size: %.2f kb", size * B_TO_KB);
				}
				else {
					ImGui::Text("Data Size: %d bytes", size);
				}

				ImGui::TreePop();
			}
			if (m_img && ImGui::TreeNode("Meta")) {
				static std::string name, value;

				ImGui::InputText("##Name", &name);
				if (name.size() > STIIF_META_NAME_MAX) {
					name.resize(STIIF_META_NAME_MAX);
				}
				ImGui::InputText("##Value", &value);
				if (value.size() > (STIIF_META_VALUE_MAX - 1)) {
					value.resize(STIIF_META_VALUE_MAX - 1);
				}

				if (ImGui::Button("Add")) {
					stiif::add_meta(m_img, name.c_str(), value.c_str(), value.size() + 1);
					name.clear();
					value.clear();
				}


				for (auto info = m_img->meta; info != nullptr; info = info->next) {
					if (ImGui::TreeNode(info->name)) {

						ImGui::Text("Size: %d", (int)info->size);

						if (info->value[info->size - 1] == '\0') {
							ImGui::Text(info->value);
						}

						if(ImGui::Button("Delete")) {
							stiif::remove_meta(m_img, info->name);
							ImGui::TreePop();
							break;
						}
						

						ImGui::TreePop();
					}
				}
				ImGui::TreePop();
			}
		}
		ImGui::EndChild();
	}

	void DrawMainFrame() {
		const glm::vec2 max = { ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y };
		if (ImGui::BeginChild("MainView", { max.x, max.y}, true, m_viewWindowFlags)) {
			if (m_texture) {
				//calculate optimal size
				const glm::vec2 optimal = max * 0.85f;
				const float tex_width = (float)m_texture->getWidth();
				const float tex_height = (float)m_texture->getHeight();
				const float tex_biggest = tex_width > tex_height ? tex_width : tex_height;
				const float biggest = tex_width > tex_height ? optimal.x : optimal.y;
				const float zoom = (biggest / tex_biggest);
				
				glm::vec2 view_size = { m_texture->getWidth() * zoom, m_texture->getHeight() * zoom };
				
				// reset view pos
				if (m_newImg) {
					m_viewPos = (max - view_size) * 0.5f;
					m_newImg = false;
				}

				// update tools
				if(m_enabledTool) {
					ToolUpdateData data;
					data.img = m_img;
					data.texture = m_texture;
					data.viewPos = &m_viewPos;
					data.viewSize = &view_size;
					data.windowFlags = &m_viewWindowFlags;

					m_enabledTool->update(data);

					for (auto&& tool : m_tools) {
						tool->update_passive(data);
					}
				}

				// draw texture 
				ImGui::SetCursorPosX(m_viewPos.x);
				ImGui::SetCursorPosY(m_viewPos.y);
				ImGui::Image(m_texture, view_size);
			}
		}
		ImGui::EndChild();
	}

	void DrawMenuBar() {
		if (ImGui::BeginMenuBar()) {
			if (ImGui::BeginMenu("File")) {
				if (ImGui::MenuItem("Load", "Ctrl+O")) {
					auto file = SDG::Platform::openFile("STIIF Files (*.stiif)\0*.stiif\0");;
					LoadSTIFFImage(file.c_str());
				}
				if (ImGui::MenuItem("Save", "Ctrl+S", false, m_img != nullptr)) {
					auto file = SDG::Platform::saveFile("STIIF Files (*.stiif)\0*.stiif\0");
					if (!file.empty()) {
						stiif::write_image(m_img, file.c_str());
						SDG::Application::get().setWindowTitle(std::string("STIIF-VIEWER - ") + file);
					}
					
				}
				ImGui::EndMenu();
			}
			if (ImGui::BeginMenu("View")) {
				ImGui::EndMenu();
			}
			if (ImGui::BeginMenu("Convert")) {
				static bool isFloat = false;
				ImGui::MenuItem("Import as float", "", &isFloat);
				ImGui::Separator();

				if (ImGui::MenuItem("From PNG")) {
					auto file = SDG::Platform::openFile("PNG images (*.png)\0*.png\0");;
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From JPEG")) {
					auto file = SDG::Platform::openFile("JPEG images (*.jpg, *.jpeg)\0*.jpg;*.jpeg\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From Bitmap")) {
					auto file = SDG::Platform::openFile("Bitmap images (*.bmp)\0*.bmp;\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From TGA")) {
					auto file = SDG::Platform::openFile("TGA images (*.tga)\0*.tga;\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From PIC image")) {
					auto file = SDG::Platform::openFile("PIC images (*.pic)\0*.pic;\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From HDR image")) {
					auto file = SDG::Platform::openFile("HDR image (*.hdr)\0*.hdr;\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From Portable Anymap")) {
					auto file = SDG::Platform::openFile("Portable Anymap (*.ppm, *pgm)\0*.ppm;*.pgm\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From Photoshop")) {
					auto file = SDG::Platform::openFile("Photoshop document (*.psd)\0*.psd\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}
				if (ImGui::MenuItem("From Other")) {
					auto file = SDG::Platform::openFile(
						"Supported formats (*.tga, *.png, *.jpg, *.jpeg, *.bmp, *.psd, *.hdr, *.ppm, *.pgm, *.pic)\0*.tga;*.png;*.jpg;*.jpeg;*.bmp;*.psd;*.hdr;*.ppm;*.pgm;*.pic\0"
						"TGA images (*.tga)\0*.tga\0"
						"PNG images (*.png)\0*.png\0"
						"JPEG images (*.jpg, *.jpeg)\0*.jpg;*.jpeg\0"
						"Bitmaps (*.bmp)\0*.bmp\0"
						"PIC images (*.pic)\0*.pic;\0"
						"HDR image (*.hdr)\0*.hdr;\0"
						"Photoshop documents (*.psd)\0*.psd\0"
						"Portable Anymaps (*.ppm, *.pgm)\0*.ppm;*.pgm\0"
						"All files (*.*)\0*.*\0");
					LoadNonSTIFFImage(file.c_str(), isFloat);
				}

				ImGui::EndMenu();
			}
			if (ImGui::BeginMenu("Help")) {
				if (ImGui::MenuItem("About")) {

				}
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}
	}

	void LoadSTIFFImage(const char* fName) {
		if (FILE* f = fopen(fName, "r")) {
			fclose(f);
			LoadSTIFFImage(stiif::read_image(fName), fName);
		}
	}
	void LoadNonSTIFFImage(const char* fName, bool asFloat) {
		if (FILE* f = fopen(fName, "r")) {
			fclose(f);
			LoadSTIFFImage(asFloat ? stiif::convertf(fName) : stiif::convert(fName), fName);
		}
	}
	void LoadSTIFFImage(stiif::image* img, const char* fName = "Loaded in memory") {
		if (m_img) {
			stiif::free_image(m_img);
		}

		if (img->head.format == stiif::pixel_format::R_G_B_8F || img->head.format == stiif::pixel_format::R_G_B_A_8F) {
			SDG::Application::get().setWindowTitle("STIIF-VIEWER - 8 bit floating point not supported by Viewer");
			stiif::free_image(img);
			return;
		}
		
		SDG::TextureSettings settings;
		settings.filtering = SDG::TextureFiltering::Linear;
		settings.wrap = SDG::TextureWrap::ClampToEdge;

		m_texture = SDG::Texture::create(img);
		m_img = img;
		m_newImg = true;

		SDG::Application::get().setWindowTitle(std::string("STIIF-VIEWER - ") + fName);
	}
};

SDG::Application* SDG::CreateApplication(int argc, char** argv) {
	if (argc > 1) {
		initalFile = argv[1];
	}
	SDG::ApplicationInfo info;
	info.title = "STIIF-VIEWER";
	info.VSync = true;
	info.loadWindowPosSizeFromConfig = false;

	SDG::Application* app = new SDG::Application(info);
	app->pushLayer<MainLayer>();
	
	return app;
}