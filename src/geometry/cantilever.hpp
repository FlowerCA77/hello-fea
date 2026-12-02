#pragma once

#include <TopoDS_Shape.hxx>

namespace fea::cantilever {
    struct CantileverParameters {
        double length;
        double width;
        double height;
    };

    namespace geometry {
        TopoDS_Shape make_cantilever(const CantileverParameters &p);
    }
} // namespace fea::cantilever
