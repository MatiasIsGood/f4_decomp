// src/f4staging/f4blk_1420b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1420bb860
namespace f4m_1420bb860 {
// src: PDB 1.10.155 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts, base classes, virtual slots, the
// header helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class Pointee>
    class Ptr
    {
    public:
        Pointee* operator->() const { return pObject; }

    private:
        Pointee* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, constructor, destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long flags);

            ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, strlen(text), 0)); }
        };

        class MovieImpl;

        // src: PDB 1.10.155 (the destructor in slot 0, slot 60 GetStringManager, member, GetMovieImpl); the slots this
        // function does not call are named by their vtable offsets, the base class's range is a gap
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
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
            virtual ASStringManager* GetStringManager() const = 0;

            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            uint8_t unknown008[0x8];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (member, GetStringManager); the base class's range is a gap here
        class MovieImpl
        {
        public:
            ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }

        private:
            uint8_t unknown000[0x18];
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (enumerators)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (members, GetAvmObjImpl, GetMovieImpl): the Avm object sits AvmObjOffset 32-bit words into
        // the display object; the ranges this function does not touch are gaps
        class DisplayObjectBase
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

        private:
            uint8_t unknown000[0x20];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x45];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, FocusEventType)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };
        };

        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (the destructor in slot 0, slot 1); the other slots are named by their vtable offsets
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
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
        };

        // src: PDB 1.10.155 (base, virtual slot 16 OnFocus); the slots this function does not call are named by their
        // vtable offsets
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void OnFocus(InteractiveObject::FocusEventType evt, InteractiveObject* oldOrNewFocusCh,
                                 unsigned int controllerIdx, FocusMovedType) = 0;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal); the slots are named
            // by their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;
                    Decrement();
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, destructor, GetPtr, Release)
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee* GetPtr() const { return pObject; }

            private:
                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class Event : public RefCountBaseGC<328>
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class FocusEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (base, CreateFocusEventObject, Dispatch and their parameters)
                    class EventDispatcher : public RefCountBaseGC<328>
                    {
                    public:
                        SPtr<FocusEvent> CreateFocusEventObject(const ASString& type, fl_display::DisplayObject* relatedObj,
                                                                unsigned int controllerIdx, bool shiftKey = false,
                                                                unsigned int keyCode = 0);
                        bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObject);
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (base, members, GetAS3Obj, GetAS3ObjSafe, HasAS3Obj); the range this function does not
            // touch is a gap
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                // the raw pointer when there is one, else the counted one, without its not-counted bit
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (reinterpret_cast<unsigned __int64>(object) & 1)
                        object = reinterpret_cast<Instances::fl_display::DisplayObject*>(
                            reinterpret_cast<unsigned __int64>(object) - 1);
                    return object;
                }
                Instances::fl_display::DisplayObject* GetAS3ObjSafe() const { return GetAS3Obj(); }

                bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }

            protected:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases, GetIntObj, GetMovieImpl, OnFocus)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
                MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

                virtual void OnFocus(InteractiveObject::FocusEventType evt, InteractiveObject* oldOrNewFocusCh,
                                     unsigned int controllerIdx, FocusMovedType);
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj and its parameter)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            // ActionScript's focusIn or focusOut event for this object's ActionScript object, the other object of the
            // focus change related to it.
            void AvmInteractiveObj::OnFocus(InteractiveObject::FocusEventType evt, InteractiveObject* oldOrNewFocusCh,
                                            unsigned int controllerIdx, FocusMovedType)
            {
                if (HasAS3Obj())
                {
                    const char* eventName = (evt == InteractiveObject::KillFocus) ? "focusOut" : "focusIn";

                    Instances::fl_display::DisplayObject* related =
                        (oldOrNewFocusCh) ? ToAvmInteractiveObj(oldOrNewFocusCh)->GetAS3ObjSafe() : 0;

                    Instances::fl_display::DisplayObject* target = GetAS3ObjSafe();
                    SPtr<Instances::fl_events::FocusEvent> focusEvt = target->CreateFocusEventObject(
                        GetMovieImpl()->GetStringManager()->CreateConstString(eventName), related, controllerIdx);
                    target->Dispatch(focusEvt.GetPtr(), pDispObj);
                }
            }
        }
    }
}
}   // namespace f4m_1420bb860

// @f4 0x1420bba00
namespace f4m_1420bba00 {
// src: PDB 1.10.155 (function name, parameter names, the local focusEvt)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }

private:
    Owned* pObject;
    bool Owner;
};

class String;

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class, member States, the constructor from a byte, IsShiftPressed); the shift bit is
// 1 (a literal, the PDB lacks the enumerator)
class KeyModifiers
{
public:
    KeyModifiers() : States(0) {}
    // the initialized bit is 0x80 (a literal, the PDB lacks the enumerator)
    KeyModifiers(unsigned char st) : States(static_cast<unsigned char>(st | 0x80)) {}

    bool IsShiftPressed() const { return (States & 1) != 0; }

    unsigned char States;
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base)
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

namespace GFx
{
class ASStringManager;
class ASString;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);
    inline ASString CreateConstString(const char* pstr);
    inline ASString CreateString(const char* pstr, size_t length);

    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

class ASString;

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }

    ASStringNode* SubstringNode(int start, int end) const;
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

// the manager's creators, once the string class is complete
// src: PC_PDB_2019 0x14208a080 (function name)
inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

inline ASString ASStringManager::CreateString(const char* pstr, size_t length)
{
    return ASString(CreateStringNode(pstr, length));
}

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
// GetBuiltin)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

    // a built-in node holder read as the string it holds
    const ASString& GetBuiltin(Builtin type) const
    {
        return (const ASString&)GetBuiltinNodeHolder(type);
    }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

class MovieImpl;

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, slot 60 GetStringManager, CheckAvm,
// GetMovieImpl); the members after pMovieImpl are one gap; the library forces GetMovieImpl inline; the slots
// this function does not call are named by their vtable offsets
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;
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
    virtual ASStringManager* GetStringManager() const = 0;

    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

// src: PDB 1.10.155 (class, member pASMovieRoot, GetStringManager); the members before it are one gap
class MovieImpl
{
public:
    ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }

private:
    unsigned char unknown000[0x18];
    ASMovieRootBase* pASMovieRoot;
};

class InteractiveObject;
class AvmDisplayObjBase;
class EventId;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class template, slot 0)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (enumeration and its enumerators)
enum FocusMovedType
{
    GFx_FocusMovedByKeyboard = 2
};

// src: PDB 1.10.155 (struct, members PrevKeyCode, KeyCode, KeyboardIndex, KeysState, ManualFocus,
// InclFocusEnabled and Initialized); the members before them are one gap
struct ProcessFocusKeyInfo
{
    unsigned char unknown000[0x30];
    unsigned long PrevKeyCode;
    unsigned long KeyCode;
    unsigned char KeyboardIndex;
    unsigned char KeysState;
    bool ManualFocus;
    bool InclFocusEnabled;
    bool Initialized;
    unsigned char unknown03d[3];
};

// src: PDB 1.10.155 (class, bases, members pASRoot, pParent and Flags, the interactive-object flag mask, the slot
// GetVisible, GetParent, GetASMovieRoot, IsInteractiveObject); the other members are gaps
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
protected:
    enum FlagMasks
    {
        Mask_InteractiveObject = 0x80
    };

public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknownVirtual040();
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
    virtual bool GetVisible() const;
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

    InteractiveObject* GetParent() const { return pParent; }

    bool IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }

    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

    // the Avm object sits AvmObjOffset 32-bit words into the display object
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
    }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned char unknown030[8];
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// src: PDB 1.10.155 (class, base, its slots, GetMovieImpl); the members are one gap
class DisplayObject : public DisplayObjectBase
{
public:
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    unsigned char unknown070[0x20];
};

// src: PDB 1.10.155 (class, base, member Flags, slots, CheckAdvanceStatus, PropagateNoAdvanceGlobalFlag, the
// enumerators of the advance and play-list flags, their accessors, AddToOptimizedPlayList, ModifyOptimizedPlayList);
// the other members are gaps
class InteractiveObject : public DisplayObject
{
public:
    // src: PDB 1.10.155 (enumeration FocusEventType and its enumerators)
    enum FocusEventType
    {
        KillFocus = 0,
        SetFocus = 1
    };

    enum FlagMasks
    {
        Mask_NoAdvanceGlobal = 8,
        Mask_OptAdvList = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000
    };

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
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual int CheckAdvanceStatus(bool);
    virtual void PropagateNoAdvanceGlobalFlag();

    void SetNoAdvanceGlobalFlag(bool v = true) { (v) ? Flags |= Mask_NoAdvanceGlobal : Flags &= (~Mask_NoAdvanceGlobal); }
    bool IsNoAdvanceGlobalFlagSet() const { return (Flags & Mask_NoAdvanceGlobal) != 0; }

    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

    // the object enters or leaves the optimized play list as its advance status says
    void ModifyOptimizedPlayList()
    {
        switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
        {
        case 1:
            AddToOptimizedPlayList();
            break;
        case -1:
            MarkToRemoveFromOptimizedPlayList();
            break;
        }
    }

    void AddToOptimizedPlayList();

protected:
    unsigned char unknown090[0x28];
    unsigned long Flags;
    unsigned char unknown0bc[0x1c];
};

// src: PDB 1.10.155 (class, the first twelve slots)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* ToAvmButttonBase() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual const char* GetAbsolutePath(String*) const = 0;
    virtual bool HasEventHandler(const EventId&) const = 0;
    virtual bool OnEvent(const EventId&) = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
};

// src: PDB 1.10.155 (class, base, virtual slots ActsAsButton to IsTabable); the slots this function does not
// call are named by their vtable offsets
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
};

namespace AS3
{
class VMAppDomain;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a pointer,
// operator*, operator->, GetPtr, SetPtr, the destructor); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    ~SPtr() { Release(); }

    SPtr& operator=(Pointee* newObject)
    {
        return SetPtr(newObject);
    }

    Pointee& operator*() const { return *pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }
    Pointee* GetPtr() const { return pObject; }

    SPtr& SetPtr(Pointee* newPtr)
    {
        if (newPtr != pObject)
        {
            if (newPtr)
                newPtr->AddRef();
            Release();
            pObject = newPtr;
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class, base); the members are one gap
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (enumeration and the enumerators of the event names this text uses)
enum BuiltinType
{
    AS3Builtin_added = 29,
    AS3Builtin_addedToStage = 30
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, member HandleException, IsException); the members around it are gaps
class VM
{
public:
    bool IsException() const { return HandleException; }

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0x227];
};

// src: PDB 1.10.155 (class, base)
class Class : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};
}

namespace fl_display
{
class DisplayObject;
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
class Event : public fl::Object
{
public:
    ASString Type;
    SPtr<fl::Object> CurrentTarget;
    SPtr<fl::Object> Target;
    unsigned int Phase;
    bool Bubbles : 1;
    bool Cancelable : 1;
    bool DefaultPrevented : 1;
    bool PropagationStopped : 1;
    bool ImmPropagationStopped : 1;
    bool WasDispatched : 1;
    unsigned char unknown05d[3];

    bool IsDefaultPrevented() const { return DefaultPrevented; }
};

class FocusEvent;

// src: PDB 1.10.155 (class, base, CreateEventObject, Dispatch); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    SPtr<Event> CreateEventObject(const ASString&, bool, bool);
    SPtr<FocusEvent> CreateFocusEventObject(const ASString& type, fl_display::DisplayObject* relatedObj,
                                            unsigned int controllerIdx, bool shiftKey = false,
                                            unsigned int keyCode = 0);

    bool Dispatch(Event*, GFx::DisplayObject*);

    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base); the members are one gap
class DisplayObject : public fl_events::EventDispatcher
{
public:
    unsigned char unknown058[0x18];
};

// src: PDB 1.10.155 (class, base)
class InteractiveObject : public DisplayObject
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members ShiftKey, KeyCode and RelatedObj)
class FocusEvent : public Event
{
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
};
}
}

namespace Classes
{
namespace fl_events
{
// src: PDB 1.10.155 (class, base, CreateEventObject)
class EventDispatcher : public Class
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString&, bool, bool);
};
}
}

// src: PDB 1.10.155 (class, base, member EventDispatcherClass); the members around it are gaps
class ASVM : public VM
{
public:
    unsigned char unknown2d0[0xd8];
    SPtr<Class> EventDispatcherClass;
    unsigned char unknown3b0[0x18];
};

// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM, CreateEventObject); the
// members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};

// src: PC_PDB_2019 0x14208a340 (function name, parameter names)
// @f4-second-body 0x14208a340
// The machine is checked first; the event class of the movie's virtual machine then makes the event
SPtr<Instances::fl_events::Event> MovieRoot::CreateEventObject(const ASString& type, bool bubbles, bool cancelable)
{
    CheckAvm();
    Classes::fl_events::EventDispatcher& dispatcherClass =
        static_cast<Classes::fl_events::EventDispatcher&>(*GetAVM()->EventDispatcherClass.GetPtr());
    return dispatcherClass.CreateEventObject(type, bubbles, cancelable);
}

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the slots PropagateEvent and OnAdded, GetDispObj, GetAS3Root, GetAS3Obj, GetAVM, IsStageAccessible,
// SetAS3ObjCollectible); the slots before PropagateEvent are unnamed
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool = true);
    virtual void OnAdded(bool byTimeline);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    Instances::fl_display::DisplayObject* GetAS3ObjSafe() const { return GetAS3Obj(); }

    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }

    ASVM* GetAVM();
    bool IsStageAccessible() const;

private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;

private:
    // the script object is held strongly from now on
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
    {
        pAS3CollectiblePtr = p;
        pAS3RawPtr = 0;
    }
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PDB 1.10.155 (GetAS3Obj); the library defines it force-inlined after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;

    holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();

    if (holder.bits & 1)
        holder.bits -= 1;

    return holder.ptr;
}

// src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags, GetIntObj, GetMovieImpl, OnFocusChange)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
    MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

    bool OnFocusChange(InteractiveObject* toBeFocused, unsigned int controllerIdx, FocusMovedType fmt,
                       ProcessFocusKeyInfo* pfocusKeyInfo);

    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (ToAvmInteractiveObj and its parameter)
inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (!po)
        return 0;

    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

// src: PDB 1.10.155 (function name, parameter names, the local focusEvt)
// written after the Scaleform GFx 4.3 source
// The focus change is reported to the script object of this object, with the other object of the change as
// the related object; the event can be cancelled, and a keyboard change carries the key and its shift state
bool AvmInteractiveObj::OnFocusChange(InteractiveObject* toBeFocused, unsigned int controllerIdx,
                                      FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo)
{
    const char* eventName = (fmt == GFx_FocusMovedByKeyboard) ? "keyFocusChange" : "mouseFocusChange";

    if (HasAS3Obj())
    {
        Instances::fl_display::DisplayObject* related =
            toBeFocused ? ToAvmInteractiveObj(toBeFocused)->GetAS3ObjSafe() : 0;

        Instances::fl_display::DisplayObject* target = GetAS3ObjSafe();
        SPtr<Instances::fl_events::FocusEvent> focusEvt = target->CreateFocusEventObject(
            GetMovieImpl()->GetStringManager()->CreateConstString(eventName), related, controllerIdx);

        focusEvt->Cancelable = true;
        if (fmt == GFx_FocusMovedByKeyboard)
        {
            focusEvt->KeyCode = pfocusKeyInfo->KeyCode;
            focusEvt->ShiftKey = KeyModifiers(pfocusKeyInfo->KeysState).IsShiftPressed();
        }

        target->Dispatch(focusEvt.GetPtr(), pDispObj);
        return !focusEvt->IsDefaultPrevented();
    }

    return true;
}
}
}
}
}   // namespace f4m_1420bba00
