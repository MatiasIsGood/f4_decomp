// src: PC_PDB_2019 0x1402f4c00
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class NiNode;
class NiExtraData : public NiRefObject {
public:
    BSFixedString m_kName;
};

class NiObjectNET : public NiRefObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    BSFixedString m_kName;
    void* m_spControllers;
    void* m_ppkExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
};

struct ConnectPointParent;

template <> class BSTArray<ConnectPointParent*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef ConnectPointParent* T;
    struct iterator {
        T* p;
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
    };
    T* Data() const { return (T*)data; }
    iterator begin() { iterator it; it.p = 0; if (size) it.p = Data(); return it; }
    T* end() { T* p = 0; if (size) p = Data() + size; return p; }
};

class BSConnectPointParents : public NiExtraData {
public:
    BSTArray<ConnectPointParent*, BSTArrayHeapAllocator> ParentsA;
};

extern BSFixedString DAT_146542bc0;

struct TraverseLambda {
    ConnectPointParent* const* ppParent;
    bool* pbFound;
};

void FUN_1402f54d0(NiAVObject* apRoot, const TraverseLambda& arFunc);

struct ParentLambda {
    NiAVObject* pRoot;
    void operator()(ConnectPointParent* const& rpParent) const {
        bool bFound = false;
        TraverseLambda kFunc = { &rpParent, &bFound };
        FUN_1402f54d0(pRoot, kFunc);
    }
};

class BSConnectPoint {
public:
    template <class F> static bool ForEachParent(NiAVObject* apObject, const F& arFunc);
};

template <> bool BSConnectPoint::ForEachParent<ParentLambda>(NiAVObject* apObject, const ParentLambda& arFunc)
{
    if (apObject) {
        BSConnectPointParents* pParents = (BSConnectPointParents*)apObject->GetExtraData(DAT_146542bc0);
        if (pParents) {
            ParentLambda kFunc = arFunc;
            BSTArray<ConnectPointParent*, BSTArrayHeapAllocator>::iterator it = pParents->ParentsA.begin();
            ConnectPointParent** e = pParents->ParentsA.end();
            for (; it.p != e; ++it)
                kFunc(*it);
            return true;
        }
    }
    return false;
}
