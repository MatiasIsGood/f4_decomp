// src/f4staging/f4blk_142540000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <math.h>

// @f4 0x142541180
namespace f4m_142541180 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
  void Deallocate();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned);
extern const char DAT_142c49db8[], DAT_142c496c8[];
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  struct Functor {
    const void *table;
    BSScrapArrayAllocator *alloc;
    Functor(BSScrapArrayAllocator *a) : table(DAT_142c49db8), alloc(a) {}
    ~Functor() { table = DAT_142c496c8; }
    operator BSTArrayBase::IAllocatorFunctor &() {
      return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(this);
    }
  };

public:
  BSScrapArray(unsigned reserve) {
    FUN_141b10d00(this);
    Functor functor(this);
    FUN_141b10d50(this, functor, reserve + 1, sizeof(T));
  }
  ~BSScrapArray() {
    if (pBuffer) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  T &operator[](unsigned i) const { return static_cast<T *>(pBuffer)[i]; }
  void Append(const T &point) {
    unsigned index;
    {
      Functor functor(this);
      index = AddUninitialized(functor, uiAllocSize, sizeof(T));
    }
    if (index != ~0u)
      new (&(*this)[index]) T(point);
  }
};
struct BSPathingNode {
  struct {
    NiPoint3 Point;
    char locationData[36];
  } Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct BSPathingSolution {
  char virtualNodes[144];
  PathArray<BSPathingNode> CurrentPathingNodes;
};
struct BSPathingRequest {
  char requestStart[72];
  struct {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    struct {
      NiPoint3 Point;
    } Location;
  } Goal;
};
class BSBezierCurve {
public:
  PathArray<NiPoint3> PointsA;
  float QApproximateLength() const;
};
extern void FUN_141cf7ae0(BSBezierCurve *, BSScrapArray<NiPoint3> const &,
                          unsigned);
class MovementAgentPathFollowerFlight {
  char movementAgent[80];
  struct {
    int ePathFollowerState;
    float fCurveDistanceTraveled;
  } State;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  float fApproximateSolutionDistance, fSolutionDistanceTraveled;
  unsigned uiCurPathNodeIndex, uiLastPathNodeIndex;
  BSBezierCurve Curve;
  void NextCurve(const NiPoint3 &, const NiPoint3 &);
};
// src: PC_PDB_2019 0x142541180
void MovementAgentPathFollowerFlight::NextCurve(
    const NiPoint3 &arMovementLocation, const NiPoint3 &) {
  if (uiCurPathNodeIndex >= spPath->CurrentPathingNodes.size)
    return;
  uiLastPathNodeIndex = uiCurPathNodeIndex;
  BSScrapArray<NiPoint3> controlPoints(spPath->CurrentPathingNodes.size);
  controlPoints.Append(arMovementLocation);
  if (!uiCurPathNodeIndex)
    uiCurPathNodeIndex = 1;
  unsigned count = 8 - controlPoints.size;

  for (unsigned i = 0;
       i < count && uiCurPathNodeIndex < spPath->CurrentPathingNodes.size;
       ++i) {
    const NiPoint3 &point =
        spPath->CurrentPathingNodes[uiCurPathNodeIndex].Location.Point;
    controlPoints.Append(point);
    if (point == spRequest->Goal.Location.Point) {
      ++uiCurPathNodeIndex;
      goto finishCurve;
    }
    ++uiCurPathNodeIndex;
  }
  if (uiCurPathNodeIndex < spPath->CurrentPathingNodes.size &&
      controlPoints.size > 1) {
    const NiPoint3 &last = controlPoints[controlPoints.size - 1];
    const NiPoint3 &next =
        spPath->CurrentPathingNodes[uiCurPathNodeIndex].Location.Point;
    NiPoint3 control = last - (next - last);
    NiPoint3 &prev = controlPoints[controlPoints.size - 2];
    control.z = control.z > prev.z ? control.z : prev.z;
    prev = control;
  }
finishCurve:
  FUN_141cf7ae0(&Curve, controlPoints, 256);
  fSolutionDistanceTraveled += State.fCurveDistanceTraveled;
  if (Curve.PointsA.size &&
      Curve.PointsA[Curve.PointsA.size - 1] == spRequest->Goal.Location.Point)
    fApproximateSolutionDistance =
        fSolutionDistanceTraveled + Curve.QApproximateLength();
  State.fCurveDistanceTraveled = 0;
}
}   // namespace f4m_142541180

// @f4 0x1425419e0
namespace f4m_1425419e0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_,float y_,float z_) : x(x_),y(y_),z(z_) {}
    NiPoint3(const NiPoint3 &p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) { x=p.x; y=p.y; z=p.z; return *this; }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x*s,y*s,z*s); }
    void operator+=(const NiPoint3 &p) { x+=p.x; y+=p.y; z+=p.z; }
    float Unitize() {
        float length=sqrtf(x*x+y*y+z*z);
        if (length>1e-6f) { float s=1.0f/length; x*=s; y*=s; z*=s; }
        else { x=0; y=0; z=0; length=0; } return length;
    }
};
struct RefObject {
    virtual void Destroy(unsigned) throw();
    long refCount;
    void Inc() { _InterlockedIncrement(&refCount); }
    void Dec() throw() { if (!_InterlockedDecrement(&refCount)) Destroy(1); }
};
struct MovementParameters : RefObject { virtual float GetSpeed() const; };
template<class T> struct Ref {
    T *ptr;
    Ref(T *p=0) throw():ptr(p) { if(p) p->Inc(); }
    Ref(const Ref &other) throw():ptr(other.ptr) { if(ptr) ptr->Inc(); }
    ~Ref() throw() { if(ptr) ptr->Dec(); }
    Ref &operator=(const Ref &other) throw() {
        T *old=ptr, *next=other.ptr;
        if(next!=old) { if(next) next->Inc(); ptr=next; if(old) old->Dec(); }
        return *this;
    }
};
class IMovementState;
struct StateMethods {
    void *base[3];
    void (*GetPosition)(IMovementState *,NiPoint3 &);
    void (*GetRotation)(IMovementState *,NiPoint3 &);
    void *movementQueries[13];
    void (*GetParameters)(IMovementState *,Ref<MovementParameters> &);
};
class IMovementState { public: StateMethods *methods; void GetParameters(Ref<MovementParameters> &p) throw() { methods->GetParameters(this,p); } float DenormalizeSpeed(float) const throw(); };
struct BSPathingRequest { char requestData[0x100]; Ref<MovementParameters> spMovementParameters; };
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
class BSPathingLocation {
public:
    NiPoint3 Location;
    void *pNavMesh,*pNavMeshes,*spCell;
    unsigned short usTriangle;
    unsigned char uiFlags,uiClientData;
    BSPathingLocation(const NiPoint3 &,const BSTSmartPointer<BSPathingCell> &) throw();
    ~BSPathingLocation() throw();
    const BSTSmartPointer<BSPathingCell> &GetCell() const throw();
};
struct BSVirtualPathingNode { BSPathingLocation location; void *action; };
struct BSPathingSolution {
    void *base;
    unsigned capacity;
    union { BSVirtualPathingNode *heap; char local[112]; };
    unsigned size;
    const BSVirtualPathingNode &operator[](unsigned index) const {
        return ((capacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode *>(local) : heap)[index];
    }
};
extern NiPoint3 DAT_145c08da0;
extern float FUN_1424e9fa0(const NiPoint3 &) throw();
extern float FUN_1424e9fc0(const NiPoint3 &) throw();
extern char DAT_1438cc980[], DAT_1465946a0[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *,unsigned *) throw();
extern void *FUN_141b0efd0(void *,size_t,unsigned,bool) throw();
class MovementMessage : public RefObject {};
class MovementMessageWarpToLocation : public MovementMessage {
    BSPathingLocation Location;
    NiPoint3 EulerAngles;
public:
    MovementMessageWarpToLocation(const BSPathingLocation &,const NiPoint3 &) throw();
    static __forceinline void *operator new(size_t size) throw() {
        if(DAT_1438cce00!=2) FUN_141b0f450(DAT_1438cc980,&DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980,size,0,false);
    }
    static void operator delete(void *) throw();
};
struct Receiver {
    virtual void base0();
    virtual void base1();
    virtual void Send(const Ref<MovementMessage> &) throw();
    void SendMessage(const Ref<MovementMessage> &m) throw() { Send(m); }
};
struct IMovementControllerRegisterInterface {
    virtual void base0();
    virtual void base1();
    virtual void base2();
    virtual Receiver *Query(const void *);
};
struct MovementPlannerUpdateDataLargeDelta { float delta; };
class MovementAgentPathFollowerFlight {
    char agentBase[16];
    IMovementState *pMovementState;
    char interfaces[56];
    struct { int ePathFollowerState; float fCurveDistanceTraveled; } State;
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    float fApproximateSolutionDistance, fSolutionDistanceTraveled;
    unsigned uiCurPathNodeIndex,uiLastPathNodeIndex;
    char Curve[48]; unsigned MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    void ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &);
};
// src: PC_PDB_2019 0x1425419e0
void MovementAgentPathFollowerFlight::ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &arUpdateData) {
    if (!spRequest->spMovementParameters.ptr) {
        Ref<MovementParameters> spmovementParameters;
        pMovementState->GetParameters(spmovementParameters);
        spRequest->spMovementParameters=spmovementParameters;
    }
    IMovementState *state=pMovementState;
    float distance=state->DenormalizeSpeed(spRequest->spMovementParameters.ptr->GetSpeed())*arUpdateData.delta;
    if (distance>0 && uiCurPathNodeIndex<spPath->size-1) {
        NiPoint3 loc,eulerAngles;
        pMovementState->methods->GetPosition(pMovementState,loc);
        pMovementState->methods->GetRotation(pMovementState,eulerAngles);
        NiPoint3 dir=DAT_145c08da0;
        float length;
        do {
            const NiPoint3 next=(*spPath)[uiCurPathNodeIndex+1].location.Location;
            dir=next-loc;
            length=dir.Unitize();
            if(distance>length) {
                loc=next;
                ++uiCurPathNodeIndex;
                distance-=length;
                if(uiCurPathNodeIndex==spPath->size-1) {
                    State.ePathFollowerState=3;
                    break;
                }
            } else {
                loc+=dir*distance;
                break;
            }
        } while(distance>0);
        if(length>0.1f) {
            eulerAngles.z=FUN_1424e9fa0(dir);
            eulerAngles.x=FUN_1424e9fc0(dir);
        }
        if(pRegisterInterface) {
            Receiver *receiver=pRegisterInterface->Query(DAT_1465946a0);
            if(receiver) {
                Ref<MovementMessage> message=new MovementMessageWarpToLocation(
                    BSPathingLocation(loc,(*spPath)[uiCurPathNodeIndex].location.GetCell()),eulerAngles);
                receiver->SendMessage(Ref<MovementMessage>(message));
            }
        }
    }
}
}   // namespace f4m_1425419e0
