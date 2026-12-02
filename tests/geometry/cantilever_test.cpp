#include <cmath>
#include <stdexcept>

#include <gtest/gtest.h>

#include <BRepCheck_Analyzer.hxx>
#include <BRepGProp.hxx>
#include <BRepLProp_SLProps.hxx>
#include <BRepTools.hxx>
#include <GProp_GProps.hxx>
#include <Precision.hxx>
#include <Standard_TypeDef.hxx>
#include <TopAbs_Orientation.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>

#include "cantilever.hpp"

using Parameters = fea::cantilever::CantileverParameters;

class CantileverGeometryTest : public testing::Test {
protected:
    Parameters parameters{.length = 1.0, .width = 0.1, .height = 0.1};
    TopoDS_Shape shape;
    void SetUp() override { shape = fea::cantilever::geometry::make_cantilever(parameters); }
};

class CantileverParameterizedTest : public testing::TestWithParam<Parameters> {
protected:
    TopoDS_Shape shape;
    void SetUp() override { shape = fea::cantilever::geometry::make_cantilever(GetParam()); }
};

INSTANTIATE_TEST_SUITE_P(DimensionVariations,
                         CantileverParameterizedTest,
                         testing::Values(Parameters{1.0, 0.1, 0.1},
                                         Parameters{2.0, 0.2, 0.1},
                                         Parameters{0.5, 0.1, 0.2},
                                         Parameters{1.0, 1.0, 1.0},
                                         Parameters{10.0, 0.01, 0.01},
                                         Parameters{100.0, 1.0, 1.0},
                                         Parameters{100.0, 10.0, 10.0},
                                         Parameters{1000.0, 1.0, 1.0},
                                         Parameters{1000.0, 0.1, 0.1},
                                         Parameters{1000.0, 0.01, 0.01}));

TEST_P(CantileverParameterizedTest, ProducesValidSolid) {
    EXPECT_EQ(shape.ShapeType(), TopAbs_SOLID);

    BRepCheck_Analyzer analyzer(shape);
    EXPECT_TRUE(analyzer.IsValid());
}

TEST_P(CantileverParameterizedTest, HasExpectedFaceCount) {
    Standard_Integer count = 0;

    for (TopExp_Explorer exp(shape, TopAbs_FACE); exp.More(); exp.Next())
        ++count;

    EXPECT_EQ(count, 6);
}

TEST_P(CantileverParameterizedTest, HasExpectedVolume) {
    const auto &p = GetParam();

    GProp_GProps props;
    BRepGProp::VolumeProperties(shape, props);

    const double expected = p.length * p.width * p.height;

    EXPECT_TRUE(std::isfinite(props.Mass()));
    EXPECT_GT(props.Mass(), 0.0);
    EXPECT_NEAR(props.Mass(), expected, 1e-9 * expected);
}

TEST(CantileverGeometry, RejectsInvalidLength) {
    const Parameters p{.length = -1.0, .width = 0.1, .height = 0.1};

    EXPECT_THROW(fea::cantilever::geometry::make_cantilever(p), std::invalid_argument);
}

TEST(CantileverGeometry, RejectsInvalidWidth) {
    const Parameters p{.length = 0.1, .width = -1.0, .height = 0.1};

    EXPECT_THROW(fea::cantilever::geometry::make_cantilever(p), std::invalid_argument);
}

TEST(CantileverGeometry, RejectsInvalidHeight) {
    const Parameters p{.length = 0.1, .width = 0.1, .height = -1.0};

    EXPECT_THROW(fea::cantilever::geometry::make_cantilever(p), std::invalid_argument);
}

TEST_F(CantileverGeometryTest, HasOutwardFaceNormals) {
    GProp_GProps solid_props;
    BRepGProp::VolumeProperties(shape, solid_props);
    const gp_Pnt centroid = solid_props.CentreOfMass();

    Standard_Integer face_count = 0;

    for (TopExp_Explorer exp(shape, TopAbs_FACE); exp.More(); exp.Next()) {
        const TopoDS_Face face = TopoDS::Face(exp.Current());
        ++face_count;

        Standard_Real u_min, u_max, v_min, v_max;
        BRepTools::UVBounds(face, u_min, u_max, v_min, v_max);

        const Standard_Real u = (u_min + u_max) / 2.0;
        const Standard_Real v = (v_min + v_max) / 2.0;

        BRepAdaptor_Surface surface(face);
        BRepLProp_SLProps local_props(surface, u, v, 1, Precision::Confusion());

        ASSERT_TRUE(local_props.IsNormalDefined());

        gp_Pnt point = local_props.Value();
        gp_Dir normal = local_props.Normal();

        if (face.Orientation() == TopAbs_REVERSED)
            normal.Reverse();

        const gp_Vec to_outside(centroid, point);
        EXPECT_GT(normal.Dot(to_outside), 0.0);
    }

    EXPECT_EQ(face_count, 6);
}
