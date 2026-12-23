// src/f4staging/f4blk_142250000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142251ce0
namespace f4m_142251ce0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo {
    AllocInfo(unsigned int statId) : StatId(statId) {}
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo* info);  // 70
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

namespace Render {
    class ImageBase;
    class DrawableImage;
}

template <class C>
class Ptr {
public:
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }

    // Takes ownership of a newly created object (no AddRef).
    void SetPtr(C* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
    }

    C* pObject;
};

namespace GFx {

    class Resource {
    public:
        enum ResourceUse { Use_None = 0, Use_Bitmap = 1 };

        void* operator new(UPInt size, const void* paddr)
        {
            AllocInfo info(2);
            return DAT_146577eb0->AllocAutoHeap(paddr, size, &info);
        }
        void operator delete(void* p, const void* paddr);

        void Release();

        void* pVtable;   // 00 (vtable kept opaque: no virtual calls here)
        char pad08[0x18 - 0x08];
    };

    class ImageResource : public Resource {
    public:
        ImageResource(Render::ImageBase* pimage, ResourceUse use);

        Render::ImageBase* pImage;  // 18
        char pad20[0x68 - 0x20];
    };

    namespace AS3 {
        namespace Instances {
            namespace fl {
                class Object {
                public:
                    char pad00[0x40];
                };
            }

            namespace fl_display {
                class BitmapData : public fl::Object {
                public:
                    ImageResource* GetImageResource();
                    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

                    Ptr<ImageResource> pImageResource;  // 40
                    Ptr<Render::ImageBase> pImage;      // 48
                };
            }
        }
    }
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142251ce0
ImageResource* AS3::Instances::fl_display::BitmapData::GetImageResource()
{
    if (!pImageResource) {
        if (!pImage)
            getDrawableImageFromBitmapData(this);
        if (pImage) {
            ImageResource* pres = new (pImage.GetPtr()) ImageResource(pImage, Resource::Use_Bitmap);
            pImageResource.SetPtr(pres);
            return pres;
        }
        return 0;
    }
    return pImageResource;
}
}   // namespace f4m_142251ce0

// @f4 0x142251d90
namespace f4m_142251d90 {
// src: PC_PDB_2019 0x142251d90 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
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
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, member NullStringNode, GetEmptyStringNode); the members before it are one gap
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &NullStringNode; }

        private:
            unsigned char unknown000[0x40];
            ASStringNode NullStringNode;
        };

        // src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        // src: PDB 1.10.155 (struct, the scene record of a movie definition: used by pointer only)
        class MovieDataDef
        {
        public:
            struct SceneInfo;
        };

        // src: PDB 1.10.155 (class, the display object of a sprite: its virtual table up to GetLabeledFrame; the slots before are named by their offset)
        class Sprite
        {
        public:
            virtual ~Sprite();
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
        virtual void unknownVirtual238();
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
        virtual void unknownVirtual338();
        virtual void unknownVirtual340();
        virtual void unknownVirtual348();
        virtual void unknownVirtual350();
            virtual unsigned unknownVirtual358();
            virtual bool GetLabeledFrame(const char* plabel, unsigned* frameNumber, bool translateNumbers);
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the first and the last built-in string: the count only)
            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, GetPtr,
            // AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;
            class CheckResult;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing, the destructor, the kind enumerators, GetKind, the kind
            // tests, AsString, Convert2String, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsUndefined(const KindType k) { return k == kUndefined; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }

                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

                ASString AsString() const { return ASString(value.VS._1.VStr); }

                CheckResult Convert2String(ASString& result) const;

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, the conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() {}
                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members StringManagerRef, GetStringManager, ThrowArgumentError (called as
            // FUN_1420d83e0, the map has no name for it)); the members between are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the two scene and frame label errors)
                enum ErrorID
                {
                    eSceneNotFound = 2108,
                    eFrameLabelNotFoundInScene = 2109
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void FUN_1420d83e0(const Error& e);

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, members up to the frame script (one gap), GetSceneInfo,
                    // GetSceneInfoByName, GetLabeledFrame)
                    class MovieClip : public Object
                    {
                    public:
                        const MovieDataDef::SceneInfo* GetSceneInfo(unsigned frameNumber) const;
                        const MovieDataDef::SceneInfo* GetSceneInfoByName(const ASString& name) const;

                    protected:
                        bool GetLabeledFrame(Sprite* spr, const Value& frame, const Value& scene, unsigned* targetFrame);

                    private:
                        unsigned char unknown038[0x58];
                    };

                    // written after the Scaleform GFx 4.3 source: finds the frame the label names in the sprite, then
                    // checks it lies in the scene the caller named (a scene that does not exist, or a label outside it,
                    // throws an argument error) or, with no scene named, in the sprite's current scene
                    bool MovieClip::GetLabeledFrame(Sprite* spr, const Value& frame, const Value& scene, unsigned* targetFrame)
                    {
                        spr->GetLabeledFrame(frame.AsString().ToCStr(), targetFrame, true);
                        if (!scene.IsNull() && !scene.IsUndefined())
                        {
                            ASString sceneName = GetVM().GetStringManager().CreateEmptyString();
                            scene.Convert2String(sceneName).DoNotCheck();

                            const MovieDataDef::SceneInfo* sceneInfo = GetSceneInfoByName(sceneName);
                            if (!sceneInfo)
                            {
                                GetVM().FUN_1420d83e0(VM::Error(VM::eSceneNotFound, GetVM()));
                                return false;
                            }
                            const MovieDataDef::SceneInfo* targetSceneInfo = GetSceneInfo(*targetFrame);
                            if (sceneInfo != targetSceneInfo)
                            {
                                GetVM().FUN_1420d83e0(VM::Error(VM::eFrameLabelNotFoundInScene, GetVM()));
                                return false;
                            }
                        }
                        else
                        {
                            const MovieDataDef::SceneInfo* curSceneInfo = GetSceneInfo(spr->unknownVirtual358());
                            if (curSceneInfo)
                            {
                                const MovieDataDef::SceneInfo* targetSceneInfo = GetSceneInfo(*targetFrame);
                                if (curSceneInfo != targetSceneInfo)
                                {
                                    GetVM().FUN_1420d83e0(VM::Error(VM::eFrameLabelNotFoundInScene, GetVM()));
                                    return false;
                                }
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142251d90
