// src/f4staging/f4blk_140520000_0_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x140520230
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140520230 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    explicit BSScrapArray(unsigned count) { InitialReserve(Functor(this), count, sizeof(T)); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void Add(T object) {
        unsigned index = AddUninitialized(Functor(this), capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(object);
    }
};

class NiNode;
class BSTriShape;
class NiObject {
public:
    struct VTable {
        void* beforeIsNode[6];
        NiNode* (*IsNode)(NiObject*);
        void* beforeIsTriShape[3];
        BSTriShape* (*IsTriShape)(NiObject*);
    };
    const VTable* methods;
};
class NiAVObject : public NiObject {
public:
    char sceneState[0x100];
    unsigned long long m_uFlags;
    bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    char renderState[0x10];
};
class NiNode : public NiAVObject {
public:
    struct Children {
        void* allocator;
        NiAVObject** data;
    } m_kChildren;
    void DetachAllChildren();
};
class TESObjectREFR {
public:
    struct VTable {
        void* beforeGet3D[140];
        NiAVObject* (*Get3D)(TESObjectREFR*);
    };
    const VTable* methods;
};
class BSShaderUtil {
public:
    static void CombineObjects(NiNode*, BSScrapArray<BSTriShape*>&, unsigned, bool, unsigned);
};

class NiStream {
public:
    NiStream();
    virtual ~NiStream();
    void InsertObject(NiObject*);
    char streamState[0x6f8 - 8];
};

extern void FUN_14054a150(void* table);
struct BSStreamObjectRefMap {
    void* traits;
    char table[0x30];
    ~BSStreamObjectRefMap() { FUN_14054a150(table); }
    static void operator delete(void* object) { MemoryManager::Instance().Deallocate(object, false); }
};
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};
class BSStream : public NiStream {
public:
    BSStream() { pObjectRefMap = 0; }
    virtual ~BSStream() { delete pObjectRefMap; pObjectRefMap = 0; }
    virtual bool Save(const char* apFileName);
    BSStreamObjectRefMap* pObjectRefMap;
    NiPointer<NiRefObject> spNodeReferences;
};
extern bool DAT_1459da1d1;

struct SCRIPT_PARAMETER;
class ScriptLocals;
class Script {
public:
    static bool SetTargetRefractionFire(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                        Script*, ScriptLocals*, float&, unsigned&);
};

// src: PC_PDB_2019 0x140520230
bool Script::SetTargetRefractionFire(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned& auiOffset) {
    if (apRefObject) {
        BSScrapArray<BSTriShape*> apShapes(4);
        NiAVObject* root = apRefObject->methods->Get3D(apRefObject);
        NiNode* node = root->TestFlag(14) ? root->methods->IsNode(root) : 0;
        for (unsigned i = 0; i < 4; ++i) {
            NiAVObject* child = node->m_kChildren.data[i];
            apShapes.Add(child->methods->IsTriShape(child));
        }
        node->DetachAllChildren();
        BSShaderUtil::CombineObjects(node, apShapes, 4, true, 0);
        BSStream s;
        s.InsertObject(node);
        s.Save("Data\\Meshes\\TestSave.nif");
        DAT_1459da1d1 = !DAT_1459da1d1;
    }
    return true;
}
}   // namespace f4m_140520230
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
