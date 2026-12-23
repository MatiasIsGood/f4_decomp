// src/f4staging/f4blk_1423d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1423d54e0
namespace f4m_1423d54e0 {
// src: PC_PDB_2019 0x1423d54e0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode): a shared string's node, freed when its count
        // falls to zero
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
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

        // src: PDB 1.10.155 (member, constructor)
        class ASStringNodeHolder
        {
        public:
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (base, constructors, destructor, operator+=, operator+, Append): a counted reference to a
        // string node
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator+=(const ASString& text) { Append(text); }
            ASString operator+(const ASString& text) const;
            void Append(const ASString& text);
        };

        // src: PDB 1.10.155 (CreateConstString, CreateConstStringNode and their parameters)
        class ASStringManager
        {
        public:
            ASString CreateConstString(const char* text)
            {
                return ASString(CreateConstStringNode(text, strlen(text), 0));
            }

            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);
        };

        namespace AS3
        {
            enum BuiltinType : int;
        }

        template <class Kind, int Count>
        class ASStringBuiltinManagerT;

        // src: PDB 1.10.155 (members, CreateConstString): the built-in names, then the manager that makes every other
        // string
        template <>
        class ASStringBuiltinManagerT<AS3::BuiltinType, 65>
        {
        public:
            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

        private:
            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, Release
            // and the helpers it calls): an ActionScript value; its value union as the PDB declares it, of which only
            // the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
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
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    VStruct VS;
                };

                Value(double number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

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
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (member, GetStringManager, AsString)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                ASString AsString(const Value& value);

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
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

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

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
                    // src: PDB 1.10.155 (base, members, toString)
                    class Point : public fl::Object
                    {
                    public:
                        void toString(ASString& result);

                    private:
                        double x;
                        double y;
                    };

                    // ActionScript's Point.toString: appends "(x=<x>, y=<y>)" to the result, each coordinate written as
                    // ActionScript writes a number.
                    void Point::toString(ASString& result)
                    {
                        result += GetStringManager().CreateConstString("(x=") + GetVM().AsString(Value(x)) +
                                  GetStringManager().CreateConstString(", ") + GetStringManager().CreateConstString("y=") +
                                  GetVM().AsString(Value(y)) + GetStringManager().CreateConstString(")");
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d54e0

// @f4 0x1423d5c80
namespace f4m_1423d5c80 {
// src: PC_PDB_2019 0x1423d5c80 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, base classes,
// template arguments)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (struct, T, ExchangeAdd_NoSync)
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* target, T amount) { return _InterlockedExchangeAdd(target, amount); }
    };

    // src: PDB 1.10.155 (class, C2T_union with its members, ExchangeAdd_NoSync): the value passes through a union of
    // the class and the raw type
    template <class Counted>
    class AtomicOps
    {
        union C2T_union
        {
            Counted c;
            AtomicOpsRaw_4ByteImpl::T t;
        };

    public:
        static Counted ExchangeAdd_NoSync(volatile Counted* target, Counted amount)
        {
            C2T_union u;
            u.c = amount;
            u.t = AtomicOpsRaw_4ByteImpl::ExchangeAdd_NoSync(target, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (members with their union, DataDesc with its members, Release, GetLengthFlagBit and GetSize,
    // HeapType with its enumerators, the constructors, the destructor, GetData, the conversion to a C string, ToCStr,
    // GetSize, operator+): a counted UTF-8 string; the low bits of the data pointer hold the heap type
    class String
    {
    public:
        struct DataDesc
        {
            // the last user frees the data
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of Size says whether the length equals the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        String(const char*);
        String(const char*, unsigned __int64);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        String operator+(const char*) const;
        String operator+(const String&) const;

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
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
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, ToCStr, GetSize)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned __int64 GetSize() const { return pNode->Size; }

        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, the destructor, Append, operator+=)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            void Append(const char*, unsigned __int64);
            void Append(const char* text) { Append(text, strlen(text)); }
            void operator+=(const char* text) { Append(text); }
        };
    }

    // a C string and an ActionScript string, joined
    inline String operator+(const char* left, const GFx::ASString& right)
    {
        return String(left) + String(right.ToCStr(), right.GetSize());
    }

    inline String operator+(const String& left, const GFx::ASString& right)
    {
        return left + String(right.ToCStr(), right.GetSize());
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class WeakProxy;
            class VM;

            // src: PDB 1.10.155 (class, members, the kinds and masks used here, Extra with its member and constructor, V1U,
            // V2U, VStruct and VU with their members, the constructor from a number, the destructor, Release and the
            // helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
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
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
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

                Value(double number) : Flags(kNumber)
                {
                    value.VNumber = number;
                }
                ~Value() { Release(); }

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
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AsString)
            class VM
            {
            public:
                ASString AsString(const Value&);
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, the dereference)
            template <class Element>
            class SPtr
            {
            public:
                Element& operator*() const { return *pObject; }

            private:
                Element* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, toString)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void toString(ASString& result);

                    private:
                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    // Appends the vector as "(x=..., y=..., z=...)", each coordinate as ActionScript prints a Number.
                    void Vector3D::toString(ASString& result)
                    {
                        VM& machine = GetVM();

                        result += "(x=" + machine.AsString(Value(x)) +
                                  ", y=" +
                                  machine.AsString(Value(y)) +
                                  ", z=" +
                                  machine.AsString(Value(z)) +
                                  ")";
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d5c80

// @f4 0x1423d5ff0
namespace f4m_1423d5ff0 {
// The object that receives the point lookup: the call is made on its +0x80
// member.  src: reasoned name
struct CallTarget {
    uint8_t pad000[0x80];
    void* m_pObject;        // 0x80
};

// The source of the two coordinates.  src: reasoned name
struct PointSource {
    uint8_t pad000[0x28];
    CallTarget* m_pCall;    // 0x28
    uint8_t pad030[0x20];
    double m_fX;            // 0x50
    double m_fY;            // 0x58
};

// A script value: the type tag, a pointer word and the numeric payload.
// src: reasoned name
struct GFxValue;

extern "C" void FUN_1420c6890(GFxValue* value);
extern "C" void FUN_1420c6b30(GFxValue* value);

struct GFxValue {
    int32_t m_type;         // 0x00
    uint32_t m_pad4;        // 0x04
    uint64_t m_field8;      // 0x08
    double m_number;        // 0x10
    uint64_t m_pad18;       // 0x18

    void SetNumber(double value)
    {
        m_type = 4;
        m_field8 = 0;
        m_number = value;
    }

    ~GFxValue() throw()
    {
        if ((m_type & 0x1f) > 9) {
            unsigned char managed = (unsigned char)((unsigned int)m_type >> 9);
            if (managed & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

// The script method name.  src: STRING "flash.geom.Point"
extern "C" char DAT_142eb3c50[];

extern "C" void FUN_1420dc340(void* object, void* out, void* argument, const char* name,
                              int count, GFxValue* values);

// Looks the point up on the script object and leaves the result in the caller's
// out value.  src: reasoned name
void FUN_1423d5ff0(PointSource* self, void* argument)
{
    GFxValue values[2];
    values[0].SetNumber(self->m_fX);
    values[1].SetNumber(self->m_fY);

    void* out;
    FUN_1420dc340(self->m_pCall->m_pObject, &out, argument, DAT_142eb3c50, 2, values);
}
}   // namespace f4m_1423d5ff0
