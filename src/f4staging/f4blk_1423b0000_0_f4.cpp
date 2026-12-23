// src/f4staging/f4blk_1423b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1423b0fd0
namespace f4m_1423b0fd0 {
// src: PC_PDB_2019 0x1423b0fd0 (function name, local name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots,
// template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }

    private:
        Pointee* pV;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (TwipsToPixels and its float form): 20 twips make a pixel
        template <class Amount>
        Amount TwipsToPixels(Amount x)
        {
            return Amount(x / Amount(20.));
        }

        template <>
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
        };

        // src: PDB 1.10.155 (members, the corner getters)
        template <class Element>
        class Rect
        {
        public:
            Point<Element> TopLeft() const { return Point<Element>(x1, y1); }
            Point<Element> TopRight() const { return Point<Element>(x2, y1); }
            Point<Element> BottomLeft() const { return Point<Element>(x1, y2); }
            Point<Element> BottomRight() const { return Point<Element>(x2, y2); }

            Element x1;
            Element y1;
            Element x2;
            Element y2;
        };

        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member, the element getters)
        template <>
        class Matrix2x4<float>
        {
        public:
            const float& Sx() const { return M[0][0]; }
            const float& Shx() const { return M[0][1]; }
            const float& Tx() const { return M[0][3]; }
            const float& Shy() const { return M[1][0]; }
            const float& Sy() const { return M[1][1]; }
            const float& Ty() const { return M[1][3]; }

            float M[2][4];
        };

        // src: PDB 1.10.155 (member, ToColor32): of the colour's union only the 32-bit form is read here
        class Color
        {
        public:
            unsigned long ToColor32() const { return Raw; }

        private:
            unsigned long Raw;
        };

        // src: PDB 1.10.155 (virtual slots 0 and 1)
        class Font
        {
        public:
            virtual ~Font();
            virtual const char* GetName() const = 0;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, AddRef, Release)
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

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateConstStringNode, CreateString, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long flags);

            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }
            ASString CreateConstString(const char* text)
            {
                return ASString(CreateConstStringNode(text, strlen(text), 0));
            }
        };

        // src: PDB 1.10.155 (class, members, the glyph getters, virtual slots 0 and 1): what a visit of a static text's
        // glyphs sees of each glyph
        class StaticTextSnapshotData
        {
        public:
            class GlyphVisitor
            {
            public:
                virtual ~GlyphVisitor();
                virtual void OnVisit() = 0;

                const char* GetFontName() { return pFont->GetName(); }
                unsigned __int64 GetRunIndex() { return RunIdx; }
                const Render::Color& GetColor() { return ColorValue; }
                float GetHeight() { return Height; }
                const Render::Matrix2x4<float>& GetMatrix() { return Matrix; }
                const Render::Rect<float>& GetCorners() { return Corners; }
                bool IsSelected() { return bSelected; }

            private:
                uint8_t unknown008[0x8];
                Render::Matrix2x4<float> Matrix;
                Render::Rect<float> Corners;
                uint8_t unknown040[0x8];
                Render::Font* pFont;
                unsigned __int64 RunIdx;
                float Height;
                Render::Color ColorValue;
                bool bSelected;
            };
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (enum value)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0
                };
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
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

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the constructor from a Pickable, destructor, the conversion to a pointer,
            // operator->, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(const Pickable<T>& source) : pObject(source.GetPtr()) {}
                ~SPtr() { Release(); }

                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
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

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructors, destructor, SetUInt32, SetBool,
            // SetNumber, SetKind, AssignUnsafe, Release and the helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kUInt = 3,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    unsigned long VUInt;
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
                    VU(bool flag) { VS._1.VBool = flag; }
                    VU(unsigned long number) { VS._1.VUInt = number; }
                    VU(double number) { VNumber = number; }

                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}
                Value(const ASString& text);
                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held);
                }
                ~Value() { Release(); }

                void SetUInt32(unsigned long number)
                {
                    Release();
                    SetKind(kUInt);
                    value = number;
                }

                void SetBool(bool flag)
                {
                    Release();
                    SetKind(kBoolean);
                    value = flag;
                }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                void AssignUnsafe(Object* held);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (base, AddDynamicSlotValuePair and its parameters)
            class Object : public GASRefCountBase
            {
            public:
                void AddDynamicSlotValuePair(const ASString& name, const Value& value,
                                             SlotInfo::Attribute attribute = SlotInfo::aNone);
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown028[0x18];
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public fl::Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (CreateString, CreateConstString, the string manager pointer)
            class StringManager
            {
            public:
                ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }
                ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

            private:
                uint8_t unknown000[0x208];
                ASStringManager* pStringManager;
            };

            // src: PDB 1.10.155 (member, GetStringManager, MakeObject)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Pickable<Instances::fl::Object> MakeObject() const;

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (class, base, members, OnVisit)
            class TextSnapshotGlyphVisitor : public StaticTextSnapshotData::GlyphVisitor
            {
            public:
                void OnVisit();

            private:
                VM* pVM;
                Instances::fl::Array* pArray;
            };

            // For each glyph of a text snapshot: a new object describing it (its run index, selection, font, colour,
            // height, the six numbers of its matrix and its four corners, in pixels), added to the array.
            void TextSnapshotGlyphVisitor::OnVisit()
            {
                SPtr<Instances::fl::Object> object = pVM->MakeObject();

                StringManager& strings = pVM->GetStringManager();
                Value val;

                val.SetUInt32((unsigned long)GetRunIndex());
                object->AddDynamicSlotValuePair(strings.CreateString("indexInRun"), val);

                val.SetBool(IsSelected());
                object->AddDynamicSlotValuePair(strings.CreateConstString("selected"), val);

                object->AddDynamicSlotValuePair(strings.CreateString("font"), strings.CreateString(GetFontName()));

                val.SetNumber((float)GetColor().ToColor32());
                object->AddDynamicSlotValuePair(strings.CreateConstString("color"), val);

                val.SetNumber(GetHeight());
                object->AddDynamicSlotValuePair(strings.CreateConstString("height"), val);

                const Render::Matrix2x4<float>& matrix = GetMatrix();
                val.SetNumber(Render::TwipsToPixels(matrix.Sx()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_a"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Shy()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_b"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Shx()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_c"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Sy()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_d"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Tx()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_tx"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Ty()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_ty"), val);

                const Render::Point<float>& bottomLeft = GetCorners().BottomLeft();
                const Render::Point<float>& bottomRight = GetCorners().BottomRight();
                const Render::Point<float>& topLeft = GetCorners().TopLeft();
                const Render::Point<float>& topRight = GetCorners().TopRight();
                val.SetNumber(Render::TwipsToPixels(bottomLeft.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner0x"), val);
                val.SetNumber(Render::TwipsToPixels(bottomLeft.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner0y"), val);
                val.SetNumber(Render::TwipsToPixels(bottomRight.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner1x"), val);
                val.SetNumber(Render::TwipsToPixels(bottomRight.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner1y"), val);
                val.SetNumber(Render::TwipsToPixels(topRight.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner2x"), val);
                val.SetNumber(Render::TwipsToPixels(topRight.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner2y"), val);
                val.SetNumber(Render::TwipsToPixels(topLeft.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner3x"), val);
                val.SetNumber(Render::TwipsToPixels(topLeft.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner3y"), val);

                pArray->PushBack(Value(object));
            }
        }
    }
}
}   // namespace f4m_1423b0fd0
