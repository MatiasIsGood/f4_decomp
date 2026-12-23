// src/f4staging/f4blk_142490000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142492af0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142492af0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The scrap allocator functor reverts to the base table after each array operation.
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
struct ScrapFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
    BSTArrayBase::IAllocatorFunctor& GetFunctor() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }
    explicit ScrapFunctor(BSScrapArrayAllocator* owner) : vtable(DAT_142c49db8), allocator(owner) {}
    void Release() { vtable = DAT_142c496c8; }
};
class BSPathingRequest;
struct IPathSmootherRayCast;
struct ISmoothingRayValidator;
struct IPathingNodeGenerator;

class MovementMessage : public BSIntrusiveRefCounted
{
  public:
    virtual ~MovementMessage();
    virtual void Unknown01();
    virtual unsigned GetType() const;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(T* p) { _InterlockedIncrement(Count(p)); }
    static long* Count(T* p) { return reinterpret_cast<long*>(&p->uiRefCount); }
    static long DecRef(T* p) { return _InterlockedDecrement(Count(p)); }
    static void Release(T* p)
    {
        if (p && DecRef(p) == 0)
            delete p;
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    typedef RefCount<T> Policy;
    T* pPtr;
    void Set(T* value) { pPtr = value; }
    BSTSmartPointer() : pPtr(0) {}
    T* get() const { return pPtr; }
    T* operator->() const { return get(); }
    operator bool() const { return get() != 0; }

    ~BSTSmartPointer() { Policy::Release(get()); }
    BSTSmartPointer& operator=(const BSTSmartPointer& r)
    {
        T* old = get();
        T* p = r.get();
        if (p != old)
        {
            if (p)
                Policy::AddRef(p);
            Set(p);
            if (old)
                Policy::Release(old);
        }
        return *this;
    }
    void reset()
    {
        T* old = get();
        if (old)
        {
            Set(0);
            Policy::Release(old);
        }
    }
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
  public:
    __forceinline BSScrapArray() {}
    bool HasStorage() { return begin() != 0; }
    T& front() { return (*this)[0]; }
    const T& front() const { return (*this)[0]; }
    void SetSize(unsigned n) { size = n; }
    unsigned GetSize() const { return size; }
    const T& back() const { return (*this)[GetSize() - 1]; }
    __forceinline explicit BSScrapArray(unsigned count)
    {
        SetSize(0);
        ScrapFunctor functor(&GetAllocator());
        bool ok = InitialReserve(functor.GetFunctor(), count, sizeof(T));
        functor.Release();
        if (ok)
        {
            for (unsigned i = 0; i < count; ++i)
                Construct(i);
            SetSize(count);
        }
    }
    __forceinline void Reserve(unsigned count)
    {
        ScrapFunctor functor(&GetAllocator());
        InitialReserve(functor.GetFunctor(), count, sizeof(T));
        functor.Release();
    }
    __forceinline void Construct(unsigned index, const T& item) { new (&(*this)[index]) T(item); }
    __forceinline void Construct(unsigned index) { new (&(*this)[index]) T; }
    __forceinline uint32_t AddSlot()
    {
        ScrapFunctor functor(&GetAllocator());
        uint32_t index = AddUninitialized(functor.GetFunctor(), GetAllocator().QAllocSize(), sizeof(T));
        functor.Release();
        return index;
    }
    __forceinline void Add(const T& item)
    {
        uint32_t index = AddSlot();
        if (index != 0xffffffff)
            Construct(index, item);
    }
    __forceinline void AddDefault()
    {
        uint32_t index = AddSlot();
        if (index != 0xffffffff)
            Construct(index);
    }
    static __forceinline void DestroyRange(T* p, unsigned n)
    {
        for (unsigned i = 0; i < n; ++i)
            p[i].~T();
    }
    __forceinline ~BSScrapArray()
    {
        if (HasStorage())
        {
            DestroyRange(begin(), GetSize());
            Deallocate();
            SetSize(0);
        }
    }
    BSScrapArrayAllocator& GetAllocator() { return *this; }
    const BSScrapArrayAllocator& GetAllocator() const { return *this; }
    const T* GetBuffer() const { return static_cast<const T*>(GetAllocator().data); }
    T* GetBuffer() { return static_cast<T*>(GetAllocator().QBuffer()); }
    T* begin() { return GetBuffer(); }
    const T* begin() const { return GetBuffer(); }
    const T* GetAt(unsigned i) const { return begin() + i; }
    T* GetAt(unsigned i) { return begin() + i; }
    T& operator[](unsigned i) { return *GetAt(i); }
    const T& operator[](unsigned i) const { return *GetAt(i); }
};

struct BSFastNavmeshTriangleHandle
{
    void* pNavmesh;
    unsigned short usTriangle;
    unsigned short GetTriangle() const { return usTriangle; }
    void* GetNavmesh() const { return pNavmesh; }
    BSFastNavmeshTriangleHandle() {}
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& r)
        : pNavmesh(r.GetNavmesh()), usTriangle(r.GetTriangle())
    {
    }
    BSFastNavmeshTriangleHandle& operator=(const BSFastNavmeshTriangleHandle& r)
    {
        pNavmesh = r.GetNavmesh();
        usTriangle = r.GetTriangle();
        return *this;
    }
};
struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriangleHandle hTriangle;
    NiPoint3 Location;
    const BSFastNavmeshTriangleHandle& GetHandle() const { return hTriangle; }
    const NiPoint3& GetPosition() const { return Location; }
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& rhs)
        : hTriangle(rhs.GetHandle()), Location(rhs.GetPosition())
    {
    }
    BSFastNavmeshTriLocation& operator=(const BSFastNavmeshTriLocation& rhs)
    {
        hTriangle = rhs.GetHandle();
        Location = rhs.GetPosition();
        return *this;
    }
};
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriangleHandle hTriangle;
    int iEdge;
};

struct SplitLocation
{
    BSFastNavmeshTriLocation TriLocation;
    BSTSmartPointer<MovementMessage> spAction;
    SplitLocation() {}
    const BSFastNavmeshTriLocation& GetLocation() const { return TriLocation; }
    const BSTSmartPointer<MovementMessage>& GetAction() const { return spAction; }
    BSFastNavmeshTriLocation& GetLocation() { return TriLocation; }
    BSTSmartPointer<MovementMessage>& GetAction() { return spAction; }
    void CopyPosition(const NiPoint3& pos)
    {
        TriLocation.Location.x = pos.x;
        TriLocation.Location.y = pos.y;
        TriLocation.Location.z = pos.z;
    }
    SplitLocation& operator=(const SplitLocation& r)
    {
        TriLocation.hTriangle = r.GetLocation().GetHandle();
        CopyPosition(r.GetLocation().GetPosition());
        GetAction() = r.GetAction();
        return *this;
    }
};
struct SplitData
{
    SplitLocation First;
    SplitLocation Second;
};
struct Segment
{
    __forceinline Segment() {}
    void SetStart(const SplitLocation& start) { GetStart() = start; }
    void SetEnd(const SplitLocation& end) { GetEnd() = end; }
    SplitLocation& GetStart() { return Start; }
    SplitLocation& GetEnd() { return End; }
    BSScrapArray<BSFastNavmeshTriLocation>& GetNodes() { return Nodes; }
    BSScrapArray<BSFastNavmeshEdgeHandle>& GetLinks() { return Links; }
    void AddNode(const BSFastNavmeshTriLocation& node) { GetNodes().Add(node); }
    void AddLink(const BSFastNavmeshEdgeHandle& link) { GetLinks().Add(link); }
    __forceinline ~Segment() {}
    SplitLocation Start;
    SplitLocation End;
    BSScrapArray<BSFastNavmeshTriLocation> Nodes;
    BSScrapArray<BSFastNavmeshEdgeHandle> Links;
};

class BSPathingNode
{
  public:
    ~BSPathingNode();
    void SetActionAtNode(const BSTSmartPointer<MovementMessage>& aspActionAtNode);
    char pad00[0x30];
    BSTSmartPointer<MovementMessage> spAction;
    char pad38[0x10];
};
// AppendTo receives the destination array at its first member, the node buffer pointer.
extern bool FUN_1424959e0(const BSScrapArray<BSPathingNode>* self, void* arDestArray);

class BSPathingSolution
{
  public:
    char pad00[0x90];
    BSPathingNode* GetLastNode();
    BSPathingNode* pNodes;
    uint32_t uiNodeCapacity;
    uint32_t pad9c;
    uint32_t uiNodeCount;
};
class MovementMessageJump : public MovementMessage
{
  public:
    static unsigned GetClassType();
};

struct ITrianglePathSplitter
{
    virtual ~ITrianglePathSplitter();
    virtual bool SplitPath(const BSFastNavmeshTriLocation& arFrom, const BSFastNavmeshEdgeHandle& arLink,
                           const BSFastNavmeshTriLocation& arTo, SplitData& arSplitData);
    virtual bool SetupSegment(const Segment& arSegment, BSScrapArray<BSPathingNode>& arNodes,
                              ISmoothingRayValidator*& aprValidator, IPathingNodeGenerator*& aprGenerator);
};

class BSPathSmootherPOVSearch;
extern void FUN_1424cc740(BSPathSmootherPOVSearch* self, BSPathingRequest& arRequest,
                          BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                          const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                          const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks, IPathSmootherRayCast& arRayCast,
                          ISmoothingRayValidator& arValidator, IPathingNodeGenerator& arGenerator);
extern void FUN_1424cc940(BSPathSmootherPOVSearch* self);
class BSPathSmootherPOVSearch
{
  public:
    __forceinline BSPathSmootherPOVSearch(BSPathingRequest& arRequest,
                                          BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                                          const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                                          const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks,
                                          IPathSmootherRayCast& arRayCast, ISmoothingRayValidator& arValidator,
                                          IPathingNodeGenerator& arGenerator)
    {
        FUN_1424cc740(this, arRequest, arBadNodes, arNodes, arLinks, arRayCast, arValidator, arGenerator);
    }
    __forceinline ~BSPathSmootherPOVSearch() { FUN_1424cc940(this); }
    bool SmoothPath(const BSFastNavmeshTriLocation& arStartTriLocation,
                    const BSFastNavmeshTriLocation& arGoalTriLocation);
    char pad00[0x300];
};

class BSPathing
{
  public:
    bool PiecewiseSmoothPath(BSPathingRequest& arRequest, BSPathingSolution& arSolution,
                             IPathSmootherRayCast& arPreferredRayCast, ITrianglePathSplitter& arPathSplitter,
                             const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                             const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks) const;
};

// src: PC_PDB_2019 0x142492af0
bool BSPathing::PiecewiseSmoothPath(BSPathingRequest& arRequest, BSPathingSolution& arSolution,
                                    IPathSmootherRayCast& arPreferredRayCast, ITrianglePathSplitter& arPathSplitter,
                                    const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation,
                                    BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                                    const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                                    const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks) const
{
    BSScrapArray<Segment> Segments(1);
    Segments.front().GetStart().GetLocation() = arNodes.front();
    Segments.front().GetStart().GetLocation().Location = arStartLocation;
    Segments.front().GetStart().GetAction().reset();
    unsigned currentSegment = 0;
    for (unsigned i = 0; i < arLinks.GetSize(); ++i)
    {
        SplitData splitData;
        const BSFastNavmeshEdgeHandle* links = arLinks.begin();
        const BSFastNavmeshTriLocation& from = arNodes.begin()[i];
        if (!arPathSplitter.SplitPath(from, links[i], arNodes[i + 1], splitData))
        {
            Segments[currentSegment].AddNode(arNodes[i]);
            Segments[currentSegment].AddLink(arLinks[i]);
        }
        else
        {
            Segments[currentSegment].AddNode(arNodes[i]);
            Segments[currentSegment].SetEnd(splitData.First);
            Segments.AddDefault();
            ++currentSegment;
            Segments[currentSegment].SetStart(splitData.Second);
        }
    }
    Segments[currentSegment].AddNode(arNodes.back());
    Segments[currentSegment].GetEnd().GetLocation() = arNodes.back();
    Segments[currentSegment].GetEnd().GetLocation().Location = arGoalLocation;
    Segments[currentSegment].GetEnd().GetAction().reset();
    bool result = true;
    for (unsigned segmentIndex = 0; segmentIndex < Segments.GetSize() && result; ++segmentIndex)
    {
        const Segment& segment = Segments.begin()[segmentIndex];
        BSScrapArray<BSPathingNode> segmentNodes;
        segmentNodes.Reserve(32);
        ISmoothingRayValidator* prayValidator = 0;
        IPathingNodeGenerator* pnodeGenerator = 0;
        result = arPathSplitter.SetupSegment(segment, segmentNodes, prayValidator, pnodeGenerator);
        if (result)
        {
            BSPathSmootherPOVSearch pathSmoother(arRequest, arBadNodes, Segments[segmentIndex].GetNodes(),
                                                 Segments[segmentIndex].GetLinks(), arPreferredRayCast, *prayValidator,
                                                 *pnodeGenerator);
            result = pathSmoother.SmoothPath(Segments[segmentIndex].GetStart().GetLocation(),
                                             Segments[segmentIndex].GetEnd().GetLocation());
            if (segmentNodes.GetSize() >= 2)
            {
                unsigned firstIndex = arSolution.uiNodeCount;
                FUN_1424959e0(&segmentNodes, &arSolution.pNodes);
                unsigned newCount = arSolution.uiNodeCount;
                arSolution.pNodes[firstIndex].SetActionAtNode(Segments[segmentIndex].GetStart().GetAction());
                if (result)
                    arSolution.pNodes[newCount - 1].SetActionAtNode(Segments[segmentIndex].GetEnd().GetAction());
            }
            else if (segmentIndex != 0 && arSolution.GetLastNode()->spAction &&
                     arSolution.GetLastNode()->spAction->GetType() == MovementMessageJump::GetClassType())
            {
                arSolution.GetLastNode()->SetActionAtNode(BSTSmartPointer<MovementMessage>());
            }
        }
    }
    return result;
}
}   // namespace f4m_142492af0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
