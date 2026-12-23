// src/f4staging/f4blk_142260000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422640a0
namespace f4m_1422640a0 {
// src: PC_PDB_2019 0x1422640a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class Sprite;
        class StaticTextSnapshotData;

        // src: PDB 1.10.155 (CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            inline Sprite* CharToSprite_Unsafe();
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DisplayObjContainer : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, GetTextSnapshot)
        class Sprite : public DisplayObjContainer
        {
        public:
            void GetTextSnapshot(StaticTextSnapshotData* data) const;
        };

        Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            // the caller knows this object is a sprite
            return static_cast<Sprite*>(this);
        }

        // src: PDB 1.10.155 (layout)
        class StaticTextSnapshotData
        {
            uint8_t unknown000[0x28];
        };

        namespace AS3
        {
            class Value;
            class VMAppDomain;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, Release and their helpers)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknownVirtual000();
                virtual ~RefCountBaseGC();
                virtual void unknownVirtual010();

                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }

                // a new reference marks the object in use and clears its pending-release bit
                void AddRef() const
                {
                    Increment();
                    RefCount &= ~((0x7 << 28) | 0x400000);
                }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructors, destructor, assignment, operators, AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* object) : pObject(object) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                T& operator*() const { return *pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (base, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, member, ProcessSnapshot)
                    class TextSnapshot : public fl::Object
                    {
                    public:
                        void ProcessSnapshot(Sprite* sprite) { sprite->GetTextSnapshot(&SnapshotData); }

                        uint8_t unknown030[0x10];
                        StaticTextSnapshotData SnapshotData;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members)
                    class DisplayObject : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base, textSnapshotGet)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    public:
                        void textSnapshotGet(SPtr<fl_text::TextSnapshot>& result);
                    };

                    void DisplayObjectContainer::textSnapshotGet(SPtr<fl_text::TextSnapshot>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<fl_text::TextSnapshot> ts;

                        // build a fresh snapshot object and fill it from this container's sprite
                        SPtr<AS3::Object> snapshotClass = vm.GetClass("flash.text.TextSnapshot", vm.GetCurrentAppDomain());
                        vm.ConstructInstance(ts, snapshotClass);

                        Sprite* sprite = pDispObj->CharToSprite_Unsafe();
                        ts->ProcessSnapshot(sprite);
                        result = ts;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422640a0

// @f4 0x1422646d0
namespace f4m_1422646d0 {
namespace Scaleform {
namespace GFx {
class DisplayObject;

namespace AS3 {
template <int Stat> class RefCountBaseGC {
    void* vtable;
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
    void ReleaseInternal() const;

public:
    void AddRef_Unsafe() const
    {
        ++countFlags;
        countFlags &= 0x8fbfffff;
    }
    void Release() const
    {
        if (countFlags & 0x3fffff) {
            --countFlags;
            ReleaseInternal();
        }
    }
};

class ASVM;
class Value;

namespace InstanceTraits {
class Traits {
    unsigned char traitsState[0x80];

public:
    ASVM* pVM;
};
}

class Object : public RefCountBaseGC<328> {
protected:
    InstanceTraits::Traits* pTraits;
    unsigned char objectState[0x10];
};

template <class T> class SPtr {
    T* pObject;

    void Release()
    {
        if (pObject) {
            uintptr_t address = reinterpret_cast<uintptr_t>(pObject);
            if (address & 1)
                pObject = reinterpret_cast<T*>(address - 1);
            else
                pObject->Release();
        }
    }

public:
    SPtr() : pObject(nullptr) {}
    ~SPtr() { Release(); }
    T* operator->() const { return pObject; }
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef_Unsafe();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
};

class ASVM {
    unsigned char builtinClasses[0x2e0];
    Object* TransformClass;

    bool _constructInstance(SPtr<Object>& result, Object* klass, unsigned argc, const Value* argv);

public:
    template <class T> bool ConstructTransform(SPtr<T>& result)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), TransformClass, 0, nullptr);
    }
};

namespace Instances {
namespace fl_geom {
class Transform : public Object {
public:
    GFx::DisplayObject* pDispObj;
};
}

namespace fl_display {
class DisplayObject : public Object {
    unsigned char eventDispatcherState[0x20];
    GFx::DisplayObject* pDispObj;

public:
    void transformGet(SPtr<fl_geom::Transform>& result);
};

// src: PC_PDB_2019 0x1422646d0
void DisplayObject::transformGet(SPtr<fl_geom::Transform>& result)
{
    ASVM* vm = pTraits->pVM;
    SPtr<fl_geom::Transform> transform;
    if (vm->ConstructTransform(transform))
        transform->pDispObj = pDispObj;
    result = transform;
}
}
}
}
}
}
}   // namespace f4m_1422646d0

// @f4 0x142264930
namespace f4m_142264930 {
namespace Scaleform {
namespace Render {
class Texture;
class ImageUpdateSync;
template<class T> class Matrix2x4;
template<class T> class Size { T Width, Height; };
enum ImageFormat : int;
class Image {
    int RefCount;
    Texture* pTexture;
    ImageUpdateSync* pUpdateSync;
    Matrix2x4<float>* pMatrix;
public:
    virtual ~Image();
};
class DrawableImage : public Image {
    DrawableImage* pPrev;
    DrawableImage* pNext;
    ImageFormat Format;
    Size<unsigned long> Dimensions;
    unsigned State;
    bool Transparent;
public:
    bool IsTransparent() const { return Transparent; }
};
}

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount, HashFlags, Size;
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
};
class ASString {
    ASStringNode* pNode;
public:
    ~ASString() { pNode->Release(); }
};

namespace AS3 {
class VM {
public:
    enum ErrorID { InvalidBitmapData = 2015 };
    class Error {
        ErrorID ID;
        ASString Message;
    public:
        Error(ErrorID id, VM& vm);
    };

    // Raises the AS3 ArgumentError class with the supplied error message.
    void FUN_1420d83e0(const Error& error);
};

template<int Stat> class RefCountBaseGC {
    uintptr_t CollectorAndGeneration;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    unsigned CountFlags;
public:
    virtual ~RefCountBaseGC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class SlotContainerType {
    struct Pair;
    struct NameTable;
    size_t InheritedCount;
    SlotContainerType* pParent;
    Pair* pSlots;
    size_t Size, Capacity;
    NameTable* pByName;
};
class Traits : public GASRefCountBase {
    SlotContainerType Slots;
    size_t FirstOwnSlot;
    size_t FirstOwnBinding;
    unsigned FixedMemSize;
    uint64_t Flags;
    unsigned Type;
    VM& Vm;
public:
    VM& GetVM() const { return Vm; }
};
class Object : public GASRefCountBase {
    Traits* pTraits;
public:
    VM& GetVM() const { return pTraits->GetVM(); }
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_display {
class BitmapData : public fl::Object {
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmap);
    void transparentGet(bool& result);
};

// src: PC_PDB_2019 0x142264930
void BitmapData::transparentGet(bool& result)
{
    Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image) {
        VM& vm = GetVM();
        vm.FUN_1420d83e0(VM::Error(VM::InvalidBitmapData, vm));
        return;
    }
    result = image->IsTransparent();
}
}
}
}
}
}
}   // namespace f4m_142264930

// @f4 0x142264af0
namespace f4m_142264af0 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount; // +0x08
    void Release() const;
};

namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
    ASString& operator=(const ASString& src) {
        ++src.pNode->RefCount;
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
        pNode = src.pNode;
        return *this;
    }
};

class ASStringManager {
public:
    char pad00[0x40];
    ASStringNode EmptyNode; // +0x40

    ASStringNode* CreateStringNode(const char* pstr);
    ASString CreateString(const char* pstr) {
        return ASString(CreateStringNode(pstr));
    }
    ASString CreateEmptyString() {
        return ASString(&EmptyNode);
    }
};

struct MovieDef_142264af0 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual const char* GetFileURL() const; // +0x60
};

struct DisplayObj_142264af0 : RefCountNTSImpl {
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual MovieDef_142264af0* GetMovieDef() const; // +0x210
};

struct Ptr_142264af0 {
    DisplayObj_142264af0* pObject;
    __forceinline Ptr_142264af0(const Ptr_142264af0& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
    __forceinline ~Ptr_142264af0() {
        if (pObject) {
            pObject->Release();
        }
    }
    operator DisplayObj_142264af0*() const { return pObject; }
};

struct Content_142264af0 {
    char pad00[0x60];
    Ptr_142264af0 pDispObj; // +0x60

    __forceinline Ptr_142264af0 GetDispObj() const { return pDispObj; }
};

struct StrMgrHolder_142264af0 {
    char pad00[0x208];
    ASStringManager* pStrMgr; // +0x208
};

struct VM_142264af0 {
    char pad00[0x10];
    StrMgrHolder_142264af0* pHolder; // +0x10
};

struct Traits_142264af0 {
    char pad00[0x80];
    VM_142264af0* pVM; // +0x80
};

struct LoaderInfo_142264af0 {
    char pad00[0x28];
    Traits_142264af0* pTraits;   // +0x28
    char pad30[0x30];
    Content_142264af0* pContent; // +0x60

    void urlGet_142264af0(ASString& result);
};

void LoaderInfo_142264af0::urlGet_142264af0(ASString& result) {
    if (pContent) {
        DisplayObj_142264af0* d = pContent ? static_cast<DisplayObj_142264af0*>(pContent->GetDispObj()) : 0;
        MovieDef_142264af0* md = d->GetMovieDef();
        StrMgrHolder_142264af0* h = pTraits->pVM->pHolder;
        result = h->pStrMgr->CreateString(md->GetFileURL());
        return;
    }
    result = pTraits->pVM->pHolder->pStrMgr->CreateEmptyString();
}

}
}
}   // namespace f4m_142264af0
