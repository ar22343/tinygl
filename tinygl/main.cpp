#include "tinygl.h"

int main() {

	Window win(800, 600, "window");

	while (win.getCloseStatus()) {

		win.update();

	}

	return 0;

}
