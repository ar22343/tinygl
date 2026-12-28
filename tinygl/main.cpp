#include "tinygl.h"

int main() {

	Window win(800, 600, "window");

	const int sizeI = (800 / 32) * (600 / 64);

	char a[sizeI] = {};

	tinyText tex[600 / 64] = {};
	for (int i = 0; i < 600 / 64; i++) {

		tex[i].x = 0;
		tex.size = 64;

	}

	tex[0].y = 600 - 64;
	tex[0].text = a;

	int id[600 / 64];
	id[0] = win.addTextBox(tex[0], 0);

	glClearColor(0.5, 0.5, 0.5, 1.0);

	int pressed[26] = {};
	int pressedB = 0;

	int del = 0;

	int typed = 0;

	int j = 0;

	while (win.getCloseStatus()) {

		for (int i = 65; i < 91; i++) {

			if (win.getKey(i) == GLFW_PRESS && !pressed[i - 65]) {

				pressed[i - 65] = 1;
				win.removeTextBox(id);
				typed++;
				if (typed > sizeI) typed = sizeI;
				a[typed - 1] = i;
				win.addTextBox(tex, typed);

			}
			if (win.getKey(i) == GLFW_RELEASE) pressed[i - 65] = 0;

		}

		if (win.getKey(GLFW_KEY_SPACE) == GLFW_PRESS && !pressedB) {

			pressedB = 1;
			win.removeTextBox(id);
			typed++;
			if (typed > sizeI) typed = sizeI;
			a[typed - 1] = ' ';
			win.addTextBox(tex, typed);

		}
		if (win.getKey(GLFW_KEY_SPACE) == GLFW_RELEASE) pressedB = 0;

		if (win.getKey(GLFW_KEY_BACKSPACE) == GLFW_PRESS && !del) {

			del = 1;
			win.removeTextBox(id);
			typed--;
			if (typed < 0) typed = 0;
			win.addTextBox(tex, typed);

		}
		if (win.getKey(GLFW_KEY_BACKSPACE) == GLFW_RELEASE) del = 0;

		if (win.getKey(GLFW_KEY_ENTER) == GLFW_PRESS) {

			if (!strncmp(a, "CREATE", 6)) {

				j = win.addRect(100, 100, 200, 200);
				a[0] = 0;
				a[1] = 0;
				a[2] = 0;
				a[3] = 0;
				a[4] = 0;
				a[5] = 0;

				win.removeTextBox(id);
				typed -= 6;
				if (typed < 0) typed = 0;
				win.addTextBox(tex, typed);

			}

			if (!strncmp(a, "DELETE", 6)) {

				win.removeRect(j);
				a[0] = 0;
				a[1] = 0;
				a[2] = 0;
				a[3] = 0;
				a[4] = 0;
				a[5] = 0;

				win.removeTextBox(id);
				typed -= 6;
				if (typed < 0) typed = 0;
				win.addTextBox(tex, typed);

			}

			if (!strncmp(a, "EXIT", 4)) {

				win.close();

			}

		}

		win.update();

	}

	return 0;

}