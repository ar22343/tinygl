#pragma once

#define _CRT_SECURE_NO_WARNINGS true
#define testPing printf("test\n");

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

struct tinyText {

	float x;
	float y;
	char* text;
	float size;

};

namespace tinygl {

	struct rect {

		float x;
		float y;
		float w;
		float h;

	};

	struct button {



	};

	struct textBox {

		float x;
		float y;
		float sizeMultiplier;
		float customWidth;
		float customHeight;
		char* text;
		int size; //characters 0 characters for {}

	};

}

class rectDrawer {

	GLuint VBO;
	GLuint VAO;
	GLuint vert;
	GLuint frag;
	GLuint shaderProgram;

	float width;
	float height;

public:

	void begin(const char* vertfile, const char* fragfile, float windowW, float windowH);

	~rectDrawer() {

		glDeleteProgram(this->shaderProgram);

		glDeleteBuffers(1, &this->VBO);
		glDeleteVertexArrays(1, &this->VAO);

	}

	int read(const char* filename, int* filesize, char* buffer);

	void drawRectBuffer(tinygl::rect* rects, int size);

};

class textDrawer {

	GLuint VBO;
	GLuint VAO;
	GLuint vert;
	GLuint frag;
	GLuint shaderProgram;

	GLuint texture;

	float width;
	float height;
	float cutX;
	float cutY;

public:

	void begin(const char* vertfile, const char* fragfile, const char* font, float cutX, float cutY, float windowW, float windowH);

	~textDrawer() {

		glDeleteProgram(this->shaderProgram);

		glDeleteBuffers(1, &this->VBO);
		glDeleteVertexArrays(1, &this->VAO);

		glDeleteTextures(1, &this->texture);

	}

	int read(const char* filename, int* filesize, char* buffer);

	int readTex(const char* filename, int* filesize, char* buffer, int* width, int* height);

	void drawTextBoxBuffer(tinygl::textBox* boxes, int size);

};

class Window {

	GLFWwindow* window;
	int width;
	int height;

	std::vector<tinygl::rect> rect;
	std::vector<tinygl::textBox> textBox;

	rectDrawer rectDraw;
	textDrawer textDraw;

public:

	Window(int iWidth, int iHeight, const char* sName) : width(iWidth), height(iHeight) {

		if (!glfwInit()) {

			printf("Could not initialize glfw: Error:001\n");

			return;

		}

		glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

		this->window = glfwCreateWindow(width, height, sName, NULL, NULL);

		if (!this->window) {

			printf("Could not create window: Error:002\n");

			return;

		}

		glfwMakeContextCurrent(this->window);

		if (glewInit() != GLEW_OK) {

			printf("Could not initialize glew: Error:003\n");

			return;

		}

		this->rect.clear();
		this->textBox.clear();

		this->rectDraw.begin("shader.vert", "shader.frag", static_cast<float>(width), static_cast<float>(height));
		this->textDraw.begin("text.vert", "text.frag", "font.bmp", 26, 1, static_cast<float>(width), static_cast<float>(height));

	}

	~Window() {

		deleteAll();
		glfwDestroyWindow(this->window);
		glfwTerminate();

	}

	void deleteAll();

	int addRect(float x, float y, float width, float height);

	int removeRect(int id);

	int addTextBox(tinyText text, int length);

	int removeTextBox(int id);

	int printRectList();

	int getKey(int keyCode);

	int getCloseStatus();

	void close();

	void update();

};

