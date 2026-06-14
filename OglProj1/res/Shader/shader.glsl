#shader vertex

#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 atexCoords;
layout(location = 2) in float atexID;

uniform mat4 u_MVP;

out vec2 texCoords;

out float texID;

void main() {

	gl_Position = u_MVP * vec4(aPos, 1.0f);

	texCoords = atexCoords;

	texID = atexID;

}

#shader fragment

#version 330 core

out vec4 aColor;

uniform sampler2D u_dirtTex;
uniform sampler2D u_stoneTex;
uniform sampler2D u_grassTex;

in vec2 texCoords;

in float texID;

void main() {

	int iTexID = int(texID + 0.5f);

	vec4 finalColor = vec4(1.0f);
	
	switch(iTexID) {

		case 0: finalColor = texture(u_dirtTex, texCoords); break;
		case 1: finalColor = texture(u_stoneTex, texCoords); break;
		case 2: finalColor = texture(u_grassTex, texCoords); break;
		//case 3: finalColor = texture(textures[3], texCoords); break;
		//case 4: finalColor = texture(textures[4], texCoords); break;
		//case 5: finalColor = texture(textures[5], texCoords); break;
		//case 6: finalColor = texture(textures[6], texCoords); break;
		//case 7: finalColor = texture(textures[7], texCoords); break;
		//case 8: finalColor = texture(textures[8], texCoords); break;
		//case 9: finalColor = texture(textures[9], texCoords); break;
		//case 10: finalColor = texture(textures[10], texCoords); break;
		//case 11: finalColor = texture(textures[11], texCoords); break;
		//case 12: finalColor = texture(textures[12], texCoords); break;
		//case 13: finalColor = texture(textures[13], texCoords); break;
		//case 14: finalColor = texture(textures[14], texCoords); break;
		//case 15: finalColor = texture(textures[15], texCoords); break;
		default: finalColor = vec4(1.0f, 0.0f, 1.0f, 1.0f);

	}

	aColor = finalColor;

}