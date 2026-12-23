// src/f4staging/f4blk_1421c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421cf560
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421cf560 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::UserDataState::Data vftable (unnamed in the symbol map)
extern const void* const DAT_142ec9560[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // stand-in: only the auto-heap allocation (slot 14) is reached here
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
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // stand-in for RefCountBase<C, Stat>: the derived vftable is unnamed, so it is stored here by hand
    template <class C, int Stat>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    public:
        RefCountBase(const void* const* vt) { *reinterpret_cast<const void* const**>(this) = vt; }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        Ptr& operator=(C& p)
        {
            if (pObject)
                pObject->Release();
            pObject = &p;
            return *this;
        }

        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        enum StateType
        {
            State_UserData = 7
        };

        class StateData
        {
        public:
            class Interface
            {
            };
        };

        class State
        {
        public:
            StateData::Interface* pInterface;
            void* pData;
        };

        class StateBag
        {
        public:
            const State* GetState(StateType state) const;
            void SetStateVoid(StateData::Interface* pi, void* data);

            void* pData;
        };

        class UserDataState
        {
        public:
            class SF_NOVTABLE Data : public RefCountBase<Data, 2>
            {
            public:
                enum
                {
                    Data_RendererFloat = 2
                };

                Data() : RefCountBase<Data, 2>(DAT_142ec9560), RendererFloat(0), RendererMatrixSet(false), Flags(0)
                {
                }

                StringLH StringVal;
                float RendererFloat;
                bool RendererMatrixSet;
                unsigned Flags;
            };
        };

        class ContextImpl
        {
        public:
            class EntryPage;

            class EntryData
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                StateBag States;
            };

            class SnapshotPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                EntryData* pData[1];
            };

            class Entry
            {
            public:
                EntryPage* GetEntryPage() const;
                const EntryData* getReadOnlyDataBase() const;

            protected:
                EntryData* getWritableData(unsigned changeBits);

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
            };

            class EntryPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                SnapshotPage* pSnapshotPage;
                void* unk28;
                void* unk30;
                Entry Entries[1];
            };
        };

        inline ContextImpl::EntryPage* ContextImpl::Entry::GetEntryPage() const
        {
            return (EntryPage*)((UPInt)this & ~(UPInt)0xfff);
        }

        struct EntryRef
        {
            EntryRef(ContextImpl::EntryPage* page, unsigned index) : pPage(page), Index(index) {}
            const ContextImpl::EntryData* Get() const;

            ContextImpl::EntryPage* pPage;
            unsigned Index;
        };

        inline const ContextImpl::EntryData* GetEntryData(const EntryRef& ref)
        {
            return ref.pPage->pSnapshotPage->pData[ref.Index];
        }

        inline const ContextImpl::EntryData* EntryRef::Get() const
        {
            return pPage->pSnapshotPage->pData[Index];
        }

        inline const ContextImpl::EntryData* ContextImpl::Entry::getReadOnlyDataBase() const
        {
            EntryPage* page = GetEntryPage();
            return EntryRef(page, (unsigned)(this - page->Entries)).Get();
        }

        class TreeNode : public ContextImpl::Entry
        {
        public:
            typedef ContextImpl::EntryData NodeData;

            enum
            {
                Change_State_UserData = 0x400000
            };

            NodeData* GetWritableData(unsigned changeBits) { return getWritableData(changeBits); }
            const NodeData* GetReadOnlyData() const { return getReadOnlyDataBase(); }

            template <class S>
            const S* GetState() const
            {
                return (const S*)GetReadOnlyData()->States.GetState(State_UserData);
            }

            void SetRendererFloat(float f);
        };
    }
}

// Scaleform::Render::UserDataState::InterfaceImpl
extern Scaleform::Render::StateData::Interface DAT_146591a90;

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1421cf560
        void TreeNode::SetRendererFloat(float f)
        {
            NodeData* pdata = GetWritableData(Change_State_UserData);
            Ptr<UserDataState::Data> data;
            const State* pstate = GetState<State>();
            if (pstate)
                data = (UserDataState::Data*)pstate->pData;
            else
                data = *new (DAT_146577eb0->AllocAutoHeap(this, sizeof(UserDataState::Data), &AllocInfo(2))) UserDataState::Data;
            data->Flags |= UserDataState::Data::Data_RendererFloat;
            data->RendererFloat = f;
            pdata->States.SetStateVoid(&DAT_146591a90, data.GetPtr());
        }
    }
}
}   // namespace f4m_1421cf560
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421cf690
namespace f4m_1421cf690 {
extern const void* const DAT_142ec9560[];

namespace Scaleform
{
    struct AllocInfo
    {
        unsigned int StatId;
    };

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
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info);
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;

        RefCountImplCore() : RefCount(1) {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    class String
    {
    public:
        uint64_t heapTypeBits;

        void operator=(const char* str);
    };

    class StringLH : public String
    {
    public:
        StringLH();
        using String::operator=;
    };

    namespace Render
    {
        namespace StateData
        {
            class Interface;
        }

        enum StateType
        {
            State_UserData = 7
        };

        class State
        {
        public:
            StateData::Interface* pInterface;
            void* pData;
        };

        class StateBag
        {
        public:
            const State* GetState(StateType type) const;
            void SetStateVoid(StateData::Interface* pinterface, void* pdata);
        };

        struct UserDataStateBase
        {
            RefCountImplCore core;

            UserDataStateBase()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ec9560;
            }
        };

        struct UserDataStateData : public UserDataStateBase
        {
            StringLH RendererString;
            float RendererFloat;
            bool DisableBatching;
            uint8_t pad1D;
            uint16_t pad1E;
            unsigned int Flags;

            UserDataStateData()
                : RendererString()
                , RendererFloat(0.0f)
                , DisableBatching(false)
                , Flags(0)
            {
            }

            static void* operator new(size_t size, const void* pthis);
            static void operator delete(void*, const void*) {}
        };

        namespace ContextImpl
        {
            class EntryData
            {
            public:
                uint64_t unk00, unk08, unk10, unk18;
                uint64_t unk20, unk28, unk30, unk38;
                StateBag States;
            };

            struct SnapshotPage
            {
                uint64_t unk00, unk08, unk10, unk18, unk20;
                EntryData* pData[1];
            };

            struct EntryPageBase
            {
                uint64_t unk00, unk08, unk10, unk18;
                SnapshotPage* pDisplayPage;
                uint64_t unk28, unk30;
            };

            class Entry;

            struct EntryPos
            {
                EntryPageBase* pPage;
                unsigned int Index;

                EntryPos(const Entry* pentry);

                const EntryData* GetDisplayData() const
                {
                    return pPage->pDisplayPage->pData[Index];
                }
            };

            class Entry
            {
            public:
                uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;

                const EntryData* GetReadOnlyData() const
                {
                    const EntryPos& pos = EntryPos(this);
                    return pos.GetDisplayData();
                }

            protected:
                EntryData* getWritableData(unsigned int changeBits);
            };

            inline EntryPos::EntryPos(const Entry* pentry)
            {
                pPage = reinterpret_cast<EntryPageBase*>(
                    reinterpret_cast<uintptr_t>(pentry) & ~static_cast<uintptr_t>(0xFFF));
                const Entry* entries = reinterpret_cast<const Entry*>(pPage + 1);
                Index = static_cast<unsigned int>(pentry - entries);
            }
        }

        class TreeNode : public ContextImpl::Entry
        {
        public:
            const State* GetState(StateType type) const
            {
                return GetReadOnlyData()->States.GetState(type);
            }

            void SetRendererString(const char* str);
        };
    }
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern Scaleform::Render::StateData::Interface DAT_146591a90;

inline void* Scaleform::Render::UserDataStateData::operator new(size_t size, const void* pthis)
{
    Scaleform::AllocInfo info;
    info.StatId = 2;
    return DAT_146577eb0->AllocAutoHeap(pthis, size, &info);
}

// src: PC_PDB_2019 0x1421cf690
void Scaleform::Render::TreeNode::SetRendererString(const char* str)
{
    ContextImpl::EntryData* pwrite = getWritableData(0x400000);
    const State* pstate = GetState(State_UserData);
    UserDataStateData* pdata;
    if (pstate)
    {
        pdata = static_cast<UserDataStateData*>(pstate->pData);
        if (pdata)
        {
            reinterpret_cast<RefCountVImpl*>(pdata)->AddRef();
        }
    }
    else
    {
        pdata = new (this) UserDataStateData();
    }

    pdata->RendererString = str;
    pdata->Flags |= 1;
    pwrite->States.SetStateVoid(&DAT_146591a90, pdata);
    reinterpret_cast<RefCountVImpl*>(pdata)->Release();
}
}   // namespace f4m_1421cf690
