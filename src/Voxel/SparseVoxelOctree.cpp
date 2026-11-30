#include "EarthAuth/Voxel/SparseVoxelOctree.h"
#include "EarthAuth/Terrain/TerrainManager.h"


namespace LabRat
{

    SparseVoxelOctree::SparseVoxelOctree() :m_GridDimension(0), m_OctreeDepth(0), m_SVORootNode(nullptr)
    {

    }

    SparseVoxelOctree::~SparseVoxelOctree()
    {
        ClearSVO(m_SVORootNode);
    }

    auto SparseVoxelOctree::CreateSVOFromInputGrid(double** InputGrid) -> bool
    {
        ClearSVO(m_SVORootNode);
        m_GridDimension = 1;

        //The construction of this is aided by the immensely helpful resource here
        //https://eisenwave.github.io/voxel-compression-docs/svo/svo.html


        //While having just signed "world" coordinates would make life easier, we've decided to go with unsigned
        //This lets us have 0,0,0 be the dead centre - which is hopefully more intuitive to an end user prospective

        //To outline this process;

        //A: FOR EACH COORDINATE IN THE GRID

        //B: If we need to expand the SVO, do so by checking it against the current bounds (mh distance from 0)
        //B1: If the voxel is empty, skip the rest - TODO we still need to expand?
        //D: Normalise our position so it fits the data structure
        //E: Convert this normalised position into our octree index
        //F: Use this index to traverse our octree and insert the voxel at the correct location

        //There will *always* be a root node, so we can do this off rip
        m_SVORootNode = new FSVO_Node();

        //TODO could get sizeof InputGrid instead of relying on this static func? Would that be more efficient?
        for (int z_ind = 0; z_ind < TerrainManager::GetGridSize(); ++z_ind) {

            //If this is a regular, increase by 1, else jump up to the next described range

            for (int y_ind = 0; y_ind < TerrainManager::GetGridSize(); ++y_ind) {

                for (int x_ind = 0; x_ind < TerrainManager::GetGridSize(); ++x_ind)
                {
                    //TODO ATM WE ARE JUST TIGHTLY FILLING AS THIS IS EASY TO DEBUG
                    //WE WILL START THE CRITEIRA ONCE WE HAVE CONF THAT ALL SVO ALGOS ARE WORKING AS INTENDED

                    //Before we actually fill out a node, we want to establish if this is a node thats empty or full

                    ////
                    //B
                    /////

                    //Calculate the world coordinates that this corresponds to - remember, we want unsigned coords for the world
                    //As an origin in the centre is more intuitive
                    //NTS: IF COORDS ARE OUT OF WACK CONSIDER FLOATING POINT ERROR STUFF HERE
                    const int XCoord = x_ind - std::trunc(float(TerrainManager::GetGridSize()) / 2.f);
                    const int YCoord = y_ind - std::trunc(float(TerrainManager::GetGridSize()) / 2.f);
                    const int ZCoord = z_ind - std::trunc(float(TerrainManager::GetGridSize()) / 2.f);

                    //If the calculated world coords isn't within the bounds of our octree atm, we want to expand untill it is!
                    while (!IsPointInBounds(XCoord, YCoord, ZCoord))
                    {
                        if (!GrowSVO(m_SVORootNode))
                            return false;

                        //"volumetric expansion"
                        m_GridDimension *= 2;
                        ++m_OctreeDepth;
                    }

                    //Perlin noise in range 0-1 - for the sake of this, we will simply compute that as a ratio of how far to the top of the grid we should fill
                    const double Val = InputGrid[y_ind][x_ind];
                    const int ZFillHeight = std::trunc(Val * TerrainManager::GetGridSize());

                    //If this point should be filled, as the terrain gen dictated
                    //if (ZFillHeight > z_ind) {}
                        // if (ZFillHeight <= z_ind)
                        //     continue; //IOf there shouldn't be material at this point on the map, leave.

                        //We want to calculate the normalised position within the octree, then convert it to an index - so,

                        /////
                        //E
                        /////

                        //Simply subtract the mimimum coordinate possible - which is -2^d

                        const uint32_t XNorm = XCoord + std::pow(2, m_OctreeDepth);
                        const uint32_t YNorm = YCoord + std::pow(2, m_OctreeDepth);
                        const uint32_t ZNorm = ZCoord + std::pow(2, m_OctreeDepth);

                        //////
                        //F
                        //////

                        //Using the output of this, we can figure out where in the SVO this node needs t

                        const unsigned int Ind = CalculateIndexFromCoordinate(XNorm, YNorm, ZNorm);


                        //So this node will tell us where to go, by using the MSB of the octal number to essentially
                        //tell which node we want to delve into...
                        int* Coord = new int[3] {XCoord, YCoord, ZCoord};
                        Insert(Ind, Val, Coord);

                }
            }
        }


        return true;
    }



    auto SparseVoxelOctree::GrowSVO(FSVO_Node* RootNode) -> bool
    {
        //FOR OUR CASES, STARTING AT A COORD FURTHEST FROM CENTRE, THIS FUNC DOES NOT DO ANYTHING AND
        //WILL ONLY BE CALLED ONCE

        //It is here to enable us to reuse the same algorithm if we wanted to pass in the data as, for example,
        //3D Hilbert curves. (we have neglected to do so as theres no point for just the noise map)

        //For all the possible children of this node
        for (size_t i = 0; i < 8; ++i)
            //If the node has a child here
            if (RootNode->m_Children[i]) //If there is a child present:
            {
                //Make a new root
                auto NewRoot = new FSVO_Node();
                NewRoot->m_Children[~i & 0b111] = RootNode->m_Children[i];
                RootNode->m_Children[i] = NewRoot;
            }

        //great success
        return true;
    }

    auto SparseVoxelOctree::IsPointInBounds(const int x, const int y, const int z) -> bool
    {
        return (SVOAbs(x) | SVOAbs(y) | SVOAbs(z)) < m_GridDimension;
    }

    auto SparseVoxelOctree::SVOAbs(const int n) -> int
    {
        return n < 0 ? (-n -1) : n;
    }


    auto SparseVoxelOctree::CalculateIndexFromCoordinate(unsigned int X, unsigned int Y, unsigned int Z) -> unsigned int
    {

        //uint64_t Out = ileave3(X, Y, Z);


        unsigned int Out = 0;

        // unsigned int Out = 0;
        //
        // Out += X * 4;
        //
        // Out += std::trunc(Y / 2) * 4 * TerrainManager::GetGridSize();
        //
        // if (Y % 2 != 0)
        //     Out += 2;
        //
        // Out += std::trunc(Z/2)  * 2 *  std::pow(TerrainManager::GetGridSize(), 2);
        //
        // if (Z % 2 != 0)
        //     Out += Z;

        int CurrentDepth = 0;
        glm::vec3 CurrentCoord = {X, Y, Z};

        int HalfStep = TerrainManager::GetGridSize()*2;
        while (CurrentDepth <= m_OctreeDepth)
        {

            glm::vec HalfCurrentCoord = CurrentCoord;

            int Offset;

            if (m_OctreeDepth != CurrentDepth)
            {
                //Calculate coord in this current node
                HalfCurrentCoord = {glm::floor(CurrentCoord.x / (2 * (m_OctreeDepth - CurrentDepth ))),
                                    glm::floor(CurrentCoord.y / (2 * (m_OctreeDepth - CurrentDepth))),
                                    glm::floor(CurrentCoord.z / (2 * (m_OctreeDepth - CurrentDepth))) };




                //Couldnt do a map, so this is the hackiest of hacky fixes.
                //I know this is terrible - but im trying to make this as close as possible to my written logic...
                if (HalfCurrentCoord == glm::vec3(0.f,0.f,0.f))
                {
                    Offset = 0; //0
                }
                else if (HalfCurrentCoord == glm::vec3(0.f,0.f,1.f))
                {
                    Offset =  32; //1
                }
                else if (HalfCurrentCoord == glm::vec3(0.f,1.f,0.f))
                {
                    Offset = 8;
                }
                else if (HalfCurrentCoord == glm::vec3(0.f,1.f,1.f))
                {
                    Offset = 40;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,0.f,0.f))
                {
                    Offset = 16;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,0.f,1.f))
                {
                    Offset = 48;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,1.f,0.f))
                {
                    Offset = 24;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,1.f,1.f))
                {
                    Offset = 56;
                }
            }
            else
            {
                //Couldnt do a map, so this is the hackiest of hacky fixes.
                //I know this is terrible - but im trying to make this as close as possible to my written logic...
                if (HalfCurrentCoord == glm::vec3(0.f,0.f,0.f))
                {
                    Offset = 0; //0
                }
                else if (HalfCurrentCoord == glm::vec3(0.f,0.f,1.f))
                {
                    Offset =  1; //1
                }
                else if (HalfCurrentCoord == glm::vec3(0.f,1.f,0.f))
                {
                    Offset = 2;
                }
                else if (HalfCurrentCoord == glm::vec3(0.f,1.f,1.f))
                {
                    Offset = 3;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,0.f,0.f))
                {
                    Offset = 4;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,0.f,1.f))
                {
                    Offset = 5;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,1.f,0.f))
                {
                    Offset = 6;
                }
                else if (HalfCurrentCoord == glm::vec3(1.f,1.f,1.f))
                {
                    Offset = 7;
                }
            }

            Out += Offset;

            //This coord corresponds to the offset that we need.

            //Double this current coord to subtract - essentially, we've truncated this from before
            glm::vec3 Subtract = HalfCurrentCoord * 2.f;

            //Subtract this from current...
            CurrentCoord -= Subtract;

            ++CurrentDepth;
            HalfStep /= 8;
        }
        return Out;
    }

    // interleaves a given number with two zero-bits after each input bit
    // the first insertion occurs between the least significant bit and the next higher bit
    // uint64_t SparseVoxelOctree::ileave_two0(uint32_t input)
    // {
    //     constexpr size_t numInputs = 3;
    //     constexpr uint64_t masks[] = {
    //         0x9249'2492'4924'9249,
    //         0x30C3'0C30'C30C'30C3,
    //         0xF00F'00F0'0F00'F00F,
    //         0x00FF'0000'FF00'00FF,
    //         0xFFFF'0000'0000'FFFF
    //       };
    //
    //     uint64_t n = input;
    //     for (int i = 4; i != 1; --i) {
    //         const auto shift = (numInputs - 1) * (1 << i);
    //         n |= n << shift;
    //         n &= masks[i];
    //     }
    //
    //     return n;
    // }
    //
    // uint64_t SparseVoxelOctree::ileave3(uint32_t x, uint32_t y, uint32_t z)
    // {
    //     return (ileave_two0(x) << 2) | (ileave_two0(y) << 1) | ileave_two0(z);
    // }

    auto SparseVoxelOctree::CalculateCoordFromIndex(unsigned int Index) -> glm::vec3
    {

    }

    auto SparseVoxelOctree::ClearSVO(FSVO_Node* Node) -> void
    {
        if (!Node)
            return;

        //Delete all SVO children, recursively
        for (auto i : Node->m_Children)
            ClearSVO(i);

        //After having deleted all children
        delete Node;

    }

    auto SparseVoxelOctree::Insert(size_t ind, float val, int* Coord) -> void {
        //The index passed in is an octal number - we start at the most significant digit to tell us
        //which subtree to be in - and recursively do this until we can insert.
        //If a node does not exist,  and this needs to be under it, we need to construct it
        //A missing node at any point indicates that the whole subtree is missing, so we'll need to construct all
        //nodes under there

        //Are we at the required depth?

        //The number of branches we need is equal to the sqrt of the size - e.g.: 3 for 8
        //This is tracked in m_OctreeDepth

        FSVO_Node* Current = m_SVORootNode;

        for (int i = m_OctreeDepth; i >= 0; --i) {
            //e.g.: in an 8 dim vol, first: what batch of 64 are we in (2*3 = 6, >> 6 = / 64), then 8 (in this)...
            const unsigned int BranchFactor = i * 3;

            //Get the branch in this iteration we need to go down to - if it doesn't exist, make it
            auto &branch = Current->m_Children[(ind >> BranchFactor) & 0b111];

            if (!branch)
                branch = new FSVO_Node();

            Current = branch;
        }

        Current->m_Value = 1;
        Current->m_Coord = Coord;
        Current->m_Index = ind;



        //How to tell the compiler "i promise this is the type I say it is?"


        // const int Y = (ind >> 2) & 0b111;
        // const int Z = (ind >> 1) & 0b111;
        //
        // //Do we keep going down with this formula ^
        // //Until we have reached the required depth?
        //
        //
        // const int TX = (ind >> 0) & 0b111;
        // auto &branch = m_SVORootNode->m_Children[T]; // use upper digit to get branch
        //
        // auto &leaf = branch->m_Children[(ind >> 0) & 0b111];
        // leaf->m_VValue = val;
    }

}