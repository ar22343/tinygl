#define _CRT_SECURE_NO_WARNINGS true

#include "tinygl.h"

void Window::deleteAll() {

	if (this->rect.size() > 0) {

		for (int i = 0; i >= this->rect.size(); i++) {

			//do something about them

		}

		this->rect.clear();

	}

	if (this->textBox.size() > 0) {

		for (int i = 0; i >= this->textBox.size(); i++) {

			//do something about them

		}

		this->textBox.clear();

	}

}

int Window::addRect(float x, float y, float width, float height) {

	tinygl::rect r = { x, y, width, height };

	this->rect.push_back(r);

	return this->rect.size();

}

int Window::removeRect(int id) {

	for (int i = id; i < this->rect.size() - id; i ++ ) {

		this->rect[i] = this->rect[i + 1];

	}

	this->rect.pop_back();

	return id;

}

int Window::addTextBox(tinyText text, int length) {

	tinygl::textBox t = { text.x, text.y, text.size, 0, 0, text.text, length };

	this->textBox.push_back(t);

	return this->textBox.size();

}

int Window::removeTextBox(int id) {

	for (int i = id; i < this->textBox.size() - id; i++) {

		this->textBox[i] = this->textBox[i + 1];

	}

	this->textBox.pop_back();

	return id;

}

int Window::printRectList() {

	int j = 0;

	printf("\tID\n");

	for (int i = 0; i < this->rect.size(); i++) {

		printf("\tId: %d\n", i+1);
		j++;

	}

	return j;

}

int Window::getKey(int keyCode) {

	return glfwGetKey(this->window, keyCode);


}

int Window::getCloseStatus() {

	return !glfwWindowShouldClose(this->window);

}

void Window::close() {

	glfwSetWindowShouldClose(this->window, GLFW_TRUE);

}

void Window::update() {

	glClear(GL_COLOR_BUFFER_BIT);

	this->rectDraw.drawRectBuffer(this->rect.data(), this->rect.size());
	this->textDraw.drawTextBoxBuffer(this->textBox.data(), this->textBox.size());

	glfwSwapBuffers(this->window);
	glfwPollEvents();

}

int rectDrawer::read(const char* filename, int* filesize, char* buffer) {

	FILE* file = fopen(filename, "rb");

	if (!file) {

		printf("Could not open shader file %s: Error:004\n", filename);

		return 0;

	}

	fseek(file, 0, SEEK_END);
	int size = ftell(file)+1;
	rewind(file);

	if (*filesize == 0) {

		*filesize = size;
		
		fclose(file);

		return 0;

	}

	if (buffer == NULL) {

		printf("Buffer set as NULL isnt allowed: Error:005");

		fclose(file);

		return 0;

	}

	int read = fread(buffer, 1, size-1, file);
	buffer[size - 1] = '\0';

	fclose(file);

	return read;

}

void rectDrawer::drawRectBuffer(tinygl::rect* rects, int size) {

	float* buf = static_cast<float*>(malloc(size * 18 * sizeof(float)));
	int bufSize = size * 18 * sizeof(float);

	for (int i = 0; i < size; i++) {

		buf[i * 18] = static_cast<float>((rects[i].x * 2.0 / this->width) - 1.0);
		buf[i * 18 + 1] = static_cast<float>((rects[i].y * 2.0 / this->height) - 1.0);
		buf[i * 18 + 2] = static_cast<float>(0.5);

		buf[i * 18 + 3] = static_cast<float>(((rects[i].x + rects[i].w) * 2.0 / this->width) - 1.0);
		buf[i * 18 + 4] = static_cast<float>((rects[i].y * 2.0 / this->height) - 1.0);
		buf[i * 18 + 5] = static_cast<float>(0.5);

		buf[i * 18 + 6] = static_cast<float>(((rects[i].x + rects[i].w) * 2.0 / this->width) - 1.0);
		buf[i * 18 + 7] = static_cast<float>(((rects[i].y + rects[i].h) * 2.0 / this->height) - 1.0);
		buf[i * 18 + 8] = static_cast<float>(0.5);

		buf[i * 18 + 9] = static_cast<float>((rects[i].x * 2.0 / this->width) - 1.0);
		buf[i * 18 + 10] = static_cast<float>((rects[i].y * 2.0 / this->height) - 1.0);
		buf[i * 18 + 11] = static_cast<float>(0.5);

		buf[i * 18 + 12] = static_cast<float>(((rects[i].x + rects[i].w) * 2.0 / this->width) - 1.0);
		buf[i * 18 + 13] = static_cast<float>(((rects[i].y + rects[i].h) * 2.0 / this->height) - 1.0);
		buf[i * 18 + 14] = static_cast<float>(0.5);

		buf[i * 18 + 15] = static_cast<float>((rects[i].x * 2.0 / this->width) - 1.0);
		buf[i * 18 + 16] = static_cast<float>(((rects[i].y + rects[i].h) * 2.0 / this->height) - 1.0);
		buf[i * 18 + 17] = static_cast<float>(0.5);

	}

	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, bufSize, buf, GL_STATIC_DRAW);

	glUseProgram(this->shaderProgram);
	glBindVertexArray(this->VAO);
	
	glDrawArrays(GL_TRIANGLES, 0, size * 6);

	free(buf);

}

void rectDrawer::begin(const char* vertfile, const char* fragfile, float windowW, float windowH) {

	this->width = windowW;
	this->height = windowH;

	glGenBuffers(1, &this->VBO);
	glGenVertexArrays(1, &this->VAO);

	glBindVertexArray(this->VAO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);

	this->vert = glCreateShader(GL_VERTEX_SHADER);
	this->frag = glCreateShader(GL_FRAGMENT_SHADER);

	this->shaderProgram = glCreateProgram();

	int vertsize = 0;
	read(vertfile, &vertsize, NULL);

	int fragsize = 0;
	read(fragfile, &fragsize, NULL);

	char* vertsrc = static_cast<char*>(malloc(vertsize + 1));
	char* fragsrc = static_cast<char*>(malloc(fragsize + 1));

	read(vertfile, &vertsize, vertsrc);
	read(fragfile, &fragsize, fragsrc);

	glShaderSource(this->vert, 1, &vertsrc, NULL);
	glShaderSource(this->frag, 1, &fragsrc, NULL);

	glCompileShader(this->vert);
	glCompileShader(this->frag);

	glAttachShader(this->shaderProgram, this->vert);
	glAttachShader(this->shaderProgram, this->frag);

	glLinkProgram(this->shaderProgram);

	glDeleteShader(this->vert);
	glDeleteShader(this->frag);

	free(vertsrc);
	free(fragsrc);

}

int textDrawer::read(const char* filename, int* filesize, char* buffer) {

	FILE* file = fopen(filename, "rb");

	if (!file) {

		printf("Could not open shader file %s: Error:004\n", filename);

		return 0;

	}

	fseek(file, 0, SEEK_END);
	int size = ftell(file) + 1;
	rewind(file);

	if (*filesize == 0) {

		*filesize = size;

		fclose(file);

		return 0;

	}

	if (buffer == NULL) {

		printf("Buffer set as NULL isnt allowed: Error:005");

		fclose(file);

		return 0;

	}

	int read = fread(buffer, 1, size - 1, file);
	buffer[size - 1] = '\0';

	fclose(file);

	return read;

}

void textDrawer::begin(const char* vertfile, const char* fragfile, const char* font, float cutXt, float cutYt, float windowW, float windowH) {

	this->width = windowW;
	this->height = windowH;

	glGenBuffers(1, &this->VBO);
	glGenVertexArrays(1, &this->VAO);

	glBindVertexArray(this->VAO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	this->vert = glCreateShader(GL_VERTEX_SHADER);
	this->frag = glCreateShader(GL_FRAGMENT_SHADER);

	this->shaderProgram = glCreateProgram();

	int vertsize = 0;
	read(vertfile, &vertsize, NULL);

	int fragsize = 0;
	read(fragfile, &fragsize, NULL);

	char* vertsrc = static_cast<char*>(malloc(vertsize + 1));
	char* fragsrc = static_cast<char*>(malloc(fragsize + 1));

	read(vertfile, &vertsize, vertsrc);
	read(fragfile, &fragsize, fragsrc);

	glShaderSource(this->vert, 1, &vertsrc, NULL);
	glShaderSource(this->frag, 1, &fragsrc, NULL);

	glCompileShader(this->vert);
	glCompileShader(this->frag);

	glAttachShader(this->shaderProgram, this->vert);
	glAttachShader(this->shaderProgram, this->frag);

	int texSize = 0;
	int width;
	int height;
	readTex(font, &texSize, NULL, &width, &height);

	if (texSize != width * height * 24) printf("Warning size not equal\n");

	char* image = static_cast<char*>(malloc(texSize));

	readTex(font, &texSize, image, &width, &height);

	glCreateTextures(GL_TEXTURE_2D, 1, &this->texture);

	glBindTexture(GL_TEXTURE_2D, this->texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR, GL_UNSIGNED_BYTE, image);

	glLinkProgram(this->shaderProgram);

	glDeleteShader(this->vert);
	glDeleteShader(this->frag);

	free(vertsrc);
	free(fragsrc);

	free(image);

	glBindVertexArray(0);

	this->cutX = cutXt;
	this->cutY = cutYt;

}

int textDrawer::readTex(const char* filename, int* filesize, char* buffer, int* width, int* height) {

	FILE* file = fopen(filename, "rb");

	if (!file) {

		printf("Could not open shader file %s: Error:004\n", filename);

		return 0;

	}

	fseek(file, 0, SEEK_END);
	int size = ftell(file);
	rewind(file);

	int headerEnd = 0;

	if (size > 30) {

		fseek(file, 10, SEEK_SET);
		fread(&headerEnd, 4, 1, file);

		fseek(file, 18, SEEK_SET);
		fread(width, 4, 1, file);

		fseek(file, 22, SEEK_SET);
		fread(height, 4, 1, file);

	}

	fseek(file, 0, SEEK_END);
	size = ftell(file) - headerEnd;
	rewind(file);

	if (*filesize == 0) {

		*filesize = size;

		fclose(file);

		return 0;

	}

	if (buffer == NULL) {

		printf("Buffer set as NULL isnt allowed: Error:005");

		fclose(file);

		return 0;

	}

	fseek(file, headerEnd, SEEK_SET);

	int read = fread(buffer, 1, size, file);

	fclose(file);

	return read;

}

void textDrawer::drawTextBoxBuffer(tinygl::textBox* boxes, int size) {

	int bufferSize = 0;

	for (int i = 0; i < size; i++) {

		bufferSize += boxes[i].size;

	}

	bufferSize *= 30;

	float* buf = static_cast<float*>(malloc(bufferSize * sizeof(float)));
	int bufSize = bufferSize * sizeof(float);

	float height = boxes[0].sizeMultiplier;
	float width = height / 2.0;

	float biasX = 1.0;
	float biasY = 0.0;

	int index = 0;

	for (int i = 0; i < size; i++) {

		for (int j = 0; j < boxes[i].size; j++) {

			biasX = boxes[i].text[j] - 65;

			buf[(index + j) * 30] = static_cast<float>(((boxes[i].x + j * width) * 2.0 / this->width) - 1.0);
			buf[(index + j) * 30 + 1] = static_cast<float>((boxes[i].y * 2.0 / this->height) - 1.0);
			buf[(index + j) * 30 + 2] = static_cast<float>(0.5);

			buf[(index + j) * 30 + 3] = static_cast<float>(biasX / this->cutX);
			buf[(index + j) * 30 + 4] = static_cast<float>(biasY / this->cutY);

			buf[(index + j) * 30 + 5] = static_cast<float>((((boxes[i].x + j * width) + width) * 2.0 / this->width) - 1.0);
			buf[(index + j) * 30 + 6] = static_cast<float>((boxes[i].y * 2.0 / this->height) - 1.0);
			buf[(index + j) * 30 + 7] = static_cast<float>(0.5);

			buf[(index + j) * 30 + 8] = static_cast<float>((1.0 + biasX) / this->cutX);
			buf[(index + j) * 30 + 9] = static_cast<float>(biasY / this->cutY);

			buf[(index + j) * 30 + 10] = static_cast<float>((((boxes[i].x + j * width) + width) * 2.0 / this->width) - 1.0);
			buf[(index + j) * 30 + 11] = static_cast<float>(((boxes[i].y + height) * 2.0 / this->height) - 1.0);
			buf[(index + j) * 30 + 12] = static_cast<float>(0.5);

			buf[(index + j) * 30 + 13] = static_cast<float>((1.0 + biasX) / this->cutX);
			buf[(index + j) * 30 + 14] = static_cast<float>((1.0 + biasY) / this->cutY);

			buf[(index + j) * 30 + 15] = static_cast<float>(((boxes[i].x + j * width) * 2.0 / this->width) - 1.0);
			buf[(index + j) * 30 + 16] = static_cast<float>((boxes[i].y * 2.0 / this->height) - 1.0);
			buf[(index + j) * 30 + 17] = static_cast<float>(0.5);

			buf[(index + j) * 30 + 18] = static_cast<float>(biasX / this->cutX);
			buf[(index + j) * 30 + 19] = static_cast<float>(biasY / this->cutY);

			buf[(index + j) * 30 + 20] = static_cast<float>((((boxes[i].x + j * width) + width) * 2.0 / this->width) - 1.0);
			buf[(index + j) * 30 + 21] = static_cast<float>(((boxes[i].y + height) * 2.0 / this->height) - 1.0);
			buf[(index + j) * 30 + 22] = static_cast<float>(0.5);

			buf[(index + j) * 30 + 23] = static_cast<float>((1.0 + biasX) / this->cutX);
			buf[(index + j) * 30 + 24] = static_cast<float>((1.0 + biasY) / this->cutY);

			buf[(index + j) * 30 + 25] = static_cast<float>(((boxes[i].x + j * width) * 2.0 / this->width) - 1.0);
			buf[(index + j) * 30 + 26] = static_cast<float>(((boxes[i].y + height) * 2.0 / this->height) - 1.0);
			buf[(index + j) * 30 + 27] = static_cast<float>(0.5);

			buf[(index + j) * 30 + 28] = static_cast<float>(biasX / this->cutX);
			buf[(index + j) * 30 + 29] = static_cast<float>((1.0 + biasY) / this->cutY);

		}

		index += boxes[i].size;

	}

	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, bufSize, buf, GL_STATIC_DRAW);

	glUseProgram(this->shaderProgram);
	glBindVertexArray(this->VAO);
	
	int location = glGetUniformLocation(this->shaderProgram, "sampler");

	glUniform1i(location, 0);

	glDrawArrays(GL_TRIANGLES, 0, bufferSize /  5);

	free(buf); 

}

