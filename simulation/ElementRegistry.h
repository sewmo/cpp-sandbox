#pragma once
#include <array>
#include "ElementID.h"

struct Element;

class ElementRegistry {
    public:
        static const Element& get(ElementID id);
};