//Basic "Block" vertex shader

#version 410 core

//Input

//In vertex position (-1.f - 1.f)
layout(location = 0) in vec3 InPosition;

//Our world matrix - describes scale, translation and rotation of the model (not in that order)
//layout(location = 1) in mat4 MatWorld;

//layout(location = 2) in int Type;

//layout(location = 1) in vec2 InUV;


//Output
//out vec4 OutColour;
//out vec2 OutUV;

//out int OutType; //Pass it over to the fragment shader to change the colour as needed...

//Uniform

//So, as I understand a bit more about OpenGL, the MatWorld shouldn't be uniform as it needs to change in the same shader call?
//InPosition I BELIEVE needs to be in range -1.f to 1.f

//uniform MatBlock
//{
//    uniform mat4 MatView;
//    uniform mat4 MatProj;
//} Matricies;

uniform mat4 MatWorld;
uniform mat4 MatView;
uniform mat4 MatProj;

//Uniform describing type of voxel:
uniform int VType;
/**
*In this temp implementation,
* 0 - AIR (but it should never get to this stage...)
* 1 - WATER (the sea - we will just colour this blue for the time being)
* 2 - STONE (our generic stand in for some "stone" material - the values will be expanded in later implementations, and for the CPU this will describe eroding characteristics
*/

flat out int Type;

void main()
{
    gl_Position = MatProj * MatView * MatWorld * vec4(InPosition, 1.f);

    //Copy value of uniform, TODO this feels a bit iffy
    int Test = VType;

    Type = Test;
}