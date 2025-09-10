#pragma once
#include "Core.h"

namespace SDG {
	class STULU_API Layer
	{
	public:
		virtual ~Layer() {};

		virtual void onAttach(){}
		virtual void onDetach(){}
		virtual void onRender() {}
		
		virtual bool onMouseScroll(const glm::vec2& delta) { return false; }
		virtual bool onMouseMove(const glm::vec2& delta) { return false; }
		virtual bool onMouseDown(int button) { return false; }
		virtual bool onMouseUp(int button) { return false; }
		virtual bool onKeyDown(int button) { return false; }
		virtual bool onKeyUp(int button) { return false; }
	};
}

