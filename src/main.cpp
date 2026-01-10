#include "../lib/include/glad/glad.h"
#include <GLFW/glfw3.h>

#include "shader.h"
#include "texture.h"

constexpr float scr_w = 800;
constexpr float scr_h = 600;

float last_x = 400, last_y = 300;
bool first_mouse = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

void check_error(bool condition, std::string message) 
{
	if (condition) 
	{
		std::cerr << message << std::endl;
		glfwTerminate();
		exit(-1);
	}
}

void process_input(GLFWwindow *window) 
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

void clear() {
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void display(GLFWwindow *window) {
	glfwSwapBuffers(window);
	glfwPollEvents();
}
int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow *window = glfwCreateWindow(scr_w, scr_h, "Reaprendiendo", NULL, NULL);
	check_error(window == NULL, "Failed to create GLFW window");

	glfwMakeContextCurrent(window);

	check_error(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress), "Failed To initialize GLAD");

	glViewport(0, 0, scr_w, scr_h);

	glfwSetFramebufferSizeCallback(window, [](GLFWwindow *window, int width, int height) 
	{ 
		glViewport(0, 0, width, height);
	});

	glEnable(GL_DEPTH_TEST);

	b::shader mi_shader("src/shaders/vertex.glsl", "src/shaders/fragment.glsl");
	mi_shader.use();

	while (!glfwWindowShouldClose(window)) 
	{
		float current_frame = static_cast<float>(glfwGetTime());
		delta_time = current_frame - last_frame;
		last_frame = current_frame;
		process_input(window);
		clear();

		mi_shader.use();

		display(window);
	}

	glfwTerminate();
	return 0;
}
