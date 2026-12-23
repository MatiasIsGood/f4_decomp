// src/f4staging/f4blk_1420f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420f7330
namespace f4m_1420f7330 {
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void VSlot00();
        virtual void VSlot01();
        virtual void VSlot02();
        virtual void VSlot03();
        virtual void VSlot04();
        virtual void VSlot05();
        virtual void VSlot06();
        virtual void VSlot07();
        virtual void VSlot08();
        virtual void VSlot09();
        virtual void VSlot10();
        virtual void VSlot11();
        virtual void VSlot12();
        virtual void VSlot13();
        virtual void VSlot14();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// The global heap (Scaleform::Memory::pGlobalHeap).
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class Memory
    {
    public:
        static MemoryHeap* GetHeapByAddress(const void* p) { return DAT_146577eb0->GetAllocHeap(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr();

        C* pObject;
    };

    template <class C>
    class WeakPtr
    {
    public:
        WeakPtr() : pProxy(0) {}

        void* pProxy;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        uint64_t Capacity;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayDH
    {
    public:
        ArrayDH(MemoryHeap* heap) : Data(0), Size(0), pHeap(heap) {}
        ~ArrayDH();

        T* Data;
        uint64_t Size;
        SizePolicy Policy;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        class TreeShape;

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };
    }

    namespace GFx
    {
        class InteractiveObject;
        class CharacterHandle;

        struct FocusGroupDescr
        {
            FocusGroupDescr(MemoryHeap* heap);

            Ptr<Render::TreeShape> FocusRectNode;                                      // +0x00
            ArrayDH<Ptr<InteractiveObject>, 327, ArrayDefaultPolicy> TabableArray;     // +0x08
            WeakPtr<InteractiveObject> LastFocused;                                    // +0x28
            Ptr<CharacterHandle> ModalClip;                                            // +0x30
            unsigned long LastFocusKeyCode;                                            // +0x38
            Render::Rect<float> LastFocusedRect;                                       // +0x40
            bool FocusRectShown;                                                       // +0x50
            uint8_t TabableArrayStatus;                                                // +0x51
        };

        // src: PC_PDB_2019 0x1420f7330
        FocusGroupDescr::FocusGroupDescr(MemoryHeap* heap)
            : TabableArray(heap ? heap : Memory::GetHeapByAddress(this)), LastFocusKeyCode(0), FocusRectShown(false), TabableArrayStatus(0)
        {
        }
    }
}
}   // namespace f4m_1420f7330
