#include "EarthAuth/Renderer/RenderManager_GL.h"

///Includes for GL specific functionality
#include "glad/gl.h"
#include <glfw/glfw3.h>
#include "EarthAuth/Shaders/ShaderManager_GL.h"

#include "EarthAuth/WindowManager/WindowManager_GLFW.h"

#include "EarthAuth/Voxel/Voxel.h"
#include "EarthAuth/Terrain/Terrainmanager.h"

namespace LabRat
{

    RenderManager_GL::RenderManager_GL() : RenderManager_Base::RenderManager_Base(), m_ShaderManager(nullptr), m_bWireframe(false)
    {

    }


    RenderManager_GL::~RenderManager_GL()
    {

    }

    auto RenderManager_GL::InitialiseRenderer() -> bool
    {


        const int GladVersion = gladLoadGL(glfwGetProcAddress);
        if (GladVersion == 0)
        {
            Utils::Debug::PrintDebugText("Error: GLAD initialised incorrectly", Utils::EDMT_Error);
            return false;
        }

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        glEnable(GL_CULL_FACE);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();


        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        //Create and bind our Vertex Attribute Object
        glGenVertexArrays(1, &m_VAO);
        glBindVertexArray(m_VAO);
        //Enable our VAO
        glEnableVertexAttribArray(m_VAO);

        //Create our shader manager - it will be of type shader manager gl.

        m_ShaderManager = std::unique_ptr<ShaderManager_GL>(new ShaderManager_GL());

        if (!m_ShaderManager)
        {
            Utils::Debug::PrintDebugText("Shader manager not created", Utils::EDebugMessageType::EDMT_Error);
            return false;
        }

        //Initialise the shaders
        m_ShaderManager->InitShader("resources/shaders/GLSL/BlockVSH.vert", GL_VERTEX_SHADER);
        m_ShaderManager->InitShader("resources/shaders/GLSL/BlockFSH.frag", GL_FRAGMENT_SHADER);

        m_ShaderManager->LinkShaderProgram();

        //Generate our vbo and bind to it
        glGenBuffers(1, &m_VBO);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        //We will only be generating cubes, so the buffer data is always gonna be this (FOR NOW ATLEAST)
        glBufferData(GL_ARRAY_BUFFER, sizeof(m_CubeVerts), m_CubeVerts, GL_STATIC_DRAW);


        glGenBuffers(1, &m_IBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(m_CubeIndices), m_CubeIndices, GL_STATIC_DRAW);

        return true;
    }

    auto RenderManager_GL::RenderSVO() -> void
    {
        DFSNodes(TerrainManager::m_SVO->m_SVORootNode);
    }

    auto RenderManager_GL::DFSNodes(FSVO_Node* Node) -> void
    {
        if (Node == nullptr)
            return;

        //If this is a leaf, we want to render this cube TODO NAIVE
        //Else, we want to go deeper (untill we hit a nullptr, indicating that all below area is empty)

        if (Node->m_Value > 0)
            RenderVoxel(Node->m_Coord, Node->m_Value);

        for (FSVO_Node* i : Node->m_Children)
            if (i)
                DFSNodes(i);

    }
    auto RenderManager_GL::RenderVoxel(int* Coord, int Value) -> void
    {
        //Set position in GPU (based on coordinate)
        //Set value in GPU (based on coordinate)

        //send off cube data to GPU;
        //TODO a way to skip this if we haven't moved...
        CalculateRenderMatricies(Coord);
        m_ShaderManager->SetShaderParams(m_MatWorld, m_MatView, m_MatProjection);;
        int size;
        glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
        glDrawElements(GL_TRIANGLES, size/sizeof(GLushort), GL_UNSIGNED_SHORT, 0);
    }

    auto RenderManager_GL::UpdateRenderer(const float DeltaTime) -> bool
    {
        //Clear the old window stuff...
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        //Use our shader programs - for the now, that is just gonna be this program
        glUseProgram(m_ShaderManager->GetProgramNum());

        //Calculate the matricies we need for this frame

        //FOR ALL OUR CUBES WE NEED TO RENDER:
        //SET THESE SHADER PARAMS

        //Render our SVO

        //Pass our shaders their info




        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);

        /*ALL OF THE MESHES WE NEED TO RENDER WILL GO IN HERE, BUT FOR NOW JUST A CUBE*/
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
           0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
           3,                  // size
           GL_FLOAT,           // type
           GL_FALSE,           // normalized?
           0,                  // stride
           (void*)0            // array buffer offset
        );

        RenderSVO();

        //This draws a cube every time: we just need to offset this by the position computed from the index when DFSing

        glDisableVertexAttribArray(m_VAO);

        return true;
    }

    void RenderManager_GL::CalculateRenderMatricies(int* WorldCoords)
    {

        const glm::vec3 WorldCoordsVec4 = {WorldCoords[0], WorldCoords[1], WorldCoords[2]};

        //TEMP IDENTITY MATRIX FOR WORLD
        m_MatWorld = glm::translate(glm::mat4(1.f), WorldCoordsVec4);;

        m_MatView = glm::lookAt(
                    WindowManager_GLFW::GetViewPosition(),
                    WindowManager_GLFW::GetViewDirection() + WindowManager_GLFW::GetViewPosition(),
                    WindowManager_GLFW::GetViewUp()
            );

                            //TEMPORARILY hard coded projection matrix
        m_MatProjection = glm::perspective(glm::radians(45.f), 4.f/3.f, 0.1f, 100.f);
    }


    auto RenderManager_GL::ToggleWireframe() -> void
    {
        GLuint Mode;
        if (!m_bWireframe)
        {
            Mode = GL_LINE;
            m_bWireframe = true;
        }
        else
            Mode = GL_FILL;

        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
}