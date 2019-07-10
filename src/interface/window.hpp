#pragma once

namespace ngal {

class Window {
public:
	struct CreateInfo {
		const char* title;
		int width, height;
		int x, y;
		uint32_t flags = 0;
	};

	virtual ~Window() {}
};

}
