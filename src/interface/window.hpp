#pragma once

namespace ngal {

class IWindow {
public:
	struct CreateInfo {
		const char* title;
		int width, height;
		int x, y;
	};

	virtual ~IWindow() {}
};

}
