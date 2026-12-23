// src/f4staging/f4blk_1421a0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1421aeba0
namespace f4m_1421aeba0 {
// src: PC_PDB_2019 0x1421aeba0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names and layout of the stand-in types)
// Written after the Scaleform GFx 4.3 source.
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are named by their vtable offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void unknown058() = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String(const char* src);
        ~String() { GetData()->Release(); }

        UPInt GetLength() const;
        UInt32 GetCharAt(UPInt index) const;

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    namespace UTF8Util
    {
        // src: PC_PDB_2019 0x1421aeba0's callee
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);
    }

    // src: PC_PDB_2019 (the string to number conversion's callee)
    double SFstrtod(const char* str, char** tail);

    namespace GFx
    {
        namespace ASUtils
        {
            static bool IsWhiteSpace(UInt32 c)
            {
                return (c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\f' || c == '\v' ||
                    (c >= 0x2000 && c <= 0x200b) || c == 0x2028 || c == 0x2029 || c == 0x205f || c == 0x3000);
            }

            static UInt32 SkipWhiteSpace(const String& str)
            {
                UInt32 start = 0;
                UInt32 len = (UInt32)str.GetLength();
                while (start < len)
                {
                    UInt32 c = str.GetCharAt(start);
                    if (IsWhiteSpace(c))
                        ++start;
                    else
                        break;
                }
                return start;
            }
        }

        // The three constant byte patterns have no names in the shared map; they are read-only data of this unit.
        extern const unsigned char DAT_142ec3de0[8];
        extern const unsigned char DAT_142ec3de8[8];
        extern const unsigned char DAT_142ec3df0[8];

        namespace NumberUtil
        {
            static double NaN() { double v; memcpy(&v, DAT_142ec3de0, sizeof(v)); return v; }
            static double POSITIVE_INFINITY() { double v; memcpy(&v, DAT_142ec3de8, sizeof(v)); return v; }
            static double NEGATIVE_INFINITY() { double v; memcpy(&v, DAT_142ec3df0, sizeof(v)); return v; }

            double StringToDouble(const char* str, UInt32 strLen, UInt32* endIndex)
            {
                UInt32& offset = *endIndex;
                offset = 0;
                offset = (UInt32)UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(str), str, strLen);

                strLen -= offset;

                if (strLen == 0)
                {
                    return NaN();
                }

                char* tail = 0;
                str += offset;

                if (strLen > 1)
                {
                    switch (*str)
                    {
                    case 'I':
                        if (!strncmp(str, "Infinity", 8))
                        {
                            offset += 8;
                            return POSITIVE_INFINITY();
                        }
                        break;
                    case '+':
                        if (!strncmp(str, "+Infinity", 9))
                        {
                            offset += 9;
                            return POSITIVE_INFINITY();
                        }
                        break;
                    case '-':
                        if (!strncmp(str, "-Infinity", 9))
                        {
                            offset += 9;
                            return NEGATIVE_INFINITY();
                        }
                        break;
                    default:
                        break;
                    }
                }

                double res = SFstrtod(str, &tail);
                offset += (UInt32)(tail - str);
                return (tail != str ? double(res) : NaN());
            }
        }
    }
}
}   // namespace f4m_1421aeba0
