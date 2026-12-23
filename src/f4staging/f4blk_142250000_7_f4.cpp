// src/f4staging/f4blk_142250000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142257bb0
namespace f4m_142257bb0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            DIPixelProvider() {}
            DIPixelProvider(const void* const* vt) : vfptr(vt) {}
            const void* const* vfptr;
        };

        class ImageBase
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual Rect<long> GetRect() const;
        };

        class DrawableImage
        {
        public:
            void Compare(DrawableImage* i0, DrawableImage* i1);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInt = 2
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                void SetKind(KindType k) { Flags = (Flags & ~0x1F) | k; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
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
                void SetSInt32Unsafe(long v)
                {
                    SetKind(kInt);
                    value = VU(v);
                }
                void SetSInt32(long v);
                void Assign(Object* v);
                Value& operator=(Object* v)
                {
                    Assign(v);
                    return *this;
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(long v) : VInt(v) {}

                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    long VInt;
                };

                VU value;
            };

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                virtual ~RefCountBaseGC();

            private:
                void ReleaseInternal() const;

            public:
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }
                operator T*() const { return pObject; }
                __forceinline SPtr& operator=(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object : public RefCountBaseGC<328>
            {
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* name, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* name, unsigned argc, const Value* argv);

            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void FUN_1420d83e0(VM* vm, const VM::Error& e);
            void FUN_1420d83f0(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { FUN_1420d83e0(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { FUN_1420d83f0(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    public:
                        Object(Traits& t);

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    class BitmapData : public fl::Object
                    {
                    public:
                        void compare(Value& result, BitmapData* otherBitmapData);
                        BitmapData(Traits& t)
                            : fl::Object(t), pImageResource(0), pImage(0), pDefImpl(0), Width(0), Height(0), Transparent(true), ClearColor(0)
                        {
                        }

                        void clone(SPtr<BitmapData>& result)
                        {
                            Traits& itr = GetTraits();
                            result = new (itr.Alloc()) BitmapData(itr);
                            result->Width = Width;
                            result->Height = Height;
                            result->Transparent = Transparent;
                            result->ClearColor = ClearColor;
                        }
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

                        unsigned getWidth() const { return pImage ? pImage->GetRect().Width() : Width; }
                        unsigned getHeight() const { return pImage ? pImage->GetRect().Height() : Height; }

                        void* pImageResource;
                        Render::ImageBase* pImage;
                        void* pDefImpl;
                        unsigned Width;
                        unsigned Height;
                        bool Transparent;
                        unsigned ClearColor;
                    };

                    // src: PC_PDB_2019 0x142257bb0
                    void BitmapData::compare(Value& result, BitmapData* otherBitmapData)
                    {
                        if (!otherBitmapData)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        unsigned ow = otherBitmapData->getWidth();
                        unsigned oh = otherBitmapData->getHeight();
                        unsigned w = getWidth();
                        unsigned h = getHeight();
                        if (w != ow)
                        {
                            result.Release();
                            result.SetSInt32Unsafe(-3);
                            return;
                        }
                        if (h != oh)
                            return result.SetSInt32(-4);
                        Render::DrawableImage* otherImage = getDrawableImageFromBitmapData(otherBitmapData);
                        SPtr<BitmapData> resultBitmap;
                        clone(resultBitmap);
                        BitmapData* bd = resultBitmap;
                        Render::DrawableImage* resultImage = getDrawableImageFromBitmapData(bd);
                        Render::DrawableImage* thisImage = getDrawableImageFromBitmapData(this);
                        if (!otherImage || !resultImage || !thisImage)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        resultImage->Compare(thisImage, otherImage);
                        result = bd;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142257bb0
