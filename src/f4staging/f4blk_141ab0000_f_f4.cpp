// src/f4staging/f4blk_141ab0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141abf710
namespace f4m_141abf710 {
// src: PC_PDB_2019 0x141abf710

// The Havok heap allocator interface. Only the block release entry (slot 4) is
// used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// The heap singleton the layout's arrays release their blocks through.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

// The root of every Havok object: nothing but its virtual destructor.
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// A reference-counted Havok object.
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;   // 0x08
    short m_referenceCount;             // 0x0a
    unsigned int m_pad0c;               // 0x0c
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkTrackerTypeTreeNode;

// One member of a tracked type layout.
class hkTrackerTypeLayout : public hkReferencedObject
{
public:
    struct Member
    {
        const hkTrackerTypeTreeNode* m_type;   // 0x00
        int m_offset;                          // 0x08
        int m_size;                            // 0x0c
        int m_alignment;                       // 0x10
        int m_pad14;                           // 0x14
        const char* m_name;                    // 0x18
    };

    const hkTrackerTypeTreeNode* m_type;      // 0x10
    hkArray<Member> m_members;                // 0x18
    hkArray<char> m_nameBuffer;               // 0x28
    unsigned char m_alignment;                // 0x38
    unsigned short m_size;                    // 0x3a
    bool m_isVirtual;                         // 0x3c
    bool m_fullScan;                          // 0x3d
};

// The calculator keeps its layouts; the object here emits the class's destructor.
static hkTrackerTypeLayout s_layout;
}   // namespace f4m_141abf710
