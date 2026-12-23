// src/f4staging/f4blk_140800000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140802140
namespace f4m_140802140 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

struct SubgraphIdentifier {
    uint64_t value;
};
extern "C" void FUN_1414a5bd0(SubgraphIdentifier*);

struct BSIntrusiveRefCounted {
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class AnimationSpeedContour;
class AnimationSpeedInformation {
public:
    bool GetContourForStateMachine(const BSFixedString& stateMachine, BSTSmartPointer<AnimationSpeedContour>& contour) const;
};

namespace AnimationSpeedInformationSingleton {
    const AnimationSpeedInformation* GetSpeedInformationForSubgraph(const SubgraphIdentifier& subgraph);
}

namespace AnimationSystemUtils {
    struct GetContourInformationFunctor {
        bool& found;
        SubgraphIdentifier& subgraph;
        BSFixedString& stateMachine;
    };

    template <class Visitor> struct VisithkbGraphFunctor {
        Visitor& visitor;
    };
}

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSAnimationGraphEvent;

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
};

extern "C" void FUN_140804fe0(
    const BSAnimationGraphManager*,
    const AnimationSystemUtils::VisithkbGraphFunctor<AnimationSystemUtils::GetContourInformationFunctor>&);

class IAnimationGraphManagerHolder {
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

namespace AnimationSystemUtils {
    inline bool GetContourInformation(const IAnimationGraphManagerHolder& holder, SubgraphIdentifier& subgraph,
                                      BSFixedString& stateMachine)
    {
        bool found = false;
        IAnimationGraphManagerHolder::ManagerPtr manager;
        if (holder.GetAnimationGraphManager(manager)) {
            SubgraphIdentifier defaultSubgraph;
            FUN_1414a5bd0(&defaultSubgraph);
            BSFixedString defaultStateMachine;
            GetContourInformationFunctor getInfo = { found, subgraph, stateMachine };
            VisithkbGraphFunctor<GetContourInformationFunctor> visitor = { getInfo };
            FUN_140804fe0(manager.operator->(), visitor);
        }
        return found;
    }

    // src: PDB 1.10.155
    bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& holder,
                                    BSTSmartPointer<AnimationSpeedContour>& contour)
    {
        SubgraphIdentifier subgraph;
        FUN_1414a5bd0(&subgraph);
        BSFixedString stateMachine;
        if (GetContourInformation(holder, subgraph, stateMachine)) {
            const AnimationSpeedInformation* info = AnimationSpeedInformationSingleton::GetSpeedInformationForSubgraph(subgraph);
            return info && info->GetContourForStateMachine(stateMachine, contour);
        }
        return false;
    }
}
}   // namespace f4m_140802140

// @f4 0x1408022c0
namespace f4m_1408022c0 {
class TESForm;

class TESFileContainer {
public:
    void* pFiles;   // meaning unknown
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t  cFormType;
};

class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;   // guess: name; returns the model path string
    static const char* GetModel(TESForm* apForm);
};

class BGSBehaviorGraphModel : public TESModel {
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;
    uint32_t QLength() const;
    const char* pData;
};

class TESNPC : public TESForm {
public:
    void GetBehaviorGraphName(BSFixedString& arName) const;
};

class FixedLengthMemoryManagementPol {};

template <typename T, int N, typename Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0) {}
    bool Set(const char* apSrc, size_t aSize);
    BSStringT& operator+=(const char* apSrc);

    char     acBuffer[N];   // fixed-length storage
    char*    pString;
    uint32_t uiLength;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

namespace FilePathUtilities {
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

class TESRace : public TESForm {
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    BGSBehaviorGraphModel kBehaviorGraph[2];   // guess: name; one per sex, the behavior project
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x1408022c0
bool GetProjectFromForm(const TESForm& arForm, BSStaticStringT<260>& arstrProject)
{
    enum FormType { kRACE = 0x11, kNPC_ = 0x2D };   // guess: names from the record signatures (ENUM_FORM_ID)
    FormType eType = static_cast<FormType>(arForm.cFormType);
    switch (eType) {
    case kNPC_: {
        BSFixedString cname;
        static_cast<const TESNPC&>(arForm).GetBehaviorGraphName(cname);
        arstrProject.Set(cname.QString(), 0);
        return cname.QLength() != 0;
    }
    case kRACE: {
        BSFixedString cname(static_cast<const TESRace&>(arForm).kBehaviorGraph[0].GetModel());
        arstrProject.Set(cname.QString(), 0);
        return cname.QLength() != 0;
    }
    default: {
        const char* pcModel = TESModel::GetModel(const_cast<TESForm*>(&arForm));
        BSStaticStringT<260> kExt;
        bool bFound = false;
        if (FilePathUtilities::SplitExt(pcModel, arstrProject, kExt)) {
            arstrProject += ".hkx";
            bFound = true;
        }
        return bFound;
    }
    }
}
}
}   // namespace f4m_1408022c0

// @f4 0x1408023d0
namespace f4m_1408023d0 {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(BSFixedString &&aRhs);
};
extern bool FUN_141b457e0(const char *apFilePath, BSStaticStringT<260> &arsDirName,
                          BSStaticStringT<260> &arsFileName);
extern int FUN_140046b70(BSStaticStringT<260> *self, const char *apFormat, ...);
extern bool FUN_141b456b0(const char *apDirPathStart, const char *apDirPathEnd,
                          BSStaticStringT<260> &arsReturnPath);
extern bool FUN_141b459d0(const char *apFilePath, BSStaticStringT<260> &arsNormPath,
                          bool abUseBackslashes);
extern const char *DAT_14374b4b8;
extern const char *DAT_14374b4a0;
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
}
// src: PC_PDB_2019 0x1408023d0
bool AnimationSystemUtils::GetPotentialFirstPersonProject(
    const char *apRaceFormProject, BSFixedString &arFirstPersonProject) {
  const char *suffix = DAT_14374b4b8;
  BSStaticStringT<260> filepath;
  BSStaticStringT<260> thirdPersonFilename;
  BSStaticStringT<260> temp;
  BSStaticStringT<260> graphName;
  bool result = false;
  if (strlen(apRaceFormProject) && suffix && strlen(suffix) &&
      FUN_141b457e0(apRaceFormProject, filepath, thirdPersonFilename)) {
    if (FUN_141b457e0(filepath.c_str(), temp, filepath)) {
      FUN_140046b70(&graphName, "%s_%s", filepath.c_str(), suffix);
      if (FUN_141b456b0(temp.c_str(), filepath.c_str(), filepath) &&
          FUN_141b456b0(filepath.c_str(), DAT_14374b4a0, filepath) &&
          FUN_141b456b0(filepath.c_str(), graphName.c_str(), filepath) &&
          FUN_141b459d0(filepath.c_str(), filepath, true)) {
        arFirstPersonProject = BSFixedString(filepath.c_str());
        result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_1408023d0

// @f4 0x140802770
namespace f4m_140802770 {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString();
  BSFixedString(const char *apString);
  ~BSFixedString();
  const char *QString() const;
  BSFixedString &operator=(const char *apString);
};
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName);
bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension);
bool Join(const char *apDirPathStart, const char *apDirPathEnd, BSStaticStringT<260> &arsReturnPath);
}
namespace AnimationFileLookupSingleton {
bool GetProjectRootBehavior(const BSFixedString &arProject, BSFixedString &arRootBehavior);
}
namespace AnimationSystemUtils {
bool GetRootBehaviorFilenameFromProject(const char *apProjectFilename, BSFixedString &arFilePath);
}
// src: PC_PDB_2019 0x140802770
bool AnimationSystemUtils::GetRootBehaviorFilenameFromProject(const char *apProjectFilename,
                                                              BSFixedString &arFilePath) {
  BSStaticStringT<260> dirName;
  BSStaticStringT<260> fileName;
  BSStaticStringT<260> rootPath;
  bool result = false;
  if (FilePathUtilities::SplitPath(apProjectFilename, dirName, fileName)) {
    const char *pFile = fileName.c_str();
    const char *pDir = dirName.c_str();
    bool found = false;
    {
      BSStaticStringT<260> rootName;
      BSStaticStringT<260> extension;
      FilePathUtilities::SplitExt(pFile, rootName, extension);
      BSFixedString projectName(rootName.c_str());
      BSFixedString rootBehaviorName;
      if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectName, rootBehaviorName)) {
        FilePathUtilities::Join(pDir, rootBehaviorName.QString(), rootPath);
        found = true;
      }
    }
    if (found) {
      arFilePath = rootPath.c_str();
      result = true;
    }
  }
  return result;
}
}   // namespace f4m_140802770

// @f4 0x140802910
namespace f4m_140802910 {
// src: PC_PDB_2019 0x140802910 (AnimationSystemUtils::GetRootBehaviorFilenameFromProject, Shared/Animation/AnimationSystemUtils.cpp)

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 00
};

// src: PC_PDB_2019 (BSStringT<char,260,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;        // 108
    uint16_t sLen;     // 110
    uint16_t sMaxLen;  // 112
};

// src: PC_PDB_2019 (BSStaticStringT<N>, 280 bytes)
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    void* pData;
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arsName, BSStaticStringT<260>& arsExtension);
    bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arsResult);
}

namespace AnimationFileLookupSingleton
{
    bool GetProjectRootBehavior(const BSFixedString& arProjectName, BSFixedString& arRootBehavior);
}

namespace AnimationSystemUtils
{
    bool GetRootBehaviorFilenameFromProject(const char* apRootDir, const char* apProjectFilename, BSStaticStringT<260>& arsFilePath);
}

bool AnimationSystemUtils::GetRootBehaviorFilenameFromProject(const char* apRootDir, const char* apProjectFilename, BSStaticStringT<260>& arsFilePath)
{
    BSStaticStringT<260> projectName;
    BSStaticStringT<260> extention;
    bool result = false;
    FilePathUtilities::SplitExt(apProjectFilename, projectName, extention);
    BSFixedString projectNameFixed(projectName.c_str());
    BSFixedString rootBehaviorName;
    if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectNameFixed, rootBehaviorName)) {
        FilePathUtilities::Join(apRootDir, rootBehaviorName.QString(), arsFilePath);
        result = true;
    }
    return result;
}
}   // namespace f4m_140802910

// @f4 0x140802a30
namespace f4m_140802a30 {
struct RefObj_140802a30
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ref_140802a30
{
    Ref_140802a30() throw() : ptr(0) {}
    ~Ref_140802a30() throw()
    {
        RefObj_140802a30* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    RefObj_140802a30* ptr;
};

struct Functor_140802a30
{
    uint8_t* flag;
};

void FUN_140804e60(RefObj_140802a30* object, Functor_140802a30* functor) throw();

class Source_140802a30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Get(RefObj_140802a30** out);
};

class Owner_140802a30
{
public:
    uint8_t FUN_140802a30();

    char pad00[0x48];
    Source_140802a30 source;    // 0x48
};

uint8_t Owner_140802a30::FUN_140802a30()
{
    uint8_t result = 0;
    Ref_140802a30 object;
    if (source.Get(&object.ptr))
    {
        Functor_140802a30 functor;
        uint8_t flag = result;
        functor.flag = &flag;
        FUN_140804e60(object.ptr, &functor);
        result = flag;
    }
    return result;
}
}   // namespace f4m_140802a30

// @f4 0x140802eb0
namespace f4m_140802eb0 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of a scope under a memory context.
struct Unknown140802eb0ContextScope {
    Unknown140802eb0ContextScope(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown140802eb0ContextScope() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.
// src: f4decomp_symbols.json
extern const void* DAT_142c62ea8[];
extern const void* DAT_142c496c8[];

// The pooled string handle.  src: f4decomp_symbols.json (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocator<32>)
class Unknown140802eb0Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        const char* localStrings[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown140802eb0Functor {
    const void* const* vtable;
    Unknown140802eb0Allocator* allocator;
};

// A BSTSmallArray of up to four strings kept in place.
class Unknown140802eb0Array {
public:
    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    BSFixedString* GetData() { return static_cast<BSFixedString*>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    void Add(const BSFixedString& item)
    {
        Unknown140802eb0Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BSFixedString* slot = GetData() + index;
            if (slot) {
                new (slot) BSFixedString(item);
            }
        }
    }

    Unknown140802eb0Allocator allocator;
    BSTArrayBase base;
};

// The singletons the animation system sets up.  src: f4decomp_symbols.json (constructors)
class AnimationClipDataSingleton {
public:
    AnimationClipDataSingleton();
};
class BGSSynchronizedAnimationManager {
public:
    BGSSynchronizedAnimationManager();
};
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    BGSGamebryoSequenceGeneratorHolderSingleton();
};
class BSLimbIKModifierUtility {
public:
    BSLimbIKModifierUtility();
};
class BGSAnimationSubGraphDataSingleton {
public:
    BGSAnimationSubGraphDataSingleton();
};
class BSiStateTaggingListenerSingleton {
public:
    BSiStateTaggingListenerSingleton();
};
class BSStateMachineCallbackSingleton {
public:
    BSStateMachineCallbackSingleton();
};

// src: f4decomp_symbols.json (the InitSDM functions)
namespace AnimationFileLookupSingleton {
    void InitSDM();
}
namespace AnimationEventLookupSingleton {
    void InitSDM();
}
namespace DynamicIdleDataSingleton {
    void InitSDM();
}
class BGSFootIkRaycastInterfaceDB {
public:
    static void InitSDM();
};
class BSBehaviorGraphSwapSingleton {
public:
    static void InitSDM();
};
class BSSubBehaviorGraphSingleton {
public:
    static void InitSDM();
};
namespace BSBehaviorGraphSwapUtils {
    void InitSDM();
}
namespace AnimationSpeedInformationConcreteClasses {
    void InitSDM();
}
namespace AnimationSpeedInformationSingleton {
    void InitSDM();
}
namespace AnimationStanceDataUtils {
    void InitSDM();
}
namespace AnimationStanceDataSingleton {
    void InitSDM();
}

// src: f4decomp_symbols.json
void SharedObject_EnsureCreated();
void BShkVisibilityControllerForceRef();

// src: f4decomp_symbols.json (hkbRagdollDriver::setPhysicsToAnimationScale)
class hkbRagdollDriver {
public:
    static void setPhysicsToAnimationScale(float scale);
};

// An event sent to an animation graph.  src: f4decomp_symbols.json (BSAnimationGraphEvent)
struct BSAnimationGraphEvent {
    BSFixedString name;
};

namespace AnimationSystemUtils {
    // src: f4decomp_symbols.json
    const BSAnimationGraphEvent& QMotionDrivenEvent();
    const BSAnimationGraphEvent& QAnimationDrivenEvent();
    const BSAnimationGraphEvent& QAllowRotationEvent();

    void InitSDM();
}

// The singleton instances and their storage.
extern AnimationClipDataSingleton* DAT_1458d0770;
extern AnimationClipDataSingleton DAT_145a58630;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern BGSSynchronizedAnimationManager DAT_145a58770;
extern BGSGamebryoSequenceGeneratorHolderSingleton* DAT_145a58618;
extern BGSGamebryoSequenceGeneratorHolderSingleton DAT_145a58760;
extern BGSGamebryoSequenceGeneratorHolderSingleton* DAT_145b06798;
extern BSLimbIKModifierUtility* DAT_145a58620;
extern BSLimbIKModifierUtility DAT_145a587c0;
extern BSLimbIKModifierUtility* DAT_145b067a0;
extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;
extern BGSAnimationSubGraphDataSingleton DAT_145a58700;
extern BSiStateTaggingListenerSingleton* DAT_145a58608;
extern BSiStateTaggingListenerSingleton DAT_145a586e0;
extern BSiStateTaggingListenerSingleton* DAT_145b06788;
extern BSStateMachineCallbackSingleton* DAT_145a58610;
extern BSStateMachineCallbackSingleton DAT_145a586f0;
extern BSStateMachineCallbackSingleton* DAT_145b06790;

// The physics-to-animation scale of ragdolls.
extern float DAT_14374b400;

// Animation graph event names, and the array they are collected in.
extern Unknown140802eb0Array DAT_14374b468;
extern BSFixedString DAT_1458d5310;
extern BSFixedString DAT_1458d5318;
extern BSFixedString DAT_1458d5320;
extern BSFixedString DAT_1458d5328;

// Creates the singletons of the animation system, each under its own memory context, and collects the names of the
// animation graph events.
// src: PC_PDB_2019 0x140802eb0
void AnimationSystemUtils::InitSDM()
{
    {
        Unknown140802eb0ContextScope context(0x75);
        if (!DAT_1458d0770) {
            DAT_1458d0770 = new (&DAT_145a58630) AnimationClipDataSingleton;
        }
    }
    {
        Unknown140802eb0ContextScope context(0x76);
        AnimationFileLookupSingleton::InitSDM();
    }
    {
        Unknown140802eb0ContextScope context(0x77);
        if (!DAT_1459d7608) {
            DAT_1459d7608 = new (&DAT_145a58770) BGSSynchronizedAnimationManager;
        }
    }
    {
        Unknown140802eb0ContextScope context(0x78);
        AnimationEventLookupSingleton::InitSDM();
        DynamicIdleDataSingleton::InitSDM();
    }
    Unknown140802eb0ContextScope context(0x73);
    if (!DAT_145a58618) {
        DAT_145a58618 = new (&DAT_145a58760) BGSGamebryoSequenceGeneratorHolderSingleton;
    }
    DAT_145b06798 = DAT_145a58618;
    BGSFootIkRaycastInterfaceDB::InitSDM();
    if (!DAT_145a58620) {
        DAT_145a58620 = new (&DAT_145a587c0) BSLimbIKModifierUtility;
    }
    DAT_145b067a0 = DAT_145a58620;
    if (!DAT_1458ced70) {
        DAT_1458ced70 = new (&DAT_145a58700) BGSAnimationSubGraphDataSingleton;
    }
    SharedObject_EnsureCreated();
    BSBehaviorGraphSwapSingleton::InitSDM();
    BSSubBehaviorGraphSingleton::InitSDM();
    BSBehaviorGraphSwapUtils::InitSDM();
    if (!DAT_145a58608) {
        DAT_145a58608 = new (&DAT_145a586e0) BSiStateTaggingListenerSingleton;
    }
    DAT_145b06788 = DAT_145a58608;
    AnimationSpeedInformationConcreteClasses::InitSDM();
    AnimationSpeedInformationSingleton::InitSDM();
    AnimationStanceDataUtils::InitSDM();
    AnimationStanceDataSingleton::InitSDM();
    if (!DAT_145a58610) {
        DAT_145a58610 = new (&DAT_145a586f0) BSStateMachineCallbackSingleton;
    }
    DAT_145b06790 = DAT_145a58610;
    BShkVisibilityControllerForceRef();
    hkbRagdollDriver::setPhysicsToAnimationScale(DAT_14374b400);
    QMotionDrivenEvent();
    QAnimationDrivenEvent();
    QAllowRotationEvent();
    DAT_14374b468.Add(DAT_1458d5310);
    DAT_14374b468.Add(DAT_1458d5318);
    DAT_14374b468.Add(DAT_1458d5320);
    DAT_14374b468.Add(DAT_1458d5328);
}
}   // namespace f4m_140802eb0
