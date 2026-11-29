//Basic "Block" vertex shader

#version 410 core


//Input

//In vertex position (-1.f - 1.f)
layout(location = 0) in vec3 InPosition;
layout(location = 1) in int InType; //The "type" of this voxel - on the shaders end FOR NOW, this will simply dictate the colour.

/**
*In this temp implementation,
* 0 - AIR (but it should never get to this stage...)
* 1 - WATER (the sea - we will just colour this blue for the time being)
* 2 - STONE (our generic stand in for some "stone" material - the values will be expanded in later implementations, and for the CPU this will describe eroding characteristics
*/

//layout(location = 1) in vec2 InUV;


//Output
//out vec4 OutColour;
//out vec2 OutUV;

out int OutType; //Pass it over to the fragment shader to change the colour as needed...

//Uniform
uniform mat4 MatWorld;
uniform mat4 MatView;
uniform mat4 MatProj;

void main()
{
    gl_Position = MatProj * MatView * MatWorld * vec4(InPosition, 1.f);

    OutType = InType;

}