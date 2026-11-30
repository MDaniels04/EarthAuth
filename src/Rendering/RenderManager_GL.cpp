#include "EarthAuth/Rendering/RenderManager_GL.h"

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
        glDeleteVertexArrays(1, &m_VAO);
        glDeleteBuffers(1, &m_VBO);
        glDeleteBuffers(1, &m_IBO);
    }

    auto RenderManager_GL::InitialiseRenderer() -> bool
    {
        /*
         * Ensure GLAD is set up as intended...
         */
        const int GladVersion = gladLoadGL(glfwGetProcAddress);
        if (GladVersion == 0)
        {
            Utils::Debug::PrintDebugText("Error: GLAD initialised incorrectly", Utils::EDMT_Error);
            return false;
        }

        /*
         * CREATE OUR SHADER MANAGER (for the main program), AND COMPILE AND LINK SHADERS
         */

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

        //glLoadIdentity();

        //Gen VAO and VBO
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);

        //Bind  VAO
        glBindVertexArray(m_VAO);

        //Bind VBO, fill with data
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(m_CubeVerts), m_CubeVerts, GL_STATIC_DRAW);

        //Generate, bind and fill our IBO with data
        glGenBuffers(1, &m_IBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(m_CubeIndices), m_CubeIndices, GL_STATIC_DRAW);

        //POSITION (model space)
        glVertexAttribPointer(
           0,                                                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
           3,                                                  // size
           GL_FLOAT,                                           // type
           GL_FALSE,                                           // normalized?
           0,                                                  // stride
           (void*)0                                            // array buffer offset
        );
        glEnableVertexAttribArray(0);

        //Enable all the GL settings we want to have for our program...
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        glEnable(GL_CULL_FACE);
        glMatrixMode(GL_PROJECTION);

        //Use our shader programs - for the now, that is just gonna be this program
        //FOR NOW the renderer suppourts the one shader program...
        glUseProgram(m_ShaderManager->GetProgramNum());

        return true;
    }

    auto RenderManager_GL::RenderSVO() -> void
    {
        DFSNodes(TerrainManager::m_SVO->m_SVORootNode, 0);
    }

    auto RenderManager_GL::DFSNodes(FSVO_Node* Node, int DepthCount) -> void
    {
        //Cube size will be: Whole World Size / (Depth Count * 8)

        if (Node == nullptr)
            return;

        int Size = TerrainManager::m_WorldSize;
        if (DepthCount > 0)
            Size /= DepthCount * 8;

        //OR, if this node is outside of our cameras frustrum we also don't want to render
        //Frustrum culling, yipee!

        //TODO Temp hotfix
        //const glm::vec3 CoordVec = glm::vec3(Node->m_Coord[0], Node->m_Coord[1], Node->m_Coord[2]);

        // if (!Camera::bCubeInFrustum(CoordVec, Size))
        //     return;

        //If this is a leaf, we want to render this cube TODO NAIVE
        //Else, we want to go deeper (untill we hit a nullptr, indicating that all below area is empty)

        if (Node->m_Value > 0)
            RenderVoxel(Node->m_Coord, Node->m_Value);

        for (FSVO_Node* i : Node->m_Children)
            if (i)
                DFSNodes(i, ++DepthCount);

    }
    auto RenderManager_GL::RenderVoxel(int* Coord, int Value) -> void
    {
        CalculateWorldMatrix(Coord);
        m_ShaderManager->SetShaderParams(m_MatWorld, Value);

        int size;
        glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
        glDrawElements(GL_TRIANGLES, size/sizeof(GLushort), GL_UNSIGNED_SHORT, 0);
    }

    auto RenderManager_GL::UpdateRenderer(const float DeltaTime) -> bool
    {
        //Clear the old window stuff...
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //Update shader things that need to take place once a frame
        CalculateRenderMatricies();
        m_ShaderManager->SetShaderParams_Frame(m_MatView, m_MatProjection);
        glBindVertexArray(m_VAO);

        RenderSVO();



        return true;
    }

    auto RenderManager_GL::CalculateWorldMatrix(int* Coord)-> void
    {
        const glm::vec3 WorldCoordsVec4 = {Coord[0], Coord[1], Coord[2]};

        //TEMP IDENTITY MATRIX FOR WORLD
        m_MatWorld = glm::translate(glm::mat4(1.f), WorldCoordsVec4);;
    }

    auto RenderManager_GL::CalculateRenderMatricies()-> void
    {
        //TODO encapsulate this hack

        m_MatView = glm::lookAt(
                    WindowManager_GLFW::m_MainCamera->GetCameraPosition(),
                    WindowManager_GLFW::m_MainCamera->GetCameraForwardVector() + WindowManager_GLFW::m_MainCamera->GetCameraPosition(),
                    WindowManager_GLFW::m_MainCamera->GetCameraUpVector()
            );

                            //TEMPORARILY hard coded projection matrix
        m_MatProjection = glm::perspective(glm::radians(
     WindowManager_GLFW::m_MainCamera->GetFOV()),
            WindowManager_GLFW::m_MainCamera->GetAspectRatio(),
            WindowManager_GLFW::m_MainCamera->GetNearClip(),
            WindowManager_GLFW::m_MainCamera->GetFarClip());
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
        {
            Mode = GL_FILL;
            m_bWireframe = false;
        }

        glPolygonMode(GL_FRONT_AND_BACK, Mode);
    }
}