// src/f4staging/f4blk_1420f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1420fd480
namespace f4m_1420fd480 {
// src: PC_PDB_2019 0x1420fd480 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, template
// arguments)
namespace Scaleform
{
    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // into the second-level cache only
                static void Prefetch(const void* p, int offset) { _mm_prefetch((const char*)p + offset, _MM_HINT_T1); }

                // every 32-byte line of the object, for objects up to 256 bytes
                template <class Fetched>
                static void PrefetchObj(const Fetched* obj)
                {
                    static const int lineSize = 32;
                    switch ((sizeof(Fetched) - 1) / lineSize)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * lineSize);
                    case 6:
                        Prefetch(obj, 6 * lineSize);
                    case 5:
                        Prefetch(obj, 5 * lineSize);
                    case 4:
                        Prefetch(obj, 4 * lineSize);
                    case 3:
                        Prefetch(obj, 3 * lineSize);
                    case 2:
                        Prefetch(obj, 2 * lineSize);
                    case 1:
                        Prefetch(obj, 1 * lineSize);
                    case 0:
                        Prefetch(obj, 0 * lineSize);
                    }
                }
            };
        }

        typedef SSE::InstructionSet IS;
    }

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (slots 10, 11 and 12: Alloc, Realloc and Free with their parameters); the slots this function
    // does not call are named by their vtable offsets
    class MemoryHeap
    {
    public:
        virtual void unknownVirtual000();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, unsigned __int64 newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Realloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
        static void* Realloc(void* old, unsigned __int64 newSize) { return DAT_146577eb0->Realloc(old, newSize); }
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { ++RefCount; }
        void Release() const;

    private:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (StatId, Alloc, Realloc, Free): the global heap's allocator lets an empty block through
    template <int Id>
    class AllocatorBaseGH
    {
    public:
        enum
        {
            StatId = Id
        };

        static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
        }
        static void* Realloc(void* old, unsigned __int64 newSize, const char*, unsigned int)
        {
            return Memory::Realloc(old, newSize);
        }
        static void Free(void* memory)
        {
            if (memory)
                Memory::Free(memory);
        }
    };

    // src: PDB 1.10.155 (Construct, Destruct, DestructArray, IsMovable)
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Construct(void* p, const Element& source) { ::new (p) Element(source); }
        static void Destruct(Element* p) { p->~Element(); }
        static bool IsMovable() { return true; }

        static void DestructArray(Element* p, unsigned __int64 count)
        {
            p += count - 1;
            for (unsigned __int64 n = 0; n < count; ++n, --p)
                p->~Element();
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorGH : AllocatorBaseGH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (member, constructor, the capacity rules)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 GetMinCapacity() const { return 0; }
        unsigned __int64 GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }

        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, destructor, ResizeNoConstruct and its parameters)
    template <class Element, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}
        ~ArrayDataBase()
        {
            Allocation::DestructArray(Data, Size);
            Allocation::Free(Data);
        }

        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocation::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                unsigned __int64 granularity = Policy.GetGranularity();
                newCapacity = (newCapacity + granularity - 1) / granularity * granularity;
                if (Data)
                {
                    if (Allocation::IsMovable())
                    {
                        Data = (Element*)Allocation::Realloc(Data, sizeof(Element) * newCapacity, __FILE__, __LINE__);
                    }
                    else
                    {
                        Element* moved = (Element*)Allocation::Alloc(pheapAddr, sizeof(Element) * newCapacity, __FILE__,
                                                                    __LINE__);
                        unsigned __int64 n, kept;
                        kept = (Size < newCapacity) ? Size : newCapacity;
                        for (n = 0; n < kept; ++n)
                        {
                            Allocation::Construct(&moved[n], Data[n]);
                            Allocation::Destruct(&Data[n]);
                        }
                        for (n = kept; n < Size; ++n)
                        {
                            Allocation::Destruct(&Data[n]);
                        }
                        Allocation::Free(Data);
                        Data = moved;
                    }
                }
                else
                {
                    Data = (Element*)Allocation::Alloc(pheapAddr, sizeof(Element) * newCapacity, __FILE__, __LINE__);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;

            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            // the size changes only once the storage is in place
            Size = newSize;
        }

        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Element, class Allocation, class Sizing>
    struct ArrayData : ArrayDataBase<Element, Allocation, Sizing>
    {
        void PushBack(const Element& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class Storage>
    class ArrayBase;

    template <class Element, class Allocation, class Sizing>
    class ArrayBase<ArrayData<Element, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const Element& val) { Data.PushBack(val); }

    private:
        ArrayData<Element, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<Element, AllocatorGH<Element, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        class MovieImpl;

        // src: PDB 1.10.155 (G_SetFlag, G_IsFlagSet)
        template <unsigned long Mask>
        inline void G_SetFlag(unsigned long& flags, bool state)
        {
            (state) ? (flags |= Mask) : (flags &= (~Mask));
        }

        template <unsigned long Mask>
        inline bool G_IsFlagSet(unsigned long flags)
        {
            return (flags & Mask) != 0;
        }

        // src: PDB 1.10.155 (base, member, the flag mask, virtual slot 71, CanAdvanceChar); the slots this function does
        // not call are named by their vtable offsets
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            enum FlagMasks
            {
                Mask_MarkedForRemove = 0x40
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void AdvanceFrame(bool nextFrame, float framePos);

            // only an object not marked for removal advances
            bool CanAdvanceChar() const { return !(Flags & Mask_MarkedForRemove); }

        private:
            uint8_t unknown010[0x5a];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, member, the flag mask, IsExecutionAborted)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_ExecutionAborted = 0x20
            };

            bool IsExecutionAborted() const { return (Flags & Mask_ExecutionAborted) != 0; }

        private:
            uint8_t unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (base, members, the flag masks, virtual slot 103, the playlist and flag helpers); the slots
        // this function does not call are named by their vtable offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_ReqPartialAdvance = 0x100000,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000,
                Mask_OptAdvListMarker = 0x800000
            };

            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool checkChildren);

            void SetOptAdvListFlag(bool v = true) { (v) ? Flags |= Mask_OptAdvList : Flags &= (~Mask_OptAdvList); }
            void ClearOptAdvListFlag() { SetOptAdvListFlag(false); }
            bool IsReqPartialAdvanceFlagSet() const { return (Flags & Mask_ReqPartialAdvance) != 0; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }
            void SetOptAdvListMarker(bool v)
            {
                (v) ? Flags |= Mask_OptAdvListMarker : Flags &= (~Mask_OptAdvListMarker);
            }
            bool IsValidOptAdvListMember(MovieImpl* proot) const;
            void AddToOptimizedPlayList();
            void RemoveFromOptimizedPlayList();

            InteractiveObject* pPlayNext;
            uint8_t unknown098[0x8];
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            uint8_t unknown0b0[0x8];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        // src: PDB 1.10.155 (virtual slot 28); the slots this function does not call are named by their vtable offsets
        class ASMovieRootBase
        {
        public:
            virtual void unknownVirtual000();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void OnNextFrame() = 0;
        };

        // src: PDB 1.10.155 (members, the flag enumerators, IsOptAdvanceListInvalid, SetRegisteredFontsChanged,
        // AdvanceFrame and its parameters)
        class MovieImpl
        {
        public:
            enum FlagsType
            {
                Flag_OptimizedAdvanceListInvalid = 0x80000
            };

            enum Flags2Type
            {
                Flag2_RegisteredFontsChanged = 2,
                Flag2_OptAdvListMarker = 8
            };

            bool IsOptAdvanceListInvalid() const { return G_IsFlagSet<Flag_OptimizedAdvanceListInvalid>(Flags); }
            void SetRegisteredFontsChanged(bool changed) { G_SetFlag<Flag2_RegisteredFontsChanged>(Flags2, changed); }

            void AdvanceFrame(bool nextFrame, float framePos);

        private:
            uint8_t unknown000[0x18];
            ASMovieRootBase* pASMovieRoot;
            uint8_t unknown020[0x2f48];
            InteractiveObject* pPlayListHead;
            InteractiveObject* pPlayListOptHead;
            uint8_t unknown2f78[0x8];
            unsigned long Flags;
            unsigned long Flags2;
        };

        // Advances every object on the movie's playlist by a frame (or part of one when nextFrame is false). When the
        // optimized playlist is out of date it is rebuilt on the way from the full playlist; otherwise only the
        // objects on the optimized playlist advance. The objects are held in an array first, as advancing one may
        // change the lists.
        void MovieImpl::AdvanceFrame(bool nextFrame, float framePos)
        {
            if (nextFrame)
                pASMovieRoot->OnNextFrame();

            if (IsOptAdvanceListInvalid())
            {
                SIMD::IS::PrefetchObj(pPlayListHead);
                pPlayListOptHead = 0;
                G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, false);

                // flip the marker: the objects that join the optimized playlist from now on carry the new one
                bool newMarker = !G_IsFlagSet<Flag2_OptAdvListMarker>(Flags2);
                G_SetFlag<Flag2_OptAdvListMarker>(Flags2, newMarker);

                Array<Ptr<InteractiveObject>, 2, ArrayDefaultPolicy> playList;
                for (InteractiveObject* object = pPlayListHead; object != 0; object = object->pPlayNext)
                {
                    playList.PushBack(object);
                }
                for (unsigned __int64 index = 0; index < playList.GetSize(); ++index)
                {
                    InteractiveObject* object = playList[index];
                    InteractiveObject* next = object->pPlayNext;
                    SIMD::IS::PrefetchObj(next);

                    if (!object->IsValidOptAdvListMember(this))
                    {
                        object->ClearOptAdvListFlag();
                        object->SetOptAdvListMarker(newMarker);
                        object->pPlayNextOpt = object->pPlayPrevOpt = 0;
                    }

                    if (object->CanAdvanceChar() && !object->IsExecutionAborted())
                    {
                        if (!object->IsValidOptAdvListMember(this) && object->CheckAdvanceStatus(false) == 1)
                            object->AddToOptimizedPlayList();
                        if (nextFrame || object->IsReqPartialAdvanceFlagSet())
                        {
                            object->AdvanceFrame(nextFrame, framePos);
                        }
                    }
                }
            }
            else
            {
                SIMD::IS::PrefetchObj(pPlayListOptHead);
                Array<Ptr<InteractiveObject>, 2, ArrayDefaultPolicy> playList;
                for (InteractiveObject* object = pPlayListOptHead; object != 0; object = object->pPlayNextOpt)
                {
                    playList.PushBack(object);
                }
                for (unsigned __int64 index = 0; index < playList.GetSize(); ++index)
                {
                    InteractiveObject* object = playList[index];

                    InteractiveObject* next = object->pPlayNextOpt;
                    SIMD::IS::PrefetchObj(next);

                    if (object->IsMarkedToRemoveFromOptimizedPlayList())
                    {
                        object->RemoveFromOptimizedPlayList();
                        continue;
                    }

                    if (object->CanAdvanceChar() && (nextFrame || object->IsReqPartialAdvanceFlagSet()) &&
                        !object->IsExecutionAborted())
                    {
                        object->AdvanceFrame(nextFrame, framePos);
                    }
                }
            }
            SetRegisteredFontsChanged(false);
        }
    }
}
}   // namespace f4m_1420fd480
