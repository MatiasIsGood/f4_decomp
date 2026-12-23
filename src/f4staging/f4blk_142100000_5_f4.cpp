// src/f4staging/f4blk_142100000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142105f20
namespace f4m_142105f20 {
// src: PC_PDB_2019 0x142105f20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        int RefCount;
    };

    // src: PDB 1.10.155 (members, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (members, IsAlive, Release)
    class WeakPtrProxy
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        void Release()
        {
            if (--RefCount == 0)
            {
                DAT_146577eb0->Free(this);
            }
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class T> class Ptr;
    template <class T> class WeakPtr;

    template <>
    class Ptr<WeakPtrProxy>
    {
    public:
        operator WeakPtrProxy*() const { return pObject; }
        WeakPtrProxy* operator->() const { return pObject; }
        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        WeakPtrProxy* pObject;
    };

    // src: PDB 1.10.155 (member, constructors)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char states) : States(states | 0x80) {}

        unsigned char States;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        struct ProcessFocusKeyInfo;

        // src: PDB 1.10.155 (header helpers G_Get3WayFlag, G_Is3WayFlagTrue)
        template <unsigned long Position> int G_Get3WayFlag(unsigned long value);
        template <unsigned long Position> bool G_Is3WayFlagTrue(unsigned long value);

        template <>
        inline int G_Get3WayFlag<30>(unsigned long value)
        {
            unsigned long state = (value >> 30) & 3;
            return state == 3 ? -1 : int(state);
        }

        template <>
        inline bool G_Is3WayFlagTrue<30>(unsigned long value)
        {
            return G_Get3WayFlag<30>(value) == 1;
        }

        // src: PDB 1.10.155 (enum values)
        class Event
        {
        public:
            enum EventType
            {
                KeyDown = 5,
                KeyUp = 6
            };
        };

        // src: PDB 1.10.155 (members, IdCode, constructor, ConvertKeyCodeToAscii)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80
            };

            EventId(unsigned long id, unsigned long keyCode, unsigned char asciiCode, unsigned long wideCode,
                    unsigned char keyboard)
                : Id(id), WcharCode(wideCode), KeyCode(keyCode), AsciiCode(asciiCode), RollOverCnt(0),
                  KeyboardIndex(keyboard), MouseWheelDelta(0)
            {
            }

            unsigned char ConvertKeyCodeToAscii() const;

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            unsigned char AsciiCode;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char KeyboardIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetKeyEntry)
        class InputEventsQueueEntry
        {
        public:
            struct KeyEntry
            {
                unsigned long WcharCode;
                unsigned long Code;
                unsigned char AsciiCode;
                unsigned char KeysState;
                unsigned char KeyboardIndex;
                bool KeyIsDown;
            };

            union Entry
            {
                KeyEntry keyEntry;
                uint8_t unknown000[0x48];
            };

            const KeyEntry& GetKeyEntry() const { return u.keyEntry; }

            uint8_t unknown000[0x8];
            Entry u;
        };

        // src: PDB 1.10.155 (base, slots)
        class InteractiveObject : public RefCountWeakSupportImpl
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
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual bool OnCharEvent(unsigned long wideCode, unsigned int keyboard);
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void PropagateKeyEvent(const EventId& id, int* keyMask);
        };
    }

    template <>
    class Ptr<GFx::InteractiveObject>
    {
    public:
        Ptr(GFx::InteractiveObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other) : pObject(other.pObject)
        {
            if (pObject)
            {
                pObject->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::InteractiveObject*() const { return pObject; }
        GFx::InteractiveObject* operator->() const { return pObject; }

        GFx::InteractiveObject* pObject;
    };

    // src: PDB 1.10.155 (member, conversion to Ptr, GetObjectThroughProxy)
    template <>
    class WeakPtr<GFx::InteractiveObject>
    {
    public:
        operator Ptr<GFx::InteractiveObject>() const { return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy()); }

    private:
        GFx::InteractiveObject* GetObjectThroughProxy() const
        {
            GFx::InteractiveObject* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<GFx::InteractiveObject*>(pProxy->pObject);
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

    public:
        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (NotifyListeners)
        class KeyboardState
        {
        public:
            void NotifyListeners(InteractiveObject* character, const EventId& id, int keyMask) const;

            uint8_t unknown000[0x688];
        };

        // src: PDB 1.10.155 (slots)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountImpl, public StateBag
        {
        public:
            uint8_t unknown018[0x8];
        };

        // src: PDB 1.10.155 (base, members, LevelInfo, GetKeyboardState, GetFocusGroup, IsDisableFocusKeys)
        class MovieImpl : public Movie
        {
        public:
            struct LevelInfo
            {
                int Level;
                Ptr<InteractiveObject> pSprite;
            };

            void ProcessKeyboard(const InputEventsQueueEntry* qe, ProcessFocusKeyInfo* focusKeyInfo);
            void ProcessFocusKey(Event::EventType event, const InputEventsQueueEntry::KeyEntry& keyEntry,
                                 ProcessFocusKeyInfo* focusKeyInfo);

            KeyboardState* GetKeyboardState(unsigned int keyboardIndex)
            {
                if (keyboardIndex < 1)
                {
                    return &KeyboardStates[keyboardIndex];
                }
                return 0;
            }

            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            bool IsDisableFocusKeys() const { return G_Is3WayFlagTrue<30>(Flags); }

            uint8_t unknown020[0x30];
            InteractiveObject* pMainMovie;
            ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
            uint8_t unknown070[0x21c0];
            KeyboardState KeyboardStates[1];
            uint8_t unknown28b8[0x98];
            FocusGroupDescr FocusGroups[16];
            uint8_t unknown2f50[0x4];
            unsigned char FocusGroupIndexes[16];
            uint8_t unknown2f64[0x1c];
            unsigned long Flags;
        };

        void MovieImpl::ProcessKeyboard(const InputEventsQueueEntry* qe, ProcessFocusKeyInfo* focusKeyInfo)
        {
            int keyMask = 0;
            const InputEventsQueueEntry::KeyEntry& key = qe->GetKeyEntry();

            if (key.Code != 0)
            {
                EventId::IdCode code;
                Event::EventType type;
                if (key.KeyIsDown)
                {
                    code = EventId::Event_KeyDown;
                    type = Event::KeyDown;
                }
                else
                {
                    code = EventId::Event_KeyUp;
                    type = Event::KeyUp;
                }

                EventId eventId(static_cast<unsigned char>(code), key.Code, key.AsciiCode, key.WcharCode,
                                key.KeyboardIndex);
                eventId.KeysState = key.KeysState;
                if (!key.AsciiCode)
                {
                    eventId.AsciiCode = eventId.ConvertKeyCodeToAscii();
                }

                for (unsigned int level = static_cast<unsigned int>(MovieLevels.GetSize()); level > 0; --level)
                {
                    MovieLevels[level - 1].pSprite->PropagateKeyEvent(eventId, &keyMask);
                }

                const KeyboardState* keyboard = GetKeyboardState(key.KeyboardIndex);
                keyboard->NotifyListeners(pMainMovie, eventId, keyMask);

                if (!IsDisableFocusKeys())
                {
                    ProcessFocusKey(type, key, focusKeyInfo);
                }
            }
            else if (key.WcharCode != 0)
            {
                FocusGroupDescr& group = GetFocusGroup(key.KeyboardIndex);
                Ptr<InteractiveObject> focused = group.LastFocused;
                if (focused)
                {
                    focused->OnCharEvent(key.WcharCode, key.KeyboardIndex);
                }
            }
        }
    }
}
}   // namespace f4m_142105f20
