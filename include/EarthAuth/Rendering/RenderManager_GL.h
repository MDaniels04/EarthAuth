//
// Created by Morga on 24/11/2026.
//

#ifndef BSDCOUNTER_TXT_RENDERMANAGER_GL_H
#define BSDCOUNTER_TXT_RENDERMANAGER_GL_H


#include "EarthAuth/Rendering/RenderManager_Base.h"

#include <glm/glm.hpp>

namespace LabRat {

    /*Forward decl of shader manager class*/
    class ShaderManager_GL;

    /*Forward decl of SVO node struct*/
    struct FSVO_Node;

    /*
     * OpenGL implementation of our render manager. In this current implementation, is quite barebones (i.e.: just draws some voxels).
     * Iterations later can be made to optimise for our SVO / DAG (Im not typing the full acronym for the transform aware layout)
     *
     * The renderer and shader manager in current states are extensions of the game engine work I did previously, TODO make better...
     */
    class RenderManager_GL : public RenderManager_Base
    {

    public:

        RenderManager_GL();

        ~RenderManager_GL();

        /*Initialise GL specific renderer functionality*/
        virtual auto InitialiseRenderer() -> bool override;

        /*GL Specific Override of renderer update*/
        virtual auto UpdateRenderer(const float DeltaTime) -> bool override;

        /*Toogle wireframe rendering mode, ebugging purposes*/
        auto ToggleWireframe() -> void;

    private:

        /*Shader Storage Buffer Object*/
        // unsigned int m_SSBO;
        // //TODO Further research itno SSBOs
        // /*Vertex Attribute Object*/
        // unsigned int m_VAO;

        /*Shader manager for our renderer. Handles initialisation, compilation and other shader related gubbins*/
        std::unique_ptr<ShaderManager_GL> m_ShaderManager;

        /*VERTEX BUFFER OBJECT - TEMP TEMP TEMP - WE JUST WANT A CUBE MAN*/
        unsigned int m_VBO;

        /*VERTEX ATTRIBUTE OBJECT*/
        unsigned int m_VAO;

        /*INDEX BUFFER OBJECT*/
        unsigned int m_IBO;

        /*Calcualte our matricies that are needed once a frame - proj and view*/
        auto CalculateRenderMatricies() -> void;

        /*calculate the individual world matrix for a given vox coord*/
        auto CalculateWorldMatrix(int* WorldCoords) -> void;

        /*Render our SVO - start the DFS algorithm*/
        auto RenderSVO() -> void;

        /*Recursive depth first search algorithm that checks if a subtree is valid and within frustum before rendering children
         * Depth Count used for calculating the size of the cube we are concerned with
         */
        auto DFSNodes(FSVO_Node* Node, int DepthCount) -> void;

        /*Render a specific cube, once found in our DFS algo
         * TODO is this passable? We may want to push this to a buffer then send later?
         */
        auto RenderVoxel(int* Coord, int Value) -> void;


        glm::mat4 m_MatWorld;
        glm::mat4 m_MatView;
        glm::mat4 m_MatProjection;

        /*Everything we render will be cubes - so we can just define the verticies here and reuse!*/

        //Constexpr cube def - TEMP FOR OUR NAIVE IMPLEMENTATION

        //Thank you to: https://en.wikibooks.org/wiki/OpenGL_Programming/Modern_OpenGL_Tutorial_05

        static constexpr float  m_CubeVerts[] =
        {

         // front
         -0.5, -0.5,  0.5,
          0.5, -0.5,  0.5,
          0.5,  0.5,  0.5,
         -0.5,  0.5,  0.5,
         // back
         -0.5, -0.5, -0.5,
          0.5, -0.5, -0.5,
          0.5,  0.5, -0.5,
         -0.5,  0.5, -0.5
        };


        static constexpr unsigned short m_CubeIndices[] =
        {
            // front
            0, 1, 2,
            2, 3, 0,
            // right
            1, 5, 6,
            6, 2, 1,
            // back
            7, 6, 5,
            5, 4, 7,
            // left
            4, 0, 3,
            3, 7, 4,
            // bottom
            4, 5, 1,
            1, 0, 4,
            // top
            3, 2, 6,
            6, 7, 3
        };

        /*Wireframe toggle*/
        bool m_bWireframe;

    };
}
#endif //BSDCOUNTER_TXT_RENDERMANAGER_GL_H
