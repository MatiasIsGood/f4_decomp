// src/f4staging/f4blk_141890000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141893c20
namespace f4m_141893c20 {
// src: rebuilt from the listing, the PDB layouts and the PDB line map of hkBaseSystem.cpp (no SDK source ships for hkBaseSystem.cpp)
extern hkSingletonInitNode* DAT_145b06c80;   // hkSingletonInitList

namespace hkBaseSystem {
    void initSingletons();   // the target
}

void hkBaseSystem::initSingletons()
{
    hkArray<hkSingletonInitNode*, hkContainerTempAllocator> again;
    {
        hkSingletonInitNode** prev = &DAT_145b06c80;
        hkSingletonInitNode* node = DAT_145b06c80;
        while (node)
        {
            if (*node->m_value == 0 && node->m_createFunc)
            {
                hkReferencedObject* obj = node->m_createFunc();
                if (obj)
                {
                    *node->m_value = obj;
                }
                else
                {
                    again.pushBack(node);
                    hkSingletonInitNode* cur = *prev;
                    node = node->m_next;
                    cur->m_next = 0;
                    *prev = node;
                    continue;
                }
            }
            prev = &node->m_next;
            node = node->m_next;
        }
        while (again.getSize())
        {
            for (int i = again.getSize() - 1; i >= 0; --i)
            {
                hkSingletonInitNode* n = again[i];
                hkReferencedObject* obj = n->m_createFunc();
                if (obj)
                {
                    *n->m_value = obj;
                    *prev = n;
                    prev = &n->m_next;
                    again.removeAt(i);
                }
            }
        }
    }
}
}   // namespace f4m_141893c20

// @f4 0x141893db0
namespace f4m_141893db0 {
extern hkSingletonInitNode* DAT_145b06c80;

namespace hkBaseSystem
{
// src: PC_PDB_2019 0x141893db0
void quitSingletons()
{
    hkInplaceArray<hkSingletonInitNode*, 128> nodes;
    for (hkSingletonInitNode* node = DAT_145b06c80; node; node = node->m_next) {
        if (*node->m_value && node->m_createFunc) {
            nodes.pushBack(node);
        }
    }

    for (int index = nodes.getSize() - 1; index >= 0; --index) {
        static_cast<hkReferencedObject*>(*nodes[index]->m_value)->removeReference();
        *nodes[index]->m_value = 0;
    }
}
}
}   // namespace f4m_141893db0
