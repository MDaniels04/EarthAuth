//Basic block fragment shader
#version 410 core


//Input
//in int Type;

//Output
out vec4 FragColour;

void main()
{
//    switch (Type)
//    {
//    case 1:
//        FragColour = vec4(0.f,0.f,1.f,1.f);
//        break;
//
//    //i.e.: error - purple to hammer home somethings ary
//    default:
//        FragColour = vec4(0.00413f, 0.f, 1.f,1.f);
//    }

    FragColour = vec4(1.f,0.f,0.f,1.f);
}