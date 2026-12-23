// src/f4staging/f4blk_1421e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e9890
namespace f4m_1421e9890 {
namespace Scaleform {
    typedef size_t UPInt;

    // src: PC_PDB_2019 (struct name).  The allocation's statistics id.
    struct AllocInfo {
        AllocInfo(unsigned int auiStatId) : StatId(auiStatId) {}
        unsigned int StatId;
    };

    // src: PC_PDB_2019 (class name).  Free is its 13th virtual, AllocAutoHeap its 15th.
    class MemoryHeap {
    public:
        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void Free(void* ptr);
        virtual void VirtualFunction13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
    namespace GFx {
        class DisplayObject;

        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;      // 00
            void* pManager;         // 08
            ASStringNode* pNext;    // 10
            unsigned int RefCount;  // 18
            unsigned int HashFlags; // 1C
            unsigned int Size;      // 20
        };

        // src: PC_PDB_2019 (class name)
        class ASString {
        public:
            ~ASString() { pNode->Release(); }

            bool IsEmpty() const { return pNode->Size == 0; }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class CharacterHandle {
        public:
            CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter);

            static void* operator new(UPInt sz, const void* pheapAddr)
            {
                AllocInfo kInfo(0x142);
                return DAT_146577eb0->AllocAutoHeap(pheapAddr, sz, &kInfo);
            }
            static void operator delete(void* p, const void*) { DAT_146577eb0->Free(p); }
            static void operator delete(void* p) { DAT_146577eb0->Free(p); }

            void Release()
            {
                if (--RefCount <= 0)
                    delete this;
            }

            void ChangeName(const ASString& name, DisplayObject* pparent);

            int RefCount;               // 00
            DisplayObject* pCharacter;  // 08
            ASString Name;              // 10
            ASString NamePath;          // 18
            ASString OriginalName;      // 20
        };
    }

    // src: PC_PDB_2019 (class name)
    template <class C>
    class Pickable {
    public:
        explicit Pickable(C* p) : pV(p) {}
        C* GetPtr() const { return pV; }
        C* pV;
    };

    // src: PC_PDB_2019 (class name)
    template <class C>
    class Ptr {
    public:
        Ptr& operator=(const Pickable<C>& p)
        {
            if (pObject)
                pObject->Release();
            pObject = p.GetPtr();
            return *this;
        }
        C* operator->() const { return pObject; }
        operator bool() const { return pObject != nullptr; }

        C* pObject;
    };

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class DisplayObjectBase {
        public:
            DisplayObject* GetParent() const { return pParent; }

            uint8_t pad00[0x38];
            DisplayObject* pParent;  // 38
            uint8_t pad40[0x70 - 0x40];
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class DisplayObject : public DisplayObjectBase {
        public:
            enum { Mask_InstanceBasedName = 0x2 };

            void SetName(const ASString& name);

            Ptr<CharacterHandle> pNameHandle;  // 70
            DisplayObject* pMaskCharacter;     // 78
            void* pScrollRect;                 // 80
            unsigned short Flags;              // 88
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421e9890
void Scaleform::GFx::DisplayObject::SetName(const ASString& name)
{
    if (!name.IsEmpty())
        Flags &= ~Mask_InstanceBasedName;
    if (pNameHandle)
        pNameHandle->ChangeName(name, GetParent());
    else
        pNameHandle = Pickable<CharacterHandle>(new (this) CharacterHandle(name, GetParent(), this));
}
}   // namespace f4m_1421e9890

// @f4 0x1421e9a30
namespace f4m_1421e9a30 {
namespace Scaleform {
struct AllocInfo {
    unsigned StatId;
    explicit AllocInfo(unsigned statId) : StatId(statId) {}
};

class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
public:
    virtual void Free(void*);
private:
    virtual void HeapSlot13();
public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Render {
template <class T> class Point {
public:
    T x, y;
    Point(const Point& other) : x(other.x), y(other.y) {}
    bool operator!=(const Point& other) const { return x != other.x || y != other.y; }
};
}

namespace GFx {
namespace NumberUtil {
union DoubleBits {
    double Value;
    uint64_t Bits;
    explicit DoubleBits(double value) : Value(value) {}
};

inline bool IsNaN(double value)
{
    DoubleBits number(value);
    return (number.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
           (number.Bits & 0x000fffffffffffffULL) != 0;
}

inline bool IsNEGATIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0xfff0000000000000ULL;
}

inline bool IsPOSITIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0x7ff0000000000000ULL;
}
}

class DisplayObjectBase {
    struct PerspectiveDataType {
        float FieldOfView;
        float FocalLength;
        float ProjectionParameters[2];
        Render::Point<float> ProjectionCenter;
        __declspec(align(16)) float ViewMatrix[3][4];
        PerspectiveDataType();
        void* operator new(size_t size, const void* heapAddress, unsigned statId)
        {
            const AllocInfo info(statId);
            return DAT_146577eb0->AllocAutoHeap(heapAddress, size, &info);
        }
        void operator delete(void* storage, const void*, unsigned)
        {
            DAT_146577eb0->Free(storage);
        }
    };
    char unidentifiedDisplayState[0x50];
    PerspectiveDataType* pPerspectiveData;

public:
    virtual void SetProjectionCenter(Render::Point<float> center);
    virtual void UpdateViewAndPerspective();
};

// src: PC_PDB_2019 0x1421e9a30
void DisplayObjectBase::SetProjectionCenter(Render::Point<float> center)
{
    using namespace NumberUtil;
    if (IsNaN(center.x) || IsNaN(center.y))
        return;

    if (IsNEGATIVE_INFINITY(center.x) || IsPOSITIVE_INFINITY(center.x))
        center.x = 0.0f;
    if (IsNEGATIVE_INFINITY(center.y) || IsPOSITIVE_INFINITY(center.y))
        center.y = 0.0f;

    if (!pPerspectiveData)
        pPerspectiveData = new (this, 0x142) PerspectiveDataType;

    Render::Point<float>& projectionCenter = pPerspectiveData->ProjectionCenter;
    const float x = center.x;
    if (projectionCenter.x != x || projectionCenter.y != center.y) {
        const float y = center.y;
        projectionCenter.x = x;
        projectionCenter.y = y;
        DisplayObjectBase::UpdateViewAndPerspective();
    }
}
}
}
}   // namespace f4m_1421e9a30
