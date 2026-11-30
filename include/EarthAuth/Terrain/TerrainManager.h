
#ifndef EARTH_AUTH_TXT_TERRAINMANAGER_H
#define EARTH_AUTH_TXT_TERRAINMANAGER_H

#pragma once

#include <pch.h>

#include "EarthAuth/Voxel/SparseVoxelOctree.h"


namespace LabRat
{


    /**
     *Our terrain manager is responsible for all the functionality we need for the actual terrain the tool needs.
     *
     *It is composed of a  class for handling the terrain representation (for the FD an SVO, for later a DAG(?)),
     *a class for erosion steps
     *
     *And has built in functionality for generating that initial step of terrain,
     */
    class TerrainManager
    {
    public:

        /*Default constructor*/
        TerrainManager();

        /*Default destructor*/
        ~TerrainManager();

        /** Based on parameters passed in, generate terrain from Perlin Noise, and create our SVO...
         *
         * seed -> the seed plugged into the Perlin Noise generator - if blank, we will get one based on time
         */
        auto GenerateTerrainFromParameters(const unsigned int Seed = -1u, const unsigned __int8 NoiseOctaves = 6) -> bool;

        /*The data structure that we are representing our terrain in...*/
        static inline std::unique_ptr<SparseVoxelOctree> m_SVO = nullptr;

    private:

        /*The size of the grid we are using - must be  a cube*/
        static inline unsigned __int16 m_GridSize = 32;

        /*Generate the initial perlin noise for the terrain based on input values, and return the output grid*/
        auto GeneratePerlinNoiseForTerrain(const unsigned int Seed, const unsigned __int8 NoiseOctaves) -> double**;


        /*How "big" is one voxel in terms of world units */
        static inline unsigned __int8 m_VoxSize = 5.f;


    public:

        /*TODO ASSUMES UNIT VOXELS*/
        static inline int m_WorldSize = std::pow(m_GridSize, 3);

        /**
         * GETTERS AND SETTERS
         */

        /*Grid Size*/
        static inline auto GetGridSize() -> unsigned __int16 { return m_GridSize;}
        static inline auto SetGridSize(unsigned __int16 GGridSize) -> void {m_GridSize = GGridSize;}


        /*Vox size*/
        static inline auto GetVoxSize() -> unsigned __int8 { return m_VoxSize; }
        static inline auto SetVoxSize(__int8 VoxSize) -> void { m_VoxSize = VoxSize;}
    };

}
#endif
