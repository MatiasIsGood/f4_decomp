#include "f4_common.h"
#include <functional>

template <class T, class A> class BSTArray;
class BSTArrayHeapAllocator;

namespace BSPlatform
{
    enum BNetResult { BNetResult_None };
    class BSLegalDocument;
}

typedef std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)> LegalCB_142578b50;

// src: PC_PDB_2019 0x142578b50
typedef std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)> CB_142578b50;
template CB_142578b50::function(CB_142578b50&);
