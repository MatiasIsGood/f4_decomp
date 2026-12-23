// src/f4staging/f4blk_1423c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1423c8e20
namespace f4m_1423c8e20 {
// src: PC_PDB_2019 0x1423c8e20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <class Element>
        class Matrix3x4Data
        {
        public:
            Element M[3][4];
        };

        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, the no-initialization constructor and its enumeration, the constructor from twelve
        // values, the copy constructor, assignment and Set overloads): a 3D transform, three rows
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}

            Matrix3x4(Element m00, Element m01, Element m02, Element m03,
                      Element m10, Element m11, Element m12, Element m13,
                      Element m20, Element m21, Element m22, Element m23)
            {
                this->M[0][0] = m00;
                this->M[0][1] = m01;
                this->M[0][2] = m02;
                this->M[0][3] = m03;
                this->M[1][0] = m10;
                this->M[1][1] = m11;
                this->M[1][2] = m12;
                this->M[1][3] = m13;
                this->M[2][0] = m20;
                this->M[2][1] = m21;
                this->M[2][2] = m22;
                this->M[2][3] = m23;
            }

            Matrix3x4(const Matrix3x4& other) { *this = other; }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, Data, Transpose, the conversion to a float Matrix3x4): a 3D transform, four rows
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Element* Data() { return &this->M[0][0]; }
            void Transpose();

            // the first three rows, each value narrowed to a float
            operator Matrix3x4<float>()
            {
                return Matrix3x4<float>(static_cast<float>(this->M[0][0]), static_cast<float>(this->M[0][1]),
                                        static_cast<float>(this->M[0][2]), static_cast<float>(this->M[0][3]),
                                        static_cast<float>(this->M[1][0]), static_cast<float>(this->M[1][1]),
                                        static_cast<float>(this->M[1][2]), static_cast<float>(this->M[1][3]),
                                        static_cast<float>(this->M[2][0]), static_cast<float>(this->M[2][1]),
                                        static_cast<float>(this->M[2][2]), static_cast<float>(this->M[2][3]));
            }
        };
    }

    class MemoryHeap;

    template <class Element, int Id> class AllocatorDH;
    template <class Element, class Store, class Policy> struct ArrayDataBase;
    template <class Element, class Store, class Policy> struct ArrayDataDH;
    template <class Contents> class ArrayBase;
    template <class Element, int Id, class Policy> class ArrayDH;

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members)
    template <>
    struct ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
    {
        double* Data;
        unsigned __int64 Size;
        ArrayDefaultPolicy Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <>
    struct ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
        : public ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member, GetSize, the element access)
    template <>
    class ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const double& operator[](unsigned __int64 index) const { return Data.Data[index]; }

    private:
        ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> Data;
    };

    // src: PDB 1.10.155 (base)
    template <>
    class ArrayDH<double, 2, ArrayDefaultPolicy>
        : public ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >
    {
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        class ASStringNodeHolder
        {
        public:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor, the comparison with a C string)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }
        };

        // src: PDB 1.10.155 (virtual slots 0 and 5 with their names); the slots this function does not call are named
        // by their vtable offsets
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, IsObject,
            // GetObject, Assign, SetKind, the conversions to a number, Release and the helpers it calls): an
            // ActionScript value; of its value union only the number and the object are used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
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
                    VU(double number) : VNumber(number) {}

                    operator double&() { return VNumber; }
                    operator double() const { return VNumber; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                Object* GetObject() const { return value.VS._1.VObj; }

                void Assign(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                operator double&() { return value; }
                operator double() const { return value; }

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

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, virtual slot 4 with its name); the other slots this function does not call are
            // named by their vtable offsets
            class Traits : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual ASString GetName() const = 0;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetName)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                ASString GetName() const { return GetTraits().GetName(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (slot 0, members)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

            private:
                uint8_t unknown008[0x10];
            };

            template <class Element> class VectorBase;

            // src: PDB 1.10.155 (base, member, GetSize, Get)
            template <>
            class VectorBase<double> : public ArrayBase
            {
            public:
                unsigned int GetSize() const { return static_cast<unsigned int>(ValueA.GetSize()); }

                void Get(unsigned int ind, Value& v) const
                {
                    if (ind < GetSize())
                    {
                        v.Assign(ValueA[ind]);
                    }
                }

            private:
                ArrayDH<double, 2, ArrayDefaultPolicy> ValueA;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member, Get)
                    class Vector_double : public fl::Object
                    {
                    public:
                        void Get(unsigned int ind, Value& v) const { V.Get(ind, v); }

                    private:
                        VectorBase<double> V;
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void AS3Constructor(unsigned int argc, const Value* argv);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D constructor: sixteen numbers are taken as they are; a single Vector of
                    // numbers is read element by element (an element past its end leaves its value as it was) and
                    // transposed, and the display object, if any, gets the result as its 3D matrix.
                    void Matrix3D::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        if (argc == 16)
                        {
                            for (int i = 0; i < 16; i++)
                            {
                                mat4.Data()[i] = argv[i];
                            }
                        }
                        else if (argc == 1)
                        {
                            if (!argv[0].IsObject() || !(argv[0].GetObject()->GetName() == "Vector$double"))
                            {
                                return;
                            }

                            fl_vec::Vector_double* vec = static_cast<fl_vec::Vector_double*>(argv[0].GetObject());
                            for (int i = 0; i < 16; i++)
                            {
                                Value v;
                                vec->Get(i, v);
                                mat4.Data()[i] = v;
                            }
                            mat4.Transpose();

                            if (pDispObj)
                            {
                                Render::Matrix3x4<float> m(mat4);
                                pDispObj->SetMatrix3D(m);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423c8e20
