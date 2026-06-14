#shader vertex

#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

uniform mat4 u_MVP;

out vec3 fragColor;

void main() {

	gl_Position = u_MVP * vec4(aPos, 1.0f);

	fragColor = aColor;

}

#shader fragment

#version 330 core

out vec4 aColor;

in vec3 fragColor;

void main() {
	
	aColor = vec4(fragColor, 1.0f);

}