#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeSolid.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepBuilderAPI_Sewing.hxx>
#include <BRepCheck_Analyzer.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Shape.hxx>
#include <TopoDS_Shell.hxx>
#include <TopoDS_Solid.hxx>
#include <TopoDS_Wire.hxx>
#include <gp_Pnt.hxx>

#include "cantilever.hpp"

namespace {
    void validate_parameters(const fea::cantilever::CantileverParameters &p) {
        if (!std::isfinite(p.length) || !std::isfinite(p.width) || !std::isfinite(p.height)) {
            throw std::invalid_argument("Dimensions must be finite");
        }

        if (p.length <= 0.0 || p.width <= 0.0 || p.height <= 0.0) {
            throw std::invalid_argument("Dimensions must be positive");
        }
    }

    TopoDS_Face make_face(const gp_Pnt &p0, const gp_Pnt &p1, const gp_Pnt &p2, const gp_Pnt &p3) {
        TopoDS_Edge e01 = BRepBuilderAPI_MakeEdge(p0, p1);
        TopoDS_Edge e12 = BRepBuilderAPI_MakeEdge(p1, p2);
        TopoDS_Edge e23 = BRepBuilderAPI_MakeEdge(p2, p3);
        TopoDS_Edge e30 = BRepBuilderAPI_MakeEdge(p3, p0);

        BRepBuilderAPI_MakeWire wire_builder(e01, e12, e23, e30);

        if (!wire_builder.IsDone())
            throw std::runtime_error("Failed to construct wire");

        TopoDS_Wire wire = wire_builder.Wire();

        BRepBuilderAPI_MakeFace face_builder(wire);

        if (!face_builder.IsDone())
            throw std::runtime_error("Failed to construct face");

        TopoDS_Face face = face_builder.Face();

        return face;
    }

    TopoDS_Shell make_shell(const std::vector<TopoDS_Face> &faces) {
        BRepBuilderAPI_Sewing sewing;

        for (const auto &face : faces) {
            sewing.Add(face);
        }

        sewing.Perform();

        if (sewing.NbFreeEdges() != 0)
            throw std::runtime_error("Shell contains free edges");

        if (sewing.NbMultipleEdges() != 0)
            throw std::runtime_error("Shell contains multiple edges");

        TopoDS_Shape sewed_shape = sewing.SewedShape();

        if (sewed_shape.ShapeType() != TopAbs_SHELL)
            throw std::runtime_error("Sewing did not produce a shell");

        TopoDS_Shell shell = TopoDS::Shell(sewed_shape);

        return shell;
    }

    TopoDS_Solid make_solid(const TopoDS_Shell &shell) {
        TopoDS_Solid solid = BRepBuilderAPI_MakeSolid(shell);

        BRepCheck_Analyzer analyzer(solid);

        if (!analyzer.IsValid())
            throw std::runtime_error("Invalid B-Rep");

        return solid;
    }

} // namespace

TopoDS_Shape fea::cantilever::geometry::make_cantilever(const fea::cantilever::CantileverParameters &p) {
    validate_parameters(p);

    std::vector<gp_Pnt> points{
        gp_Pnt(0, 0, 0),
        gp_Pnt(p.length, 0, 0),
        gp_Pnt(p.length, p.width, 0),
        gp_Pnt(0, p.width, 0),
        gp_Pnt(0, 0, p.height),
        gp_Pnt(p.length, 0, p.height),
        gp_Pnt(p.length, p.width, p.height),
        gp_Pnt(0, p.width, p.height),
    };

    std::vector<TopoDS_Face> faces = std::vector<TopoDS_Face>(6);

    faces[0] = make_face(points[3], points[2], points[1], points[0]);

    faces[5] = make_face(points[4], points[5], points[6], points[7]);

    for (std::size_t k = 0; k < 4; ++k) {
        faces[k + 1] = make_face(points[k], points[(k + 1) % 4], points[(k + 1) % 4 + 4], points[k + 4]);
    }

    return make_solid(make_shell(faces));
}
