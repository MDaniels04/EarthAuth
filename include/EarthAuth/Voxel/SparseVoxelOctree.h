
#ifndef BSDCOUNTER_TXT_SPARSEVOXELOCTREE_H
#define BSDCOUNTER_TXT_SPARSEVOXELOCTREE_H

#pragma once

#include <pch.h>
#include "glm/glm.hpp"

namespace LabRat
{
    /*The nodes that our sparse voxel octree are constructed of - they denote, either a */
    struct FSVO_Node
    {
    public:

        FSVO_Node()
        {
            /*Initialise our children list as all null*/
            for (int i = 0; i < 8; ++i)
                m_Children[i] = nullptr;

            m_Value = 0;
        }


        /*
        *Array of children to this node in the Sparse Voxel Octree
        * nullptr / NULL depicts that this "branch" (and all subsequent) are empty
        */
        FSVO_Node* m_Children[8];

        /*Value at the leaf - i.e.: what voxel - TODO see  below*/
        __int8 m_Value;

        /*TODO NAIVE IMPLEMENTATION - FOR NOW we just store this coord here for use in the renderer, we will later replace with a more elegant less memory wasteful method*/
        int* m_Coord;

        /*Index used for calculating coord - TODO COORD AND INDEX BOTH PRESENT TO TEST IF THE CONVERSION BACK WORKS*/
        int m_Index;

    };

    /*Our leaf nodes - (1 depth up from normal - a 8 long array of ints, describing one "oct" of voxels*/
//     struct FSVO_Node_Leaf : public FSVO_Node
//     {
//     public:
//         FSVO_Node_Leaf() : FSVO_Node()
//         {
//             for (int i = 0; i < 8; ++i)
//                 m_Voxels[i] = 0;
//         }
//
//         /*What voxels are down at this level:
//
//          * the rest will be decided later
//          * TODO is there enough resoloution in that? EROSION ALGO NEEDS A LOOK
//          */
//         /*ALSO TODO WE ARE A LITTLE BIT WASTEFUL HERE; NORMALLY THE ABILITY TO LEAVE EMPTY AS OPPOSED TO '0' SAVES MEM
//          * Only will affect at the lowest level (i.e.: not like we have whole 8ths being made that dont need it)...
//          */
//         __int8 m_Voxels[8];
//
//     };


    /*THE SPARSE VOXEL OCTREE - is our data structure that we will use to represent terrain for the feasibility demonstration.
     * It is a hierachical DS - a tree with branching factor of 8. Null nodes represent an abscence of that point and all child points
     *
     *
     *Further work on this will convert this to a slightly more efficient data structure - a directed acyclic graph
     *The really, really cool thing about those is a lot of implementations I have found in academic papers
     *take an SVO as a starting point - so this starting point shall remain consistent.
     */
    class  SparseVoxelOctree
    {
    public:

        /*Default constructor and destructors*/
        SparseVoxelOctree();
        ~SparseVoxelOctree();

        /*Create an SVO from an input grid*/
        auto CreateSVOFromInputGrid(double** InputGrid) -> bool;

        /*The root node of our SVO - where everything peels off from*/
        FSVO_Node* m_SVORootNode;
        
    protected:


        /*
         *Current dimension of the "grid" this SVO describes - this is euclidean distance from the centre - i.e.: the largest single axis direction
         * we can be in before we need to grow the octree to describe a greater area
         */
        int m_GridDimension;

        /*How deep is the octree?*/
        int m_OctreeDepth;

        /*Calculate if a given point coord lies currently within the bounds of our SVO*/
        auto IsPointInBounds(const int x, const int y, const int z) -> bool;

        /*Helper function, a more efficient method of bounds check than "max(abs(x),abs(y),abs(z))>d"*/
        auto SVOAbs(const int n) -> int;

        /*Reset the octree - ensuring the dimension is at 0, and safely deleting all the nodes*/
        auto ClearSVO(FSVO_Node* Node) -> void;

        /*We are trying to add a voxel / node that is out of bounds - grow the tree.*/
        auto GrowSVO(FSVO_Node* RootNode) -> bool;

        // auto Interleave3(uint32_t x, uint32_t y, uint32_t z) -> uint64_t;
        //
        // auto Interleave_two0(uint32_t in) -> uint64_t;

        /*Insert a voxel value at the given index, creating nodes if necessary for them to exist*/
        auto Insert(size_t ind, float val, int* Coord) -> void;


        /*Calculate index from UNSIGNED input coordinates*/
        auto CalculateIndexFromCoordinate(unsigned int X, unsigned int Y, unsigned int Z) -> unsigned int;

        auto CalculateCoordFromIndex(unsigned int Index) -> glm::vec3;

        // uint64_t ileave3(uint32_t x, uint32_t y, uint32_t z);
        //
        // uint64_t ileave_two0(uint32_t input);

        //TODO do we need the reverse (i.e.: coord from index?)
    };
}


#endif //BSDCOUNTER_TXT_SPARSEVOXELOCTREE_H
