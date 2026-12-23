// src/f4staging/f4blk_142260000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142260140
namespace f4m_142260140 {
namespace Scaleform { namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;

    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASConstString
{
protected:
    ASStringNode* pNode;
public:
    ASConstString(ASStringNode* node) : pNode(node) {}
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* p) { p->AddRef(); pNode->Release(); pNode = p; }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
};

class ASStringManager
{
public:
    char pad0[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* CreateStringNode(const char* pstr);
    ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
};

namespace AS3 {

struct StringManager
{
    char pad0[0x208];
    ASStringManager* pStringManager;
    ASStringManager& GetStringManager() const { return *pStringManager; }
    ASString CreateString(const char* p) const { return pStringManager->CreateString(p); }
    ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
};

struct VM
{
    char pad0[0x10];
    StringManager* StringManagerRef;
    StringManager& GetStringManager() const { return *StringManagerRef; }
};

struct Traits
{
    char pad0[0x80];
    VM* pVM;
};

struct MovieDefImpl_142260140
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual const char* GetFileURL() const;
};

struct DisplayObj_142260140
{
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018(); virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058(); virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098(); virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8(); virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198(); virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual MovieDefImpl_142260140* GetResourceMovieDef() const;
};

namespace Instances { namespace fl_display {

struct Loader_142260140
{
    char pad0[0x60];
    DisplayObj_142260140* pDispObj;
};

class LoaderInfo
{
public:
    void* vtbl;
    char pad8[0x20];
    Traits* pTraits;
    char pad30[0x38];
    Loader_142260140* pLoader;

    VM& GetVM() const { return *pTraits->pVM; }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    void loaderURLGet(ASString& result);
};

// src: PC_PDB_2019 0x142260140
void LoaderInfo::loaderURLGet(ASString& result)
{
    if (pLoader)
        result = GetStringManager().CreateString(pLoader->pDispObj->GetResourceMovieDef()->GetFileURL());
    else
        result = GetStringManager().CreateEmptyString();
}

}}}}}
}   // namespace f4m_142260140

// @f4 0x142260200
namespace f4m_142260200 {
// src: PC_PDB_2019 0x142260200 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        class Point3
        {
        public:
            Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

            T x;
            T y;
            T z;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (Local3DToGlobal)
        class DisplayObjectBase
        {
        public:
            Render::Point<float> Local3DToGlobal(const Render::Point3<float>& ptIn) const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (TwipsToPixels)
        // src: PDB 1.10.155 (PixelsToTwips)
        inline double PixelsToTwips(double x)
        {
            return x * 20.0;
        }

        // src: PDB 1.10.155 (TwipsToPixels)
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        namespace AS3
        {
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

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

            // src: PDB 1.10.155 (member, operator->, operator*, operator=, SetPtr, Release)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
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

            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (members, KindType, unions, constructors, destructor, GetObject, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU() {}
                    VU(double v) { VNumber = v; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(0) {}
                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                Object* GetObject() const { return value.VS._1.VObj; }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, member at its offset)
            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x390];
                SPtr<Class> PointClass;
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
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

            // src: PDB 1.10.155 (base, slot Construct)
            class Class : public Object
            {
            public:
                virtual void unknownVirtual018();
                virtual void unknownVirtual020();
                virtual void unknownVirtual028();
                virtual void unknownVirtual030();
                virtual void unknownVirtual038();
                virtual void unknownVirtual040();
                virtual void unknownVirtual048();
                virtual void unknownVirtual050();
                virtual void unknownVirtual058();
                virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, size)
                    class Object : public AS3::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class Point : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetX, GetY, GetZ)
                    class Vector3D : public fl::Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetZ() const { return z; }

                        double x;
                        double y;
                        double z;
                        double w;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members, local3DToGlobal)
                    class DisplayObject : public AS3::Object
                    {
                    public:
                        void local3DToGlobal(SPtr<fl_geom::Point>& result, fl_geom::Vector3D* point);

                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // a 3D point in this object's space, projected to the stage, as a new Point in pixels
                    void DisplayObject::local3DToGlobal(SPtr<fl_geom::Point>& result, fl_geom::Vector3D* point)
                    {
                        Render::Point3<float> ptIn((float)PixelsToTwips(point->GetX()), (float)PixelsToTwips(point->GetY()),
                                                   (float)PixelsToTwips(point->GetZ()));
                        Render::Point<float> ptOut = pDispObj->Local3DToGlobal(ptIn);
                        Value params[] = {Value(TwipsToPixels(ptOut.x)), Value(TwipsToPixels(ptOut.y))};
                        Value r;
                        static_cast<ASVM&>(GetVM()).PointClass->Construct(r, 2, params, true);
                        result = static_cast<fl_geom::Point*>(r.GetObject());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142260200

// @f4 0x1422603a0
namespace f4m_1422603a0 {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
};

template <class T>
class Point3 {
public:
    T x;
    T y;
    T z;

    Point3() {}
    Point3(T px, T py, T pz) : x(px), y(py), z(pz) {}
};

} // namespace Render

template <class T>
class Ptr {
public:
    T* pObject;
};

namespace GFx {

class DisplayObjectBase {
public:
    Render::Point<float> Local3DToGlobal(const Render::Point3<float>& pt) const;
    Render::Point<float> LocalToGlobal(const Render::Point<float>& pt) const {
        return Local3DToGlobal(Render::Point3<float>(pt.x, pt.y, 0.0f));
    }
};

class DisplayObject : public DisplayObjectBase {
};

namespace AS3 {

class Object;

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kThunk = 9
    };

    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    union {
        double VNumber;
        Object* VObject;
    } value;
    void* Pad18;

    Value() : Flags(0), Bonus(0) {}
    Value(double v) : Flags(4), Bonus(0) { value.VNumber = v; }

    ~Value() {
        if ((int)(Flags & 0x1F) > kThunk) {
            if ((uint8_t)(Flags >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr<T>& SetPtr(T* p);
};

class Class {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false) = 0;
};

class VM {
public:
    uint8_t pad00[0x390];
    Class* pPointClass;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

namespace Instances {

namespace fl {
class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x10];
};
} // namespace fl

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t pad40[0x18];
};
} // namespace fl_events

namespace fl_geom {
class Point : public fl::Object {
public:
    double x;
    double y;
};
} // namespace fl_geom

namespace fl_display {
class LoaderInfo;

class DisplayObject : public fl_events::EventDispatcher {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    void* pReleaseProxy;

    void localToGlobal(SPtr<fl_geom::Point>& result, fl_geom::Point* point);
};
} // namespace fl_display

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422603a0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::localToGlobal(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* point)
{
    Render::Point<float> r = pDispObj.pObject->LocalToGlobal(
        Render::Point<float>((float)(point->x * 20.0), (float)(point->y * 20.0)));

    Value params[2] = {
        Value((double)(r.x * 0.05f)),
        Value((double)(r.y * 0.05f))
    };

    Value res;
    pTraits->pVM->pPointClass->Construct(res, 2, params, true);
    result.SetPtr((Instances::fl_geom::Point*)res.value.VObject);
}
}   // namespace f4m_1422603a0

// @f4 0x142260a10
namespace f4m_142260a10 {
namespace Scaleform {
namespace GFx {

class ASStringManager;

class ASStringNode
{
public:
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;

    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASStringManager
{
public:
    char pad[0x68];
    ASStringNode NullStringNode;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode) { pnode->AddRef(); pNode->Release(); pNode = pnode; }
    void SetNull() { AssignNode(&pNode->pManager->NullStringNode); }
    bool IsEmpty() const { return pNode->Size == 0; }

    ASStringNode* pNode;
};

class DisplayObject
{
public:
    ASString GetName() const;
    bool IsInstanceBasedNameFlagSet() const { return ((Flags >> 1) & 1) != 0; }

    char pad[0x88];
    unsigned short Flags;
};

namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void nameGet(ASString& result);

    char pad[0x60];
    GFx::DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x142260a10
void DisplayObject::nameGet(ASString& result)
{
    ASString name = pDispObj->GetName();
    if (name.IsEmpty() && pDispObj->IsInstanceBasedNameFlagSet())
        result.SetNull();
    else
        result = name;
}

}
}
}
}
}
}   // namespace f4m_142260a10

// @f4 0x142260ad0
namespace f4m_142260ad0 {
namespace Scaleform {

class String {
public:
    void* pData;  // 00
};

// A string that remembers the heap it allocates from.
class StringDH : public String {
public:
    void* pHeap;  // 08
};

namespace GFx {

class ASStringNode {
public:
    void FUN_1421aca00();  // ReleaseNode

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            FUN_1421aca00();
    }

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
    }
    void FUN_14223ce00(const StringDH& str);  // operator=<StringDH>

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

    char unk00[0x40];
    ASStringNode EmptyStringNode;  // 40
};

namespace MovieDataDef {
struct SceneInfo {
    StringDH Name;      // 00
    unsigned Offset;    // 10
    unsigned NumFrames; // 14
};
}

namespace AS3 {

class StringManager {
public:
    ASStringManager* GetStringManager() const { return pStringManager; }

    char unk000[0x208];
    ASStringManager* pStringManager;  // 208
};

class VM {
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    char unk00[0x10];
    StringManager* pStringManagerRef;  // 10 (StringManagerRef)
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;  // 80
};

namespace Instances {
namespace fl {
class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVtable;   // 00
    char unk08[0x28 - 0x08];
    Traits* pTraits; // 28
    char unk30[0x40 - 0x30];
};
}

namespace fl_display {
class Scene : public fl::Object {
public:
    void nameGet(ASString& result);

    const MovieDataDef::SceneInfo* SceneInfo;  // 40
    void* SpriteObj;                           // 48
};

// src: PC_PDB_2019 0x142260ad0
void Scene::nameGet(ASString& result)
{
    VM& vm = GetVM();
    if (SceneInfo)
        result.FUN_14223ce00(SceneInfo->Name);
    else
        result = vm.GetStringManager().GetStringManager()->CreateEmptyString();
}
}
}
}
}
}
}   // namespace f4m_142260ad0

// @f4 0x142260d40
namespace f4m_142260d40 {
namespace Scaleform {
namespace Render {
	class DrawableImage {
	public:
		void Noise(unsigned int randomSeed, unsigned int low, unsigned int high, unsigned int channelOptions, bool grayScale);
	};
}

namespace GFx {
	class ASStringNode {
	public:
		char pad00[0x18];
		int RefCount;          // 0x18
		void ReleaseNode();
		void Release() { if (--RefCount == 0) ReleaseNode(); }
	};

	class ASString {
	public:
		ASString(const ASString&);
		~ASString() { pNode->Release(); }
		ASStringNode* pNode;
	};

namespace AS3 {
	class VM {
	public:
		enum ErrorID { eInvalidBitmapDataError = 2015 };

		class Error {
		public:
			Error(ErrorID id, VM& vm);
			int ID;
			ASString Message;
		};
	};

	struct Traits_142260d40 {
		char pad00[0x80];
		VM* pVM;                    // 0x80
	};

	class Value {
	public:
		unsigned long Flags;
	};

namespace Instances {
namespace fl_display {
	class BitmapData {
	public:
		VM& GetVM() const { return *pTraits->pVM; }
		Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
		void noise(const Value& result, long randomSeed, unsigned long low, unsigned long high, unsigned long channelOptions, bool grayScale);

		char pad00[0x28];
		Traits_142260d40* pTraits;  // 0x28
	};
}
}
}
}
}

void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err); // VM::ThrowError

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
	// src: PC_PDB_2019 0x142260d40
	void BitmapData::noise(const Value& result, long randomSeed, unsigned long low, unsigned long high, unsigned long channelOptions, bool grayScale)
	{
		Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
		if (!image) {
			VM& vm = GetVM();
			FUN_1420d83e0(&vm, VM::Error(VM::eInvalidBitmapDataError, vm));
			return;
		}
		image->Noise(randomSeed, low, high, channelOptions, grayScale);
	}
}
}
}
}
}
}   // namespace f4m_142260d40
