// src/f4staging/f4blk_1421e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e7bf0
namespace f4m_1421e7bf0 {
// src: PC_PDB_2019 0x1421e7bf0 (function name, class names)
// src: PDB 1.10.155 (members, local and helper names, layouts, base classes, template arguments, slots)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots up to Free)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int StatId>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* source)
        {
            if (source)
            {
                source->AddRef();
            }
            pObject = source;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Matrix2x4;
        template <class T> class Matrix3x4;

        // src: PDB 1.10.155 (members)
        template <>
        class Matrix2x4<float>
        {
        public:
            float M[2][4];
        };

        // src: PDB 1.10.155 (members)
        template <>
        class Matrix3x4<float>
        {
        public:
            float M[3][4];
        };

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (member, AddRef, Release, destroyHelper)
            class Entry
            {
            public:
                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

                uint8_t unknown000[0x8];
                unsigned __int64 RefCount;

            protected:
                void destroyHelper();
            };
        }

        // src: PDB 1.10.155 (base, Clear3D, SetMatrix, SetMatrix3D, SetOrigScale9Parent)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            void Clear3D();
            void SetMatrix(const Matrix2x4<float>& matrix);
            void SetMatrix3D(const Matrix3x4<float>& matrix);
            void SetOrigScale9Parent(TreeNode* parent);
        };
    }

    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;
        class MovieImpl;

        // src: PDB 1.10.155 (FindDisplayIndex, InsertIntoRenderTree)
        class DisplayList
        {
            friend class DisplayObjectBase;

        public:
            __int64 FindDisplayIndex(const DisplayObjectBase* object) const;

        private:
            void InsertIntoRenderTree(DisplayObjectBase* container, unsigned __int64 position);
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (base, members, IndirectTransformDataType, HasIndirectTransform, GetMovieImpl, GetRenderNode, RemoveIndirectTransform)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            struct IndirectTransformDataType : public NewOverrideBase<322>
            {
                Render::Matrix3x4<float> OrigTransformMatrix;
                bool IsOrig3D;
            };

            Render::TreeNode* GetRenderNode() const;
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // 0x8000 in Flags: the object has an indirect transform
            bool HasIndirectTransform() const { return (Flags & 0x8000) != 0; }

        protected:
            void RemoveIndirectTransform();

        public:
            uint8_t unknown010[0x10];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x38];
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (member, GetDisplayList)
        class DisplayObjContainer : public DisplayObjectBase
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            uint8_t unknown070[0x68];
            DisplayList mDisplayList;
        };

        // src: PDB 1.10.155 (IndirectTransPair with its members, RemoveIndirectTransformPair)
        class MovieImpl
        {
        public:
            struct IndirectTransPair
            {
                Ptr<Render::TreeNode> TransformParent;
                Ptr<DisplayObjectBase> Obj;
                Ptr<DisplayObjContainer> OriginalParent;
                int OrigParentDepth;
            };

            IndirectTransPair RemoveIndirectTransformPair(DisplayObjectBase* target);
        };

        void DisplayObjectBase::RemoveIndirectTransform()
        {
            if (HasIndirectTransform())
            {
                Ptr<Render::TreeNode> node = GetRenderNode();

                // put back the transform the node had before the indirect one
                if (!pIndXFormData->IsOrig3D)
                {
                    node->Clear3D();
                    node->SetMatrix(reinterpret_cast<const Render::Matrix2x4<float>&>(pIndXFormData->OrigTransformMatrix));
                }
                else
                {
                    node->SetMatrix3D(pIndXFormData->OrigTransformMatrix);
                }
                delete pIndXFormData;
                pIndXFormData = 0;
                Flags &= ~0x8000;

                // the movie drops its record; the object goes back into its first parent's render tree
                MovieImpl::IndirectTransPair p = GetMovieImpl()->RemoveIndirectTransformPair(this);
                if (p.OriginalParent.pObject)
                {
                    DisplayList& list = p.OriginalParent->GetDisplayList();
                    __int64 index = list.FindDisplayIndex(this);
                    if (index != -1)
                    {
                        list.InsertIntoRenderTree(p.OriginalParent.pObject, index);
                    }
                }

                node->SetOrigScale9Parent(0);
            }
        }
    }
}
}   // namespace f4m_1421e7bf0
