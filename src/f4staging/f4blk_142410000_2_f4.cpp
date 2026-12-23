// src/f4staging/f4blk_142410000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142412920
namespace f4m_142412920 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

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
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        };

        class ASString
        {
        public:
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }

            ASStringNode* pNode;
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;
        };

        class IMEManagerBase : public State
        {
        public:
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual void vf80();
            virtual void vf88();
            virtual void vf90();
            virtual void vf98();
            virtual void vfa0();
            virtual void vfa8();
            virtual const wchar_t* GetCompositionString();
            virtual void vfb8();
            virtual void vfc0();
            virtual void vfc8();
            virtual void vfd0();
            virtual void vfd8();
            virtual void vfe0();
            virtual void vfe8();
            virtual void vff0();
            virtual void vff8();
            virtual void vf100();
            virtual String GetOSVersion();
        };

        // stand-in: the state bag sits at 0x10
        class MovieImpl
        {
        public:
            Ptr<IMEManagerBase> GetIMEManager() const { return *static_cast<IMEManagerBase*>(States.GetStateAddRef(State::State_IMEManager)); }

            void* unk00[2];
            StateBag States;
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[90];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    class IMEEx : public Class
                    {
                    public:
                        void GetCompositionString(ASString& result);
                        void GetOSVersion(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142412920
                    void IMEEx::GetCompositionString(ASString& result)
                    {
                        MovieImpl* movie = GetVM().GetMovieRoot()->GetMovieImpl();
                        if (movie)
                        {
                            IMEManagerBase* pime = movie->GetIMEManager();
                            if (pime)
                            {
                                String str(pime->GetCompositionString());
                                result.AssignNode(result.GetManager()->CreateStringNode(str.ToCStr(), str.GetSize()));
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142412920

// @f4 0x142412b60
namespace f4m_142412b60 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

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
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        };

        class ASString
        {
        public:
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }

            ASStringNode* pNode;
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;
        };

        class IMEManagerBase : public State
        {
        public:
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual void vf80();
            virtual void vf88();
            virtual void vf90();
            virtual void vf98();
            virtual void vfa0();
            virtual void vfa8();
            virtual const wchar_t* GetCompositionString();
            virtual void vfb8();
            virtual void vfc0();
            virtual void vfc8();
            virtual void vfd0();
            virtual void vfd8();
            virtual void vfe0();
            virtual void vfe8();
            virtual void vff0();
            virtual void vff8();
            virtual void vf100();
            virtual String GetOSVersion();
        };

        // stand-in: the state bag sits at 0x10
        class MovieImpl
        {
        public:
            Ptr<IMEManagerBase> GetIMEManager() const { return *static_cast<IMEManagerBase*>(States.GetStateAddRef(State::State_IMEManager)); }

            void* unk00[2];
            StateBag States;
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[90];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    class IMEEx : public Class
                    {
                    public:
                        void GetCompositionString(ASString& result);
                        void GetOSVersion(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142412b60
                    void IMEEx::GetOSVersion(ASString& result)
                    {
                        MovieImpl* movie = GetVM().GetMovieRoot()->GetMovieImpl();
                        if (movie)
                        {
                            IMEManagerBase* pime = movie->GetIMEManager();
                            if (pime)
                            {
                                String str = pime->GetOSVersion();
                                result.AssignNode(result.GetManager()->CreateStringNode(str.ToCStr(), str.GetSize()));
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142412b60
