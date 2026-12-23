// src/f4staging/f4blk_142100000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142108af0
namespace f4m_142108af0 {
// src: PC_PDB_2019 0x142108af0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the key modifier states of an event)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

        unsigned char States;
    };

    // src: PDB 1.10.155 (class, the reference count core: the count at 0x8)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count base: AddRef and Release are plain members)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
        void Release();
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (class, the heap interface: the virtual Free slot; the earlier slots are the heap's own)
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
        virtual void* Alloc(size_t size, const void* info) = 0;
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
    };

    // src: PDB 1.10.155 (class template, the base of the library's heap-allocated classes: the delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, the atomic value base: the volatile value)
    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    // src: PDB 1.10.155 (class template, the atomic integer)
    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    };

    // src: PDB 1.10.155 (class template, the smart pointer)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT& robj) : pObject(&robj) {}
        Ptr(ObjT* pobj) : pObject(pobj)
        {
            if (pobj)
                pobj->AddRef();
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

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the local-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    public:
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) T; }

        static void ConstructArray(void* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i)
                Construct(static_cast<T*>(p) + i);
        }

        static void DestructArray(T* p, size_t count)
        {
            p += count - 1;
            for (size_t i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class T, int Tag>
    struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data: Resize constructs the new elements)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef ArrayDataBase<T, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (struct template, the array data that copy-constructs from a default value)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataCC : ArrayDataBase<T, AllocT, PolicyT>
    {
        T DefaultValue;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        size_t GetSize() const { return Data.Size; }
        void Clear() { Data.Resize(0); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class T, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, the default-value array)
    template <class T, int Tag, class PolicyT>
    class ArrayCC : public ArrayBase<ArrayDataCC<T, AllocatorLH<T, Tag>, PolicyT> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (flag set helper of the library)
        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (3-way flag set helper of the library: two bits at the shift)
        template <unsigned bitShift, class T>
        inline void G_Set3WayFlag(T& value, int state)
        {
            value = (value & (~(3U << bitShift))) | (unsigned)((state & 3) << bitShift);
        }

        // src: PDB 1.10.155 (struct, the string node: the count at 0x18)
        struct ASStringNode
        {
            void ReleaseNode();

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            unsigned char unknown000[0x18];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, the holder of the string node)
        class ASStringNodeHolder
        {
        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, the constant string)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, the script string: the destructor releases the node)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, the event base: Type and Modifiers)
        class Event : public NewOverrideBase<2>
        {
        public:
            enum EventType
            {
                Unknown = 0,
                DoShowMouse = 0x15,
                DoSetMouseCursor = 0x17
            };

            Event(EventType eventType = Unknown) { Type = eventType; }

            EventType Type;
            KeyModifiers Modifiers;
        };

        // src: PDB 1.10.155 (class, the mouse cursor event)
        class MouseCursorEvent : public Event
        {
        public:
            enum CursorShapeType
            {
                ARROW = 0
            };

            MouseCursorEvent(EventType eventType, unsigned mouseIndex)
                : Event(eventType), mCursorShape(ARROW), MouseIndex(mouseIndex)
            {
            }

            MouseCursorEvent(CursorShapeType cursorShape, unsigned mouseIndex)
                : Event(Event::DoSetMouseCursor), mCursorShape(cursorShape), MouseIndex(mouseIndex)
            {
            }

            unsigned mCursorShape;
            unsigned MouseIndex;
        };

        // src: PDB 1.10.155 (class, the state base: the type code at 0x10)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            StateType SType;
        };

        class Movie;

        // src: PDB 1.10.155 (class, the user event handler state: HandleEvent is its first virtual)
        class UserEventHandler : public State
        {
        public:
            virtual void HandleEvent(Movie* pmovie, const Event& event) = 0;
        };

        // src: PDB 1.10.155 (class, the IME manager: IsMovieActive and SetActiveMovie)
        class IMEManagerBase : public State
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
            virtual void SetActiveMovie(Movie* pmovie);
            virtual bool IsMovieActive(Movie* pmovie) const;
        };

        // src: PDB 1.10.155 (class, the IME candidate list style: heap allocated, plain data of 0x2c bytes)
        class IMECandidateListStyle : public NewOverrideBase<327>
        {
        public:
            unsigned long unknown000[11];
        };

        // src: PDB 1.10.155 (class, the state bag interface: GetStateAddRef is its fourth virtual; GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *(IMEManagerBase*)GetStateAddRef(State::State_IMEManager);
            }
        };

        // src: PDB 1.10.155 (class, the keyboard state of one keyboard: size 0x688)
        class KeyboardState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x688];
        };

        // src: PDB 1.10.155 (class, the mouse state of one mouse: size 0x50)
        class MouseState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x50];
        };

        class ResourceLibBase;

        // src: PDB 1.10.155 (class, the shared resource: Release and AddRef are out of line)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();

            void AddRef();
            void Release();

            AtomicInt<long> RefCount;
            ResourceLibBase* pLib;
        };

        // src: PDB 1.10.155 (class, the movie definition base: a Resource and a StateBag)
        class MovieDef : public Resource, public StateBag
        {
        };

        // src: PDB 1.10.155 (class, the movie definition implementation)
        class MovieDefImpl : public MovieDef
        {
        };

        // src: PDB 1.10.155 (class, the interactive object: GetResourceMovieDef is its 67th virtual)
        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();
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
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual MovieDefImpl* GetResourceMovieDef() const;

            void Release();
        };

        // src: PDB 1.10.155 (class, the script root: ForceCollect, Init and Shutdown are called)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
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
            virtual void ForceCollect(unsigned int flags);
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual bool Init(MovieDefImpl* pmovieDef);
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
            virtual void Shutdown();
        };

        // src: PDB 1.10.155 (class, the queued load entry: the next pointer at 0x8)
        class LoadQueueEntry : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntry();

            LoadQueueEntry* pNext;
        };

        // src: PDB 1.10.155 (class, the queued threaded load entry: the next pointer at 0x8)
        class LoadQueueEntryMT : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntryMT();
            virtual bool LoadFinished() = 0;
            virtual bool IsPreloadingFinished();

            void Cancel();

            LoadQueueEntryMT* pNext;
        };

        // src: PDB 1.10.155 (class, the movie: reference counted base, the state bag base at 0x10, the script root at 0x18)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            enum GCFlags
            {
                GCF_Quick = 0,
                GCF_Medium = 1,
                GCF_Full = 2
            };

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
            virtual void Restart(bool advance0);
            virtual float Advance(float deltaT, unsigned frameCatchUpCount = 2, bool capture = true);

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (struct, the return value holder: the character buffer and the string array)
        struct ReturnValueHolder : public NewOverrideBase<323>
        {
            ~ReturnValueHolder()
            {
                if (CharBuffer)
                    Memory::Free(CharBuffer);
            }

            char* CharBuffer;
            unsigned int CharBufferSize;
            ArrayCC<ASString, 323, ArrayDefaultPolicy> StringArray;
            unsigned int StringArrayPos;
        };

        // src: PDB 1.10.155 (class, members MovieLevels, the load queues, the mouse and keyboard states, Flags, Flags2)
        class MovieImpl : public Movie
        {
        public:
            struct LevelInfo
            {
                int Level;
                Ptr<InteractiveObject> pSprite;
            };

            enum
            {
                Flag_OptimizedAdvanceListInvalid = 0x080000,
                Flag2_Restarting = 0x0004,
                Shift_DisableFocusAutoRelease = 22,
                Shift_AlwaysEnableFocusArrowKeys = 24,
                Shift_AlwaysEnableKeyboardPress = 26,
                Shift_DisableFocusRolloverEvent = 28,
                Shift_DisableFocusKeys = 30
            };

            virtual void Restart(bool advance0);

            void ProcessUnloadQueue();
            bool ReleaseLevelMovie(int level);
            void ClearIndirectTransformPairs();
            void ResetFocusStates();

            void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); }

            void ResetMouseState()
            {
                for (unsigned i = 0; i < sizeof(mMouseState) / sizeof(mMouseState[0]); ++i)
                {
                    mMouseState[i].ResetState();
                }
            }

            void ResetKeyboardState()
            {
                for (unsigned i = 0; i < sizeof(KeyboardStates) / sizeof(KeyboardStates[0]); ++i)
                {
                    KeyboardStates[i].ResetState();
                }
            }

            LoadQueueEntry* pLoadQueueHead;
            unsigned char unknown028[0x50 - 0x28];
            InteractiveObject* pMainMovie;
            ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
            unsigned char unknown070[0x228 - 0x70];
            Ptr<UserEventHandler> pUserEventHandler;
            unsigned char unknown230[0x21d0 - 0x230];
            MouseState mMouseState[1];
            unsigned int MouseCursorCount;
            unsigned char unknown2224[0x2230 - 0x2224];
            KeyboardState KeyboardStates[1];
            ReturnValueHolder* pRetValHolder;
            unsigned char unknown28c0[0x2f64 - 0x28c0];
            bool FocusRectChanged;
            InteractiveObject* pPlayListHead;
            InteractiveObject* pPlayListOptHead;
            unsigned char unknown2f78[0x2f80 - 0x2f78];
            unsigned long Flags;
            unsigned long Flags2;
            IMECandidateListStyle* pIMECandidateListStyle;
            LoadQueueEntryMT* pLoadQueueMTHead;
        };

        // src: PC_PDB_2019 0x142108af0 (function name)
        void MovieImpl::Restart(bool advance0)
        {
            if (pMainMovie)
            {
                G_SetFlag<Flag2_Restarting>(Flags2, true);
                ProcessUnloadQueue();

                Ptr<MovieDefImpl> rootMovieDef = pMainMovie->GetResourceMovieDef();

                int levelIndex;
                for (levelIndex = (int)MovieLevels.GetSize() - 1; levelIndex >= 0; levelIndex--)
                    ReleaseLevelMovie(levelIndex);
                MovieLevels.Clear();

                LoadQueueEntryMT* mtEntry = pLoadQueueMTHead;
                unsigned mtCount = 0;
                while (mtEntry)
                {
                    mtCount++;
                    mtEntry->Cancel();
                    mtEntry = mtEntry->pNext;
                }
                unsigned mtDoneCount = 0;
                while (mtCount > mtDoneCount)
                {
                    mtDoneCount = 0;
                    mtEntry = pLoadQueueMTHead;
                    while (mtEntry)
                    {
                        if (mtEntry->LoadFinished())
                            mtDoneCount++;
                        mtEntry = mtEntry->pNext;
                    }
                }

                while (pLoadQueueHead)
                {
                    LoadQueueEntry* entry = pLoadQueueHead;
                    pLoadQueueHead = entry->pNext;
                    delete entry;
                }
                while (pLoadQueueMTHead)
                {
                    LoadQueueEntryMT* entryMT = pLoadQueueMTHead;
                    pLoadQueueMTHead = entryMT->pNext;
                    delete entryMT;
                }
                pLoadQueueHead = 0;
                pLoadQueueMTHead = 0;

                InvalidateOptAdvanceList();
                pPlayListHead = pPlayListOptHead = 0;

                bool imeWasActive = false;

                Ptr<IMEManagerBase> imeManager = GetIMEManager();
                if (imeManager)
                {
                    if (imeManager->IsMovieActive(this))
                    {
                        imeWasActive = true;
                        imeManager->SetActiveMovie(0);
                    }
                }

                delete pIMECandidateListStyle;
                pIMECandidateListStyle = 0;

                pASMovieRoot->Shutdown();
                ClearIndirectTransformPairs();

                delete pRetValHolder;
                pRetValHolder = 0;

                ResetFocusStates();

                G_Set3WayFlag<Shift_DisableFocusAutoRelease>(Flags, 0);
                G_Set3WayFlag<Shift_AlwaysEnableFocusArrowKeys>(Flags, 0);
                G_Set3WayFlag<Shift_AlwaysEnableKeyboardPress>(Flags, 0);
                G_Set3WayFlag<Shift_DisableFocusRolloverEvent>(Flags, 0);
                G_Set3WayFlag<Shift_DisableFocusKeys>(Flags, 0);
                ResetMouseState();

                pASMovieRoot->ForceCollect(Movie::GCF_Full);

                G_SetFlag<Flag2_Restarting>(Flags2, false);
                pASMovieRoot->Init(rootMovieDef);

                if (!pMainMovie)
                {
                    return;
                }

                if (pUserEventHandler)
                {
                    for (unsigned i = 0; i < MouseCursorCount; ++i)
                    {
                        pUserEventHandler->HandleEvent(this, MouseCursorEvent(Event::DoShowMouse, i));
                        pUserEventHandler->HandleEvent(this, MouseCursorEvent(MouseCursorEvent::ARROW, i));
                    }
                }

                FocusRectChanged = true;

                ResetKeyboardState();

                if (imeWasActive)
                    imeManager->SetActiveMovie(this);

                if (advance0)
                    Advance(0.0f, 0);

                pASMovieRoot->ForceCollect(Movie::GCF_Full);
            }
        }
    }
}
}   // namespace f4m_142108af0

// @f4 0x142108fa0
namespace f4m_142108fa0 {
// Releases an interface obtained from the input service.
void FUN_14210ec90(void* pInterface);

namespace Scaleform {
namespace GFx {

// Interface returned by the input service for accelerometer devices.
class AccelerometerInterface {
public:
    virtual void reservedVirtual0() = 0;
    virtual void reservedVirtual1() = 0;
    virtual void reservedVirtual2() = 0;
    virtual void reservedVirtual3() = 0;
    virtual void reservedVirtual4() = 0;
    virtual void ApplyInterval(int accelerometerId, int interval) = 0;
};

// Owning handle for an accelerometer interface: the held reference is released
// when the handle leaves its scope.
class InterfacePtr {
public:
    AccelerometerInterface* pInterface;

    InterfacePtr(AccelerometerInterface* pValue) : pInterface(pValue) {}
    ~InterfacePtr() { if (pInterface) FUN_14210ec90(pInterface); }

    operator bool() const { return pInterface != 0; }
    AccelerometerInterface* operator->() const { return pInterface; }
};

// The input service is embedded in the movie at offset 0x10.
class InputService {
public:
    virtual void reservedVirtual0() {}
    virtual void reservedVirtual1() {}
    virtual void reservedVirtual2() {}
    virtual AccelerometerInterface* GetAccelerometerInterface(int sensorType) { return 0; }
};

class MovieImpl {
    char reserved[0x10];
    InputService inputService;

public:
    void SetAccelerometerInterval(int accelerometerId, int interval);
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142108fa0
void Scaleform::GFx::MovieImpl::SetAccelerometerInterval(int accelerometerId, int interval)
{
    InterfacePtr pAccelerometer(inputService.GetAccelerometerInterface(10));
    if (pAccelerometer)
        pAccelerometer->ApplyInterval(accelerometerId, interval);
}
}   // namespace f4m_142108fa0
