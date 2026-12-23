// src/f4staging/f4blk_141940000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141944610
namespace f4m_141944610 {
class hkStreamReader;
class hkIstream : public hkReferencedObject {
public:
  hkIstream(hkStreamReader *);
  virtual ~hkIstream();
  hkStreamReader *m_reader;
  char m_readState[8];
};
template <class T> class hkTree {
public:
  struct Node {
    Node *firstChild, *nextSibling, *parent;
    T value;
    Node(const T &v) : firstChild(0), nextSibling(0), parent(0), value(v) {}
  };
  Node *root;
  void remove(Node *);
  Node *appendChild(Node *parent, const T &v) {
    void *memory =
        hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
    Node *child = new (reinterpret_cast<hkPlacementNewArg *>(memory)) Node(v);
    child->parent = parent;
    if (parent) {
      if (parent->firstChild) {
        Node *last = parent->firstChild;
        while (last->nextSibling)
          last = last->nextSibling;
        last->nextSibling = child;
      } else
        parent->firstChild = child;
    } else {
      if (root) {
        Node *last = root;
        while (last->nextSibling)
          last = last->nextSibling;
        last->nextSibling = child;
      } else
        root = child;
    }
    return child;
  }
  void clear() {
    if (root) {
      remove(root);
      root = 0;
    }
  }
};
class hkXmlParser : public hkReferencedObject {
public:
  struct Node : hkReferencedObject {
    enum Type { START = 1, END = 2, TEXT = 3 };
    Type type;
  };
  struct StartElement : Node {
    hkStringPtr name;
  };
  struct EndElement : Node {
    hkStringPtr name;
  };
  typedef hkTree<hkRefPtr<Node>> Tree;
  virtual hkResult nextNode(Node **, hkStreamReader *);
  virtual hkResult expandNode(StartElement *, Tree &, hkStreamReader *);
  char parserState[0x10];
  hkStringPtr error;
};
// src: PC_PDB_2019 0x141944610
hkResult hkXmlParser::expandNode(StartElement *start, Tree &tree,
                                 hkStreamReader *reader) {
  hkIstream input(reader);
  tree.clear();
  Tree::Node *parent = tree.appendChild(0, start);
  Node *node = 0;
  while (nextNode(&node, reader) == HK_SUCCESS) {
    if (!node)
      return HK_SUCCESS;
    switch (node->type) {
    case Node::START:
      parent = tree.appendChild(parent, node);
      node->removeReference();
      node = 0;
      break;
    case Node::END: {
      Node *opening = parent->value.val();
      EndElement *closing = static_cast<EndElement *>(node);
      if (opening->type == Node::START) {
        StartElement *element = static_cast<StartElement *>(opening);
        if (element->name != closing->name.cString()) {
          error.printf("Expected tag to end '%s' but got '%s'",
                       element->name.cString(), closing->name.cString());
          return HK_FAILURE;
        }
      }
      if (opening->type != Node::START) {
        error.printf("Unexpected end tag '%s'", closing->name.cString());
        return HK_FAILURE;
      }
      parent = parent->parent;
      delete node;
      if (!parent)
        return HK_SUCCESS;
      break;
    }
    case Node::TEXT:
      tree.appendChild(parent, node);
      node->removeReference();
      node = 0;
      break;
    }
  }
  if (parent) {
    Node *opening = parent->value.val();
    StartElement *element =
        opening->type == Node::START ? static_cast<StartElement *>(opening) : 0;
    error.printf("Missing closing tag of '%s'", element->name.cString());
  }
  return HK_FAILURE;
}
}   // namespace f4m_141944610

// @f4 0x141944d80
namespace f4m_141944d80 {
const char* eatWhite(const char* s);

struct AttrPair {
    hkStringPtr m_name;
    hkStringPtr m_value;
};

static inline bool isWhite(char c) {
    return (c == ' ') || (c == '\t') || (c == '\n') || (c == '\r');
}

hkResult parseAttributes(const char* s, hkArray<AttrPair>& attrs) {
    for (s = eatWhite(s); *s != '\0'; s = eatWhite(s + 1)) {
        AttrPair attr;
        const char* nameStart = s;
        while (!isWhite(*s) && *s != '=') {
            if (*s++ == '\0') {
                return HK_FAILURE;
            }
        }
        attr.m_name.set(nameStart, (int)(s - nameStart));
        s = eatWhite(s);
        if (*s != '=') {
            return HK_FAILURE;
        }
        s = eatWhite(s + 1);
        if (*s != '"') {
            return HK_FAILURE;
        }
        s++;
        const char* valStart = s;
        while (*s != '"') {
            if (*s++ == '\0') {
                return HK_FAILURE;
            }
        }
        attr.m_value.set(valStart, (int)(s - valStart));
        attrs.pushBack(attr);
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141944d80
