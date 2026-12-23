// src/f4staging/f4blk_142380000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142382150
namespace f4m_142382150 {
// src: PC_PDB_2019 0x142382150 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, Alg::Swap)
namespace Scaleform
{
    namespace Alg
    {
        template <class T>
        inline void Swap(T& a, T& b)
        {
            T temp(a);
            a = b;
            b = temp;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, operator[])
        template <class T, int Shift, int Step>
        class ArrayPaged
        {
        public:
            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members)
        class Tessellator
        {
        public:
            struct IntersectionType
            {
                unsigned int pos1;
                unsigned int pos2;
                float y;
            };

            struct MonoChainType
            {
                unsigned int edge;
                unsigned int end;
                float ySort;
                float xb;
                float xt;
                short dir;
                unsigned short flags;
                unsigned short leftStyle;
                unsigned short rightStyle;
                unsigned short leftBelow;
                unsigned short leftAbove;
                unsigned short rightBelow;
                unsigned short rightAbove;
                unsigned int posIntr;
                unsigned int posScan;
            };

        private:
            void swapChains(unsigned int startIn, unsigned int endIn);

            uint8_t unknown000[0x158];
            ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
            uint8_t unknown180[0x28];
            ArrayPaged<unsigned int, 4, 16> InteriorOrder;
            ArrayPaged<IntersectionType, 4, 4> Intersections;
        };

        void Tessellator::swapChains(unsigned int startIn, unsigned int endIn)
        {
            for (unsigned int i = startIn; i < endIn; ++i)
            {
                const IntersectionType& crossing = Intersections[i];
                unsigned int first = InteriorOrder[crossing.pos1];
                unsigned int second = InteriorOrder[crossing.pos2];
                InteriorChains[first]->flags |= 0x10;
                InteriorChains[second]->flags |= 0x10;
                Alg::Swap(InteriorChains[first], InteriorChains[second]);
                Alg::Swap(InteriorOrder[crossing.pos1], InteriorOrder[crossing.pos2]);
            }
        }
    }
}
}   // namespace f4m_142382150
