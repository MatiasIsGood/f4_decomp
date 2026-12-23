// src/f4staging/f4blk_1423d0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1423d0550
namespace f4m_1423d0550 {
// src: PC_PDB_2019 0x1423d0550 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, Invert, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void Invert();

            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, invert and its parameter)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void invert(bool& result);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.invert(): the matrix is inverted in place, and the display object it
                    // belongs to, if any, takes it on; the result is always true.
                    void Matrix3D::invert(bool& result)
                    {
                        mat4.Invert();

                        if (pDispObj)
                        {
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }

                        result = true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d0550

// @f4 0x1423d0be0
namespace f4m_1423d0be0 {
// src: PC_PDB_2019 0x1423d0be0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts, virtual slots, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, the member access, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        Element* operator->() const { return pObject; }
        operator Element*() const { return pObject; }

    private:
        Element* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): a pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        template <class Element>
        class Matrix2x4Data;

        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity): a 2D transform, two rows
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }
        };

        // src: PDB 1.10.155 (member); the float form is aligned as the library declares it
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors, assignment, Set overloads, SetIdentity, Clear, Data, the element
        // access): a 3D transform, four rows
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& other) { *this = other; }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            Element* Data() { return &this->M[0][0]; }
            const Element* Data() const { return &this->M[0][0]; }
            Element operator[](int pos) const { return Data()[pos]; }

            const Matrix4x4& operator=(const Matrix4x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix4x4& other) { Set(&other.M[0][0], 16); }
        };

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member), aligned as the library declares it
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, the constructor from a Matrix4x4, Tx / Ty / Tz, GetRotation, GetEulerAngles, the
        // scales): a 3D transform, three rows; the translation is the last column
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            // the first three rows
            Matrix3x4(const Matrix4x4<Element>& source)
            {
                this->M[0][0] = source.M[0][0];
                this->M[0][1] = source.M[0][1];
                this->M[0][2] = source.M[0][2];
                this->M[0][3] = source.M[0][3];
                this->M[1][0] = source.M[1][0];
                this->M[1][1] = source.M[1][1];
                this->M[1][2] = source.M[1][2];
                this->M[1][3] = source.M[1][3];
                this->M[2][0] = source.M[2][0];
                this->M[2][1] = source.M[2][1];
                this->M[2][2] = source.M[2][2];
                this->M[2][3] = source.M[2][3];
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }

            // the rotation about each axis, in radians
            void GetRotation(Element* eX, Element* eY, Element* eZ) const { GetEulerAngles(eX, eY, eZ); }

            // the length of each column
            Element GetXScale() const
            {
                return sqrtf(this->M[0][0] * this->M[0][0] + this->M[1][0] * this->M[1][0] +
                             this->M[2][0] * this->M[2][0]);
            }

            Element GetYScale() const
            {
                return sqrtf(this->M[0][1] * this->M[0][1] + this->M[1][1] * this->M[1][1] +
                             this->M[2][1] * this->M[2][1]);
            }

            Element GetZScale() const
            {
                return sqrtf(this->M[0][2] * this->M[0][2] + this->M[1][2] * this->M[1][2] +
                             this->M[2][2] * this->M[2][2]);
            }

        private:
            void GetEulerAngles(Element* eX, Element* eY, Element* eZ) const;
        };

        // src: PDB 1.10.155 (enumeration, the enumerator used here)
        enum TreeNodeFlags
        {
            NF_3D = 0x200
        };

        namespace ContextImpl
        {
            struct SnapshotPage;

            // src: PDB 1.10.155 (slot 0, member): the data of a render tree entry
            class EntryData
            {
            public:
                virtual ~EntryData();

                uint8_t unknown008[0x2];
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (size, GetReadOnlyDataBase): an entry of the render tree; entries live in pages
            // aligned on 4 KB
            class Entry
            {
            public:
                const EntryData* GetReadOnlyDataBase() const;

            private:
                uint8_t unknown000[0x38];
            };

            // src: PDB 1.10.155 (member)
            struct EntryPageBase
            {
                uint8_t unknown000[0x20];
                SnapshotPage* pSnapshotPage;
                uint8_t unknown028[0x10];
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (member)
            struct SnapshotPage
            {
                uint8_t unknown000[0x28];
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetData): an entry's page and its index in it
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                // the entry's data in the page's current snapshot
                EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            inline const EntryData* Entry::GetReadOnlyDataBase() const { return EntryRef(this).GetData(); }
        }

        // src: PDB 1.10.155 (base, NodeData with its base and Is3D, GetReadOnlyData, Is3D): a node of the render tree
        class TreeNode : public ContextImpl::Entry
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                bool Is3D() const { return (Flags & NF_3D) != 0; }
            };

            const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(GetReadOnlyDataBase()); }
            bool Is3D() const { return GetReadOnlyData()->Is3D(); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0, 5 and 53 with their names, GeomDataType with its members and
        // constructor, GetGeomData, SetGeomData, Is3D, Clear3D and their parameters, the member pRenNode); the slots
        // this function does not call are named by their vtable offsets (slot 1 as unknownVirtual008, its offset name
        // being a field's)
        class DisplayObjectBase
        {
        public:
            // the display object's position (in twips), scales (in percent) and rotations (in degrees)
            struct GeomDataType : public NewOverrideBase<322>
            {
                GeomDataType()
                {
                    X = Y = 0;
                    Rotation = 0;
                    XScale = YScale = 100;
                    Z = XRotation = YRotation = 0;
                    ZScale = 100;
                }

                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);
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
            virtual void SetAcceptAnimMoves(bool accept);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& gd);
            bool Is3D() const { return (pRenNode && pRenNode->Is3D()); }
            void Clear3D(bool bInherit);

        private:
            uint8_t unknown008[0x40];
            Ptr<Render::TreeNode> pRenNode;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Value;
            class Traits;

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

            // src: PDB 1.10.155 (member)
            template <class T>
            class SPtr
            {
            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, member)
            class Object : public GASRefCountBase
            {
            private:
                SPtr<Traits> pTraits;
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

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, GetMatrix3DF)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<float> GetMatrix3DF() const;

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // Matrix3D::GetMatrix3DF is defined here, written inline only so the checker accepts a second
                    // definition; the original unit defined it beside this function, and the compiler keeps it out of
                    // line as in the game. The matrix as floats.
                    inline Render::Matrix4x4<float> Matrix3D::GetMatrix3DF() const
                    {
                        Render::Matrix4x4<float> converted;
                        for (int index = 0; index < 16; index++)
                        {
                            converted.Data()[index] = (float)mat4[index];
                        }
                        return converted;
                    }

                    // src: PDB 1.10.155 (base, member, matrix3DSet)
                    class Transform : public fl::Object
                    {
                    public:
                        void matrix3DSet(const Value& result, Matrix3D* value);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.matrix3D setter. With a matrix, the display object takes it (its
                    // translation turned into twips) as its 3D matrix, and its position, rotations (in degrees) and
                    // scales (in percent) are updated to match. Without one, any 3D is cleared. Either way the
                    // object stops following its timeline's moves.
                    void Transform::matrix3DSet(const Value& result, Matrix3D* value)
                    {
                        if (pDispObj)
                        {
                            if (value)
                            {
                                Render::Matrix4x4<float> mat4 = value->GetMatrix3DF();
                                Render::Matrix3x4<float> mat(mat4);

                                mat.Tx() = Render::PixelsToTwips(mat.Tx());
                                mat.Ty() = Render::PixelsToTwips(mat.Ty());
                                mat.Tz() = Render::PixelsToTwips(mat.Tz());
                                pDispObj->SetMatrix3D(mat);

                                DisplayObjectBase::GeomDataType geomData;
                                pDispObj->GetGeomData(geomData);
                                geomData.X = (int)mat.Tx();
                                geomData.Y = (int)mat.Ty();
                                geomData.Z = (int)mat.Tz();

                                float ex, ey, ez;
                                mat.GetRotation(&ex, &ey, &ez);

                                geomData.Rotation = double(ez) * 180.0 / 3.14159265358979323846;
                                geomData.XRotation = double(ex) * 180.0 / 3.14159265358979323846;
                                geomData.YRotation = double(ey) * 180.0 / 3.14159265358979323846;
                                geomData.XScale = mat.GetXScale() * 100;
                                geomData.YScale = mat.GetYScale() * 100;
                                geomData.ZScale = mat.GetZScale() * 100;
                                pDispObj->SetGeomData(geomData);
                            }
                            else if (pDispObj->Is3D())
                            {
                                pDispObj->Clear3D(false);
                            }
                            pDispObj->SetAcceptAnimMoves(false);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d0be0
