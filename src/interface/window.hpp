#pragma once

namespace ngal {

class Window {
public:
	struct CreateInfo {
		const char* title;
		int width, height;
		int x, y;
	};

	virtual ~Window() {}
};

}
