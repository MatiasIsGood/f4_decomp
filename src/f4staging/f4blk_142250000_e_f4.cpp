// src/f4staging/f4blk_142250000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225e0b0
namespace f4m_14225e0b0 {
// src: scaleform_gfx_4328/Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:723-764
// src: PC_PDB_2019 0x14225e0b0 (Scaleform::GFx::AS3::Instances::fl_display::BitmapData::histogram)

namespace Scaleform
{
    typedef long SInt32;
    typedef unsigned long UInt32;
    typedef size_t UPInt;
    typedef double Double;

    namespace Render
    {
        template <typename T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <typename T>
        class Rect : public RectData<T>
        {
        public:
            inline Rect() { SetRect(0, 0, 0, 0); }
            inline Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            inline void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            inline const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        class DrawableImage
        {
        public:
            void Histogram(Rect<SInt32>* rect, unsigned colors[4][256]);
        };
    }

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            UInt32 RefCount;
            UInt32 HashFlags;
            unsigned Size;

            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) {}
            ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}

            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            enum { Mem_Stat = 0x148 };

            class VM;
            class VMAppDomain;
            class Object;
            class Traits;
            class WeakProxy;
            class GASRefCountBase;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Object;
                    class Namespace;
                }
                namespace fl_geom
                {
                    class Rectangle;
                }
                namespace fl_vec
                {
                    class Vector_double;
                }
                namespace fl_display
                {
                    class BitmapData;
                }
            }

            template <int Stat>
            class RefCountCollector;

            template <int Stat = Mem_Stat>
            class RefCountBaseGC
            {
            public:
                typedef class RefCountCollector<Stat> Collector;
                typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);

            private:
                enum
                {
                    Mask_RefCount = 0x03FFFFF,
                    Shift_State = 28,
                    Mask_State = 0x7,
                    Flag_ToBeFinalized = 0x0400000
                };

                enum States
                {
                    State_InUse = 0
                };

                union
                {
                    mutable Collector* _pRCC;
                    mutable UPInt pRCCRaw;
                };
                mutable const RefCountBaseGC* pNext;
                mutable const RefCountBaseGC* pPrev;
                mutable UInt32 RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
                bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
                void SetState(States c) const
                {
                    RefCount = (RefCount & ~(Mask_State << Shift_State)) | (((UInt32)c & Mask_State) << Shift_State);
                }

                virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;

                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC() {}
                virtual void Finalize_GC() {}

            public:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~Flag_ToBeFinalized;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;
                    Decrement();
                    ReleaseInternal();
                }
            };

            class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
            {
            };

            template <typename T>
            class SPtr
            {
            public:
                typedef T ObjType;
                typedef SPtr<T> SelfType;

                SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
                SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SelfType& operator=(ObjType* p) { return SetPtr(p); }
                SelfType& SetPtr(ObjType* p);

                ObjType* operator->() const { return pObject; }
                ObjType& operator*() const { return *pObject; }
                ObjType* GetPtr() const { return pObject; }
                operator ObjType*() const { return pObject; }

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
                        if ((Scaleform::UPInt)pObject & 1)
                            pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable ObjType* pObject;
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                CheckResult& operator=(const CheckResult& other);
                bool Result;
            };

            class Value
            {
            public:
                typedef Double Number;

                enum KindType
                {
                    kUndefined = 0,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kMethodInd,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                Value() : Flags(kUndefined) {}
                explicit Value(UInt32 v) : Flags(kUInt), value(v) {}

                template <typename OT>
                explicit Value(const SPtr<OT>& v) : Flags(kUndefined)
                {
                    AssignUnsafe(v);
                }

                ~Value() { Release(); }

                template <typename OT>
                void AssignUnsafe(const SPtr<OT>& v)
                {
                    AssignUnsafe(v.GetPtr());
                }
                void AssignUnsafe(Object* v);

                Object* GetObject() const { return value.VS._1.VObj; }

                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsUndefined(const KindType k) { return k == kUndefined; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

            private:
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

                union Extra
                {
                    Extra() : pWeakProxy(NULL) {}
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    SInt32 VInt;
                    UInt32 VUInt;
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
                    VU(UInt32 v) { VS._1.VUInt = v; }
                    double VNumber;
                    VStruct VS;
                };

                UInt32 Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                enum MultinameKind
                {
                    MN_Invalid = 0
                };
            }

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t traitsData[0x58];
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
                uint8_t dynAttrsAndUserData[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public Instances::fl::Object
                    {
                    public:
                        Value::Number GetX() const { return x; }
                        Value::Number GetY() const { return y; }
                        Value::Number GetWidth() const { return width; }
                        Value::Number GetHeight() const { return height; }

                        Value::Number height;
                        Value::Number width;
                        Value::Number x;
                        Value::Number y;
                    };
                }

                namespace fl_vec
                {
                    class Vector_double : public Instances::fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class BitmapData : public Instances::fl::Object
                    {
                    public:
                        // Q14: listing-verified SDK inline helper from AS3_Obj_Display_BitmapData.cpp (0 calls in disasm)
                        Render::Rect<SInt32> RectangleToRect(const Instances::fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<SInt32>(
                                (SInt32)rect.GetX(), (SInt32)rect.GetY(),
                                (SInt32)(rect.GetX() + rect.GetWidth()),
                                (SInt32)(rect.GetY() + rect.GetHeight()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(Instances::fl_display::BitmapData* sourceBitmapData);
                        void histogram(SPtr<Instances::fl::Object>& result, Instances::fl_geom::Rectangle* hRect);
                    };
                }
            }
        }
    }
}

extern void FUN_1420d83e0(Scaleform::GFx::AS3::VM*, const void*); // src: PC_PDB_2019 0x1420d83e0 (Scaleform::GFx::AS3::VM::ThrowArgumentError)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM
            {
            public:
                enum ErrorID
                {
                    eArgumentError = 2015
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                void ThrowArgumentError(const Error& e)
                {
                    FUN_1420d83e0(this, &e);
                }

                bool IsException() const { return HandleException; }

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                template <class C>
                CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname,
                                                   unsigned argc = 0, const Value* argv = NULL)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

                CheckResult ConstructBuiltinValue(Value& v, const char* gname,
                                                  unsigned argc = 0, const Value* argv = NULL)
                {
                    Construct(gname, GetCurrentAppDomain(), v, argc, argv);
                    return (!IsException() && !v.IsNullOrUndefined());
                }

            private:
                bool Construct(const char* gname, VMAppDomain& appDomain, Value& result,
                               unsigned argc = 0, const Value* argv = NULL, bool extCall = true);
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname,
                                                   unsigned argc, const Value* argv);

                uint8_t vmPrefix[0xA8];
                bool HandleException;
                uint8_t vmMid[0xF7];
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    void BitmapData::histogram(SPtr<Instances::fl::Object>& result, Instances::fl_geom::Rectangle* hRect)
                    {
                        Render::Rect<SInt32> hr;
                        Render::Rect<SInt32>* rect = 0;
                        if (hRect)
                        {
                            hr = RectangleToRect(*hRect);
                            rect = &hr;
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        unsigned colors[4][256];
                        image->Histogram(rect, colors);

                        // Now make the return value.
                        Value topargs[] = {Value((UInt32)4)};
                        Value resVal;
                        if (!GetVM().ConstructBuiltinValue(resVal, "Vector.<Vector.<Number>>", 1, topargs))
                            return;
                        result = (Instances::fl::Object*)resVal.GetObject();

                        SPtr<Instances::fl_vec::Vector_double> vectors[4];
                        for (unsigned i = 0; i < 4; ++i)
                        {
                            Value args[] = {Value((UInt32)256)};
                            if (!GetVM().ConstructBuiltinObject(vectors[i], "Vector.<Number>", 1, args))
                                return;
                            for (unsigned j = 0; j < 256; ++j)
                            {
                                Multiname mn(GetVM().GetPublicNamespace(), Value((UInt32)j));
                                if (!vectors[i]->SetProperty(mn, Value((UInt32)colors[i][j])))
                                    return;
                            }
                            Multiname topmn(GetVM().GetPublicNamespace(), Value((UInt32)i));
                            if (!result->SetProperty(topmn, Value(vectors[i])))
                                return;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225e0b0

// @f4 0x14225e7d0
namespace f4m_14225e7d0 {
// src: PC_PDB_2019 0x14225e7d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (a > b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructors, SetPoint, the assignment)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, members Width and Height, the constructors, SetSize)
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) { SetSize(w, h); }
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h)
            {
                Width = w;
                Height = h;
            }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (struct template, members x1, y1, x2, y2)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (class template, base, the constructors, SetRect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl, sz); }
            Rect(const Rect& rc) { SetRect(rc); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(T left, T top, const Size<T>& sz) { SetRect(left, top, left + sz.Width, top + sz.Height); }
            void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, sz); }
        };

        // src: PDB 1.10.155 (class, the base of the images)
        class ImageBase
        {
        };

        // src: PDB 1.10.155 (class, base, both HitTest forms)
        class DrawableImage : public ImageBase
        {
        public:
            bool HitTest(const Point<long>& firstPoint, Rect<long>& rect, unsigned int alphaThreshold);
            bool HitTest(ImageBase* secondImage, const Point<long>& firstPoint, const Point<long>& secondPoint,
                         unsigned int firstAlphaThreshold, unsigned int secondAlphaThreshold);
        };
    }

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
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, member pImage, GetImage); the members before it are one gap
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

        private:
            unsigned char unknown000[0x18];
            Render::ImageBase* pImage;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, GetObject)
            class Value
            {
            public:
                Object* GetObject() const { return value.VS._1.VObj; }

            private:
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain, ThrowArgumentError (called as FUN_1420d83e0, the map has no name for it));
            // the members before the current domain are one gap, those after it another
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the argument errors)
                enum ErrorID
                {
                    eInvalidArgumentError = 0x5e4,
                    eArgumentError = 0x7df
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }
                void FUN_1420d83e0(const Error& e);

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members x and y, GetX, GetY): the ActionScript Point
                    class Point : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }

                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (class, base, members height, width, x and y, the getters): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetWidth() const { return width; }
                        double GetHeight() const { return height; }

                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    class BitmapData;

                    // src: PDB 1.10.155 (class, base, member pBitmapData, GetImageResource); the members of the display object between are one gap
                    class Bitmap : public Object
                    {
                    public:
                        ImageResource* GetImageResource() const;

                    private:
                        unsigned char unknown040[0x30];
                        SPtr<BitmapData> pBitmapData;
                    };

                    // src: PDB 1.10.155 (class, base, the members after the object are one gap, RectangleToRect, PointToPoint,
                    // getDrawableImageFromBitmapData, GetImageResource, hitTest)
                    class BitmapData : public Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.GetX()), static_cast<long>(rect.GetY()),
                                                      static_cast<long>(rect.GetX() + rect.GetWidth()),
                                                      static_cast<long>(rect.GetY() + rect.GetHeight()));
                        }

                        Render::Point<long> PointToPoint(const fl_geom::Point& pt)
                        {
                            return Render::Point<long>(static_cast<long>(pt.GetX()), static_cast<long>(pt.GetY()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
                        ImageResource* GetImageResource();

                        void hitTest(bool& result, fl_geom::Point* firstPoint, unsigned long firstAlphaThreshold, const Value& secondObject,
                                     fl_geom::Point* secondBitmapDataPoint, unsigned long secondAlphaThreshold);

                    private:
                        unsigned char unknown040[0x28];
                    };

                    inline ImageResource* Bitmap::GetImageResource() const
                    {
                        return pBitmapData ? pBitmapData->GetImageResource() : 0;
                    }

                    // written after the Scaleform GFx 4.3 source: the first bitmap's image is hit-tested at the first point against
                    // the second object, which may be a rectangle, a point (a one-pixel rectangle, with the alpha threshold at least 1),
                    // a bitmap (its image resource's image) or a bitmap data (its drawable image, at the second point); a bitmap
                    // without an image leaves the result alone and any other kind throws the invalid-argument error
                    void BitmapData::hitTest(bool& result, fl_geom::Point* firstPoint, unsigned long firstAlphaThreshold, const Value& secondObject,
                                             fl_geom::Point* secondBitmapDataPoint, unsigned long secondAlphaThreshold)
                    {
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().FUN_1420d83e0(VM::Error(VM::eArgumentError, GetVM()));

                        Render::Point<long> fp = PointToPoint(*firstPoint);

                        if (GetVM().IsOfType(secondObject, "flash.geom.Rectangle", GetVM().GetCurrentAppDomain()))
                        {
                            fl_geom::Rectangle* r = static_cast<fl_geom::Rectangle*>(secondObject.GetObject());
                            Render::Rect<long> rect = RectangleToRect(*r);
                            result = image->HitTest(fp, rect, firstAlphaThreshold);
                            return;
                        }
                        else if (GetVM().IsOfType(secondObject, "flash.geom.Point", GetVM().GetCurrentAppDomain()))
                        {
                            fl_geom::Point* pt = static_cast<fl_geom::Point*>(secondObject.GetObject());
                            Render::Rect<long> rect = Render::Rect<long>(PointToPoint(*pt), Render::Size<long>(1, 1));
                            // flash does not respect an alpha threshold of 0 for a point alone, so it is raised to 1
                            result = image->HitTest(fp, rect, Alg::Max<unsigned int>(1, firstAlphaThreshold));
                            return;
                        }

                        Render::ImageBase* secondImage = 0;
                        Render::Point<long> sp(0, 0);

                        if (GetVM().IsOfType(secondObject, "flash.display.Bitmap", GetVM().GetCurrentAppDomain()))
                        {
                            Bitmap* bitmap = static_cast<Bitmap*>(secondObject.GetObject());
                            ImageResource* imgres = bitmap->GetImageResource();
                            if (!imgres)
                                return;
                            secondImage = imgres->GetImage();
                            if (!secondImage)
                                return;
                        }
                        else if (GetVM().IsOfType(secondObject, "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
                        {
                            if (secondBitmapDataPoint)
                                sp = PointToPoint(*secondBitmapDataPoint);
                            BitmapData* secondBitmapData = static_cast<BitmapData*>(secondObject.GetObject());
                            secondImage = getDrawableImageFromBitmapData(secondBitmapData);
                        }
                        else
                        {
                            GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }

                        result = image->HitTest(secondImage, fp, sp, firstAlphaThreshold, secondAlphaThreshold);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225e7d0
