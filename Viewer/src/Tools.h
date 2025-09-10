#pragma once
#include "SDG/SDG.h"

#include <stiif/stiif.h>

struct ToolUpdateData {
	stiif::image* img;
	SDG::Ref<SDG::Texture> texture;

	glm::vec2* viewSize;
	glm::vec2* viewPos;

	ImGuiWindowFlags* windowFlags;
};

class Tool {
public:
	virtual ~Tool() = default;

	// called in tool menu
	virtual void onEnable() { };
	// called in tool menu
	virtual void onDisable() { };

	// called before drawing texture only when tool enabled
	virtual void update(const ToolUpdateData& data) { };

	// called before drawing texture every time
	virtual void update_passive(const ToolUpdateData& data) { };

	virtual const char* get_name() const = 0;
};

class ZoomTool : public Tool {
public:
	ZoomTool() {}

	virtual void onEnable() override {
		m_scroolPevX = -1.0f;
		m_scroolPevY = -1.0f;
	}

	virtual void update(const ToolUpdateData& data) override {
		// lock scrolling
		if (lock_scrolling) {
			*data.windowFlags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollWithMouse;
			
			if (m_scroolPevX == -1.0f) {
				m_scroolPevX = ImGui::GetScrollX();
			}
			if (m_scroolPevY == -1.0f) {
				m_scroolPevY = ImGui::GetScrollY();
			}
			ImGui::SetScrollX(m_scroolPevX);
			ImGui::SetScrollY(m_scroolPevY);
		}
		

		// zooming
		if (ImGui::IsWindowHovered()) {
			float zoomAdd = ImGui::GetIO().MouseWheel * 0.05f;

			m_zoom = max(0.25f, m_zoom + zoomAdd);
			*data.viewPos -= (zoomAdd * (*data.viewSize) * 0.5f);
		}
	}

	virtual void update_passive(const ToolUpdateData& data) override {
		// apply zoom
		*data.viewSize *= m_zoom;
	}

	virtual const char* get_name() const override {
		return "Zoom";
	};

	bool lock_scrolling = true;
private:
	float m_zoom = 1.0f;
	float m_scroolPevX = -1.0f;
	float m_scroolPevY = -1.0f;
};

class MoveTool : public Tool {
public:
	virtual void update(const ToolUpdateData& data) override {
		*data.windowFlags = ImGuiWindowFlags_AlwaysVerticalScrollbar | ImGuiWindowFlags_AlwaysHorizontalScrollbar;

		if (ImGui::IsMouseDragging(ImGuiMouseButton_Left) && ImGui::IsWindowHovered()) {
			(*data.viewPos).x += ImGui::GetIO().MouseDelta.x;
			(*data.viewPos).y += ImGui::GetIO().MouseDelta.y;
		}
	}

	virtual const char* get_name() const override {
		return "Move";
	};

private:
};

class InteractTool : public Tool {
public:
	InteractTool() {
		m_zoom.lock_scrolling = false;
	}

	virtual void update(const ToolUpdateData& data) override {
		m_zoom.update(data);
		m_move.update(data);

		*data.windowFlags = ImGuiWindowFlags_AlwaysVerticalScrollbar | ImGuiWindowFlags_AlwaysHorizontalScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
	}

	virtual void update_passive(const ToolUpdateData& data) override {
		m_zoom.update_passive(data);
	}

	virtual const char* get_name() const override {
		return "Interact";
	};
private:
	ZoomTool m_zoom;
	MoveTool m_move;
};