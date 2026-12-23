// src/f4staging/f4blk_1420f0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1420fbe60
namespace f4m_1420fbe60 {
// src: PC_PDB_2019 0x1420fbe60 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count base)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        virtual ~RefCountWeakSupportImpl();

        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
    {
    public:
        virtual ~RefCountBaseWeakSupport();
    };

    // src: PDB 1.10.155 (class template, the reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (struct, the allocation statistics tag)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class, the heap interface: the virtual Free slot at 0x60; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void* Realloc(void* p, size_t newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
    };

    // src: PDB 1.10.155 (class template, the smart pointer)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT* pobj)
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

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }

        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseDH
    {
    public:
        enum { StatId = Tag };

        static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
        {
            return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
        }

        static void* Realloc(void* p, size_t newSize, const char*, unsigned)
        {
            return Memory::Realloc(p, newSize);
        }

        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, the local-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    public:
        enum { StatId = Tag };

        static void* Alloc(const void* pheap, size_t size, const char*, unsigned);

        static void* Realloc(void* p, size_t newSize, const char*, unsigned)
        {
            return Memory::Realloc(p, newSize);
        }

        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) ElemT; }

        static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

        static void ConstructArray(void* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i)
                Construct(static_cast<ElemT*>(p) + i);
        }

        static void Destruct(ElemT* p) { p->~ElemT(); }

        static void DestructArray(ElemT* p, size_t count)
        {
            p += count - 1;
            for (size_t i = 0; i < count; ++i, --p)
                p->~ElemT();
        }

        static void CopyArrayBackward(ElemT* dst, const ElemT* src, size_t count)
        {
            memmove(dst, src, count * sizeof(ElemT));
        }

        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template, the dynamic-heap allocator of movable objects)
    template <class ElemT, int Tag>
    struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class ElemT, int Tag>
    struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;
        typedef AllocT AllocatorType;
        typedef PolicyT SizePolicyType;

        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    AllocT::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (AllocT::IsMovable())
                    {
                        Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                    }
                    else
                    {
                        ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            AllocT::Construct(&newData[i], Data[i]);
                            AllocT::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                        {
                            AllocT::Destruct(&Data[i]);
                        }
                        AllocT::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;

            if (newSize < oldSize)
            {
                AllocT::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ElemT* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data: Resize constructs the new elements)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (struct template, the array data with a heap pointer)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

        ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const ElemT& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;
        typedef typename ArrayDataT::AllocatorType AllocatorType;

        ArrayBase() : Data() {}
        ArrayBase(MemoryHeap* heap) : Data(heap) {}

        size_t GetSize() const { return Data.Size; }

        void Resize(size_t newSize) { Data.Resize(newSize); }

        void PushBack(const ValueType& val) { Data.PushBack(val); }

        ValueType& operator[](size_t index) { return Data.Data[index]; }

        void InsertAt(size_t index, const ValueType& val = ValueType())
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            AllocatorType::Construct(Data.Data + index, val);
        }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, the dynamic-heap array: constructed over a heap)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
    {
    public:
        ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
    };

    namespace Render
    {
        class EntryData;
        class TreeCacheNode;

        // src: PDB 1.10.155 (class, the render context: only the entry type is used)
        class ContextImpl
        {
        public:
            // src: PDB 1.10.155 (class, the render tree entry: the count at 0x8)
            class Entry
            {
            public:
                // src: PDB 1.10.155 (struct, the propagation list node: opaque, 0x10 bytes)
                struct PropagateNode
                {
                    unsigned char unknown000[0x10];
                };

                void AddRef() { RefCount++; }
                void Release()
                {
                    if (--RefCount == 0)
                        destroyHelper();
                }

                Entry* pPrev;
                unsigned __int64 RefCount;
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;

            protected:
                void destroyHelper();
            };
        };

        // src: PDB 1.10.155 (class, the render tree node)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (class, the render tree container)
        class TreeContainer : public TreeNode
        {
        public:
            bool Insert(unsigned __int64 index, TreeNode* pnode);
        };
    }

    namespace GFx
    {
        class ASMovieRootBase;
        class CharacterHandle;
        class MovieDefImpl;
        class TimelineDef;
        class DrawingContext;
        class MovieDefRootNode;
        class InteractiveObject;
        class Sprite;

        // src: PDB 1.10.155 (class, the resource id: one 32-bit value)
        class ResourceId
        {
        public:
            unsigned int Id;
        };

        // src: PDB 1.10.155 (class template, the log base: the log interface pointer slot)
        template <class OwnerT>
        class LogBase
        {
        public:
            virtual ~LogBase();
        };

        // src: PDB 1.10.155 (class, the display object base: parent at 0x38, Flags at 0x6a)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
        {
        public:
            struct GeomDataType;
            struct PerspectiveDataType;
            struct IndirectTransformDataType;

            enum
            {
                Mask_Sprite = 0x400
            };

            virtual ~DisplayObjectBase();

            InteractiveObject* GetParent() const { return pParent; }
            int GetDepth() const { return Depth; }
            bool IsSprite() const { return (Flags & Mask_Sprite) != 0; }

            Sprite* CharToSprite();
            Sprite* CharToSprite_Unsafe() { return (Sprite*)this; }

            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            unsigned int CreateFrame;
            InteractiveObject* pParent;
            float LastHitTestX;
            float LastHitTestY;
            Ptr<Render::TreeNode> pRenNode;
            GeomDataType* pGeomData;
            PerspectiveDataType* pPerspectiveData;
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;

        protected:
            friend class MovieImpl;

            Ptr<Render::TreeNode> SetIndirectTransform(Render::TreeNode* pnode);
        };

        // src: PDB 1.10.155 (class, the display object)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo;

            virtual ~DisplayObject();

            Ptr<CharacterHandle> pNameHandle;
            DisplayObject* pMaskCharacter;
            ScrollRectInfo* pScrollRect;
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (class, the interactive object)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual ~InteractiveObject();

            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            Ptr<MovieDefImpl> pDefImpl;
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void (*pDisplayCallback)(void*);
            void* DisplayCallbackUserPtr;
        };

        // src: PDB 1.10.155 (class, the display list of a container: opaque, 0x30 bytes)
        class DisplayList
        {
        public:
            unsigned char unknown000[0x30];
        };

        // src: PDB 1.10.155 (class, the container display object)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual ~DisplayObjContainer();

            DisplayList mDisplayList;
            MovieDefRootNode* pRootNode;
        };

        // src: PDB 1.10.155 (enum, the play state of a timeline)
        enum PlayState
        {
            State_Playing = 0,
            State_Stopped = 1
        };

        // src: PDB 1.10.155 (class, the three-way boolean: one byte)
        class Bool3W
        {
        public:
            unsigned char Value;
        };

        // src: PDB 1.10.155 (class, the sprite: IsLevelMovie and GetLevel are plain members)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual ~Sprite();

            enum MouseState
            {
                UP = 0,
                DOWN = 1,
                OVER = 2
            };

            bool IsLevelMovie() const;
            int GetLevel() const;

            Ptr<TimelineDef> pDef;
            PlayState PlayStatePriv;
            unsigned int CurrentFrame;
            Ptr<DrawingContext> pDrawingAPI;
            Ptr<CharacterHandle> pHitAreaHandle;
            Sprite* pHitAreaHolder;
            unsigned char Flags;
            Bool3W FocusEnabled;
            MouseState MouseStatePriv;
        };

        // src: PDB 1.10.155 (DisplayObjectBase::CharToSprite: the object as a sprite when it is one, else null)
        inline Sprite* DisplayObjectBase::CharToSprite()
        {
            return IsSprite() ? (Sprite*)this : 0;
        }

        // src: PDB 1.10.155 (class, the file type constants base of the state bag: empty)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, the state bag interface)
        class StateBag : public FileTypeConstants
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
        };

        // src: PDB 1.10.155 (class, the movie: reference counted base, the state bag base at 0x10, the script root at 0x18)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, the movie implementation: the top-most root at 0x98 and the top-most level characters at 0x2900)
        class MovieImpl : public Movie
        {
        public:
            virtual MemoryHeap* GetHeap() const;

            void AddTopmostLevelCharacter(InteractiveObject* pch);

            unsigned char unknown020[0x98 - 0x20];
            Ptr<Render::TreeContainer> pTopMostRoot;
            unsigned char unknown0a0[0x2900 - 0xa0];
            ArrayLH<Ptr<InteractiveObject>, 327, ArrayDefaultPolicy> TopmostLevelCharacters;
        };

        // src: PC_PDB_2019 0x1420fbe60 (function name)
        void MovieImpl::AddTopmostLevelCharacter(InteractiveObject* pch)
        {
            if (pch->IsSprite() && pch->CharToSprite()->IsLevelMovie())
                return;

            size_t insertPos = 0;
            if (TopmostLevelCharacters.GetSize() > 0)
            {
                ArrayDH<DisplayObject*, 2, ArrayDefaultPolicy> chParents(GetHeap());
                ArrayDH<DisplayObject*, 2, ArrayDefaultPolicy> curParents(GetHeap());

                InteractiveObject* pchTopPar = 0;
                for (InteractiveObject* ppar = pch; ppar; ppar = ppar->GetParent())
                {
                    chParents.PushBack(ppar);
                    pchTopPar = ppar;
                }

                for (size_t n = TopmostLevelCharacters.GetSize(); insertPos < n; ++insertPos)
                {
                    if (TopmostLevelCharacters[insertPos] == pch)
                        return;

                    curParents.Resize(0);
                    InteractiveObject* pcurTopPar = 0;
                    for (InteractiveObject* ppar = TopmostLevelCharacters[insertPos]; ppar; ppar = ppar->GetParent())
                    {
                        curParents.PushBack(ppar);
                        pcurTopPar = ppar;
                    }

                    if (pcurTopPar == pchTopPar)
                    {
                        ptrdiff_t chParIdx = (ptrdiff_t)chParents.GetSize() - 1;
                        ptrdiff_t curParIdx = (ptrdiff_t)curParents.GetSize() - 1;
                        bool found = false, cancelIteration = false;
                        for (; chParIdx >= 0 && curParIdx >= 0; --chParIdx, --curParIdx)
                        {
                            if (chParents[chParIdx] != curParents[curParIdx])
                            {
                                if (chParents[chParIdx]->GetDepth() < curParents[curParIdx]->GetDepth())
                                    found = true;
                                else
                                    cancelIteration = true;
                                break;
                            }
                        }
                        if (found)
                            break;
                        else if (cancelIteration)
                            continue;
                    }
                    else
                    {
                        if (pcurTopPar->CharToSprite_Unsafe()->GetLevel() > pchTopPar->CharToSprite_Unsafe()->GetLevel())
                            break;
                    }
                }
            }
            TopmostLevelCharacters.InsertAt(insertPos, pch);

            Ptr<Render::TreeNode> node = pch->SetIndirectTransform(pTopMostRoot);
            if (node)
                pTopMostRoot->Insert(insertPos, node);
        }
    }
}
}   // namespace f4m_1420fbe60
