// GLProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Polygon.cpp"

using namespace glm;

int width = 800;
int height = 600;

vec3 cameraPos = vec3(0.0f, 0.0f, 4.0f);
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow *window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 0.01f; 
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		cameraPos -= cross(cameraFront,normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		cameraPos += cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, 1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, -1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}

	if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(1.0f, 0.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 0.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
	if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(-1.0f, 0.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 0.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
}


int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(width, height, "Lecture 3", NULL, NULL);
	glfwMakeContextCurrent(window);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	glEnable(GL_DEPTH_TEST);

	Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");

	//std::vector<vec3> vertices0 = {};
	//vertices0.push_back(vec3(0.01f, -3.0f, 0.0f));
	//vertices0.push_back(vec3(-0.01f, -3.0f, 0.0f));
	//vertices0.push_back(vec3(-0.01f, 3.0f, 0.0f));
	//vertices0.push_back(vec3(0.01f, 3.0f, 0.0f));
	//Polygon axis = Polygon(vertices0, vec3(0.0f, 0.0f, 0.0f));

	//std::vector<vec3> vertices1 = {};
	//vertices1.push_back(vec3(0.5f, -0.5f, 0.0f));
	//vertices1.push_back(vec3(-0.5f, -0.5f, 0.0f));
	//vertices1.push_back(vec3(0.0f, 0.366f, -0.5f));
	//Polygon Polygon1 = Polygon(vertices1, vec3(1.0f, 0.0f, 0.0f));

	//std::vector<vec3> vertices2 = {};
	//vertices2.push_back(vec3(0.5f, -0.5f, 0.0f));
	//vertices2.push_back(vec3(-0.5f, -0.5f, 0.0f));
	//vertices2.push_back(vec3(0.0f, 0.366f, 0.5f));
	//Polygon Polygon2 = Polygon(vertices2, vec3(0.0f, 1.0f, 0.0f));

	//std::vector<vec3> vertices3 = {};
	//vertices3.push_back(vec3(0.0f, 0.366f, -0.5f));
	//vertices3.push_back(vec3(0.0f, 0.366f, 0.5f));
	//vertices3.push_back(vec3(0.5f, -0.5f, 0.0f));
	//Polygon Polygon3 = Polygon(vertices3, vec3(0.0f, 0.0f, 1.0f));

	//std::vector<vec3> vertices4 = {};
	//vertices4.push_back(vec3(0.0f, 0.366f, -0.5f));
	//vertices4.push_back(vec3(0.0f, 0.366f, 0.5f));
	//vertices4.push_back(vec3(-0.5f, -0.5f, 0.0f));
	//Polygon Polygon4 = Polygon(vertices4, vec3(1.0f, 1.0f, 0.0f));


	//the clock's shape

	
		//faces
	std::vector<vec3> verticesFront = {};
	verticesFront.push_back(vec3(-1.0f, 1.0f, 0.0f)); //upper left
	verticesFront.push_back(vec3(-0.5f, -1.0f, 0.0f)); //down left
	verticesFront.push_back(vec3(0.5f, -1.0f, 0.0f)); //down right
	verticesFront.push_back(vec3(1.0f, 1.0f, 0.0f)); //upper right
	Polygon polygonFront = Polygon(verticesFront, vec3(0.545f, 0.271f, 0.075f));

	glm::mat4 model1 = glm::mat4(1.0f);
	model1 = glm::translate(model1, glm::vec3(0.0f, 0.0f, -0.75f));
	Polygon polygonBack = polygonFront;
	polygonBack.transformation(model1);

		//sides
	std::vector<vec3> verticesSide = {};
	verticesSide.push_back(vec3(1.0f, 1.0f, 0.0f)); //upper left
	verticesSide.push_back(vec3(0.5f, -1.0f, 0.0f)); //down left
	verticesSide.push_back(vec3(0.5f, -1.0f, -0.75f)); //down right
	verticesSide.push_back(vec3(1.0f, 1.0f, -0.75f)); //upper right
	Polygon polygonRightSide = Polygon(verticesSide, vec3(0.445f, 0.171f, 0.035f));

   
	glm::mat4 model2 = glm::mat4(1.0f);
	model2 = glm::scale(model2, glm::vec3(-1.0f, 1.0f, 1.0f));
	Polygon polygonLeftSide = polygonRightSide;
	polygonLeftSide.transformation(model2);


	//roof and floor
		//roof
	std::vector<vec3> verticesRoof = {};
	verticesRoof.push_back(vec3(-1.0f, 1.0f, -0.75f)); //upper left
	verticesRoof.push_back(vec3(-1.0f, 1.0f, 0.0f)); //down left
	verticesRoof.push_back(vec3(1.0f, 1.0f, -0.0f)); //down right
	verticesRoof.push_back(vec3(1.0f, 1.0f, -0.75f)); //upper right
	Polygon polygonRoof = Polygon(verticesRoof, vec3(0.545f, 0.271f, 0.075f));

		//floor
	std::vector<vec3> verticesFloor = {};
	verticesFloor.push_back(vec3(-0.5f, -1.0f, -0.75f)); //upper left
	verticesFloor.push_back(vec3(-0.5f, -1.0f, 0.0f)); //down left
	verticesFloor.push_back(vec3(0.5f, -1.0f, -0.0f)); //down right
	verticesFloor.push_back(vec3(0.5f, -1.0f, -0.75f)); //upper right
	Polygon polygonFloor = Polygon(verticesFloor, vec3(0.545f, 0.271f, 0.075f));


	//clock shape

	int clockPoints = 32;
	
	std::vector<vec3> verticesClock = {};
	
	for (int i = 0;i < clockPoints;i++) {
		float theta = i * 3.14 / (clockPoints / 2);
		verticesClock.push_back(vec3(0.65*cos(theta),0.65*sin(theta) + 0.2f,0.05f));
	}

	Polygon polygonClock = Polygon(verticesClock,vec3(1.0f,1.0f,1.0f));

	//clock hands

		//minutes
	std::vector<vec3> verticesMinuteHand = {};

	verticesMinuteHand.push_back(vec3(-0.02f,0.2f+0.55f, 0.055)); //up left
	verticesMinuteHand.push_back(vec3(-0.02f,0.2f,0.055)); //down left
	verticesMinuteHand.push_back(vec3(0.02f, 0.2f, 0.055)); //down right
	verticesMinuteHand.push_back(vec3(0.02f, 0.2f+0.55f, 0.055)); //up right

	Polygon polygonMinuteHand = Polygon(verticesMinuteHand, vec3(0.0f, 0.0f, 0.0f));


	//hours

	std::vector<vec3> verticesHourHand = {};

	verticesHourHand.push_back(vec3(-0.025f, 0.2f + 0.27f, 0.055)); //up left
	verticesHourHand.push_back(vec3(-0.025f, 0.2f, 0.055)); //down left
	verticesHourHand.push_back(vec3(0.025f, 0.2f, 0.055)); //down right
	verticesHourHand.push_back(vec3(0.025f, 0.2f + 0.27f, 0.055)); //up right

	Polygon polygonHourHand = Polygon(verticesHourHand, vec3(0.0f, 0.0f, 0.0f));

	//seconds

	std::vector<vec3> verticesSecondsHand = {};

	verticesSecondsHand.push_back(vec3(-0.01f, 0.2f + 0.6f, 0.055)); //up left
	verticesSecondsHand.push_back(vec3(-0.01f, 0.2f, 0.055)); //down left
	verticesSecondsHand.push_back(vec3(0.01f, 0.2f, 0.055)); //down right
	verticesSecondsHand.push_back(vec3(0.01f, 0.2f + 0.6f, 0.055)); //up right

	Polygon polygonSecondsHand = Polygon(verticesSecondsHand, vec3(0.0f, 0.0f, 0.0f));

	//clock dancer shape

	std::vector<vec3> verticesDancer = {};

	verticesDancer.push_back(vec3(-0.1f, -0.75f, -0.3f));//top left
	verticesDancer.push_back(vec3(-0.1f, -1.75f, -0.3f));//down left
	verticesDancer.push_back(vec3(0.1f, -1.75f, -0.3f)); //down right
	verticesDancer.push_back(vec3(0.1f,-0.75f,-0.3f)); //top right
	Polygon polygonDancer = Polygon(verticesDancer, vec3(0.831f, 0.686f, 0.216f));


	
	std::vector<vec3> verticesDancerCircle = {};

	int dancerCirclePoints = 32;
	for (int i = 0;i < dancerCirclePoints;i++) {
		float theta = i * 3.14 / (dancerCirclePoints / 2);
		verticesDancerCircle.push_back(vec3(0.25 * cos(theta), 0.25 * sin(theta) - 1.75f, 0.25 * 0.05f - 0.3f));

	}

	Polygon polygonDancerCircle = Polygon(verticesDancerCircle, vec3(0.831f, 0.686f, 0.216f));


	ourShader.use();
	
	mat4 projection = mat4(1.0f);
	projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
	//projection = ortho(-(float)width, (float)width, -(float)height, (float)height, 0.01f, 100.0f);;
	ourShader.setMat4("projection", projection);

	while (!glfwWindowShouldClose(window))
	{
		processInput(window);

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		mat4 view = mat4(1.0f);
		view = translate(view, vec3(0.0f, 0.0f, -4.0f));
		view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		ourShader.setMat4("view", view);
		
		mat4 transformation = mat4(1.0f);
		//transformation = translate(transformation, vec3(-0.5f, -0.5f, 0.0f));
		//axis.transformation(transformation);
		//axis.draw(ourShader);
		transformation = rotate(transformation, (float)glfwGetTime(), vec3(0.0f, 1.0f, 0.0f));
		transformation = translate(transformation, vec3(0.5f, 0.5f, 0.0f));
		//Polygon1.transformation(transformation);
	/*	Polygon1.draw(ourShader);

		Polygon2.transformation(transformation);
		Polygon2.draw(ourShader);

		Polygon3.transformation(transformation);
		Polygon3.draw(ourShader);

		Polygon4.transformation(transformation);
		Polygon4.draw(ourShader);*/

		//dancer rotations
		mat4 dancerTransformation = mat4(1.0f);

		float dancerAngle = cos(glfwGetTime()*1.5) * 3.14 / 4;

		dancerTransformation = translate(dancerTransformation, vec3(0.0f, -1.0f, 0.0f));
		dancerTransformation = rotate(dancerTransformation, dancerAngle, vec3(0.0, 0.0f, 1.0f));
		dancerTransformation = translate(dancerTransformation, vec3(0.0f, 1.0f, 0.0f));

		//clock hands rotations:
		mat4 clockSecondsTransformation = mat4(1.0f);

		float clockSpeed = 20.0;

		clockSecondsTransformation = translate(clockSecondsTransformation, vec3(0.0f, 0.2f, 0.0f));
		clockSecondsTransformation = rotate(clockSecondsTransformation, (float)glfwGetTime() * clockSpeed, vec3(0.0f, 0.0f, -1.0f));
		clockSecondsTransformation = translate(clockSecondsTransformation, vec3(0.0f, -0.2f, 0.0f));


		mat4 clockMinutesTransformation = mat4(1.0f);

		clockMinutesTransformation = translate(clockMinutesTransformation, vec3(0.0f, 0.2f, 0.0f));
		clockMinutesTransformation = rotate(clockMinutesTransformation, (float)glfwGetTime() * clockSpeed/60, vec3(0.0f, 0.0f, -1.0f));
		clockMinutesTransformation = translate(clockMinutesTransformation, vec3(0.0f, -0.2f, 0.0f));

		mat4 clockHourTransformation = mat4(1.0f);

		clockHourTransformation = translate(clockHourTransformation, vec3(0.0f, 0.2f, 0.0f));
		clockHourTransformation = rotate(clockHourTransformation, (float)glfwGetTime() * clockSpeed/360, vec3(0.0f, 0.0f, -1.0f));
		clockHourTransformation = translate(clockHourTransformation, vec3(0.0f, -0.2f, 0.0f));


		polygonFront.draw(ourShader);

		polygonBack.draw(ourShader);

		polygonRightSide.draw(ourShader);
		polygonLeftSide.draw(ourShader);

		polygonRoof.draw(ourShader);
		polygonFloor.draw(ourShader);

		polygonClock.draw(ourShader);

		polygonMinuteHand.draw(ourShader);
		polygonMinuteHand.transformation(clockMinutesTransformation);


		polygonHourHand.draw(ourShader);
		polygonHourHand.transformation(clockHourTransformation);

		polygonSecondsHand.draw(ourShader);
		polygonSecondsHand.transformation(clockSecondsTransformation);

		polygonDancer.draw(ourShader);
		polygonDancerCircle.draw(ourShader);


		polygonDancer.transformation(dancerTransformation);
		polygonDancerCircle.transformation(dancerTransformation);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}