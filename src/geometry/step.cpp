#include <filesystem>
#include <stdexcept>

#include <IFSelect_ReturnStatus.hxx>
#include <STEPControl_StepModelType.hxx>
#include <STEPControl_Writer.hxx>
#include <TopoDS_Shape.hxx>

#include "step.hpp"

void fea::geometry::write_step(const TopoDS_Shape &shape, const std::filesystem::path &path) {
    STEPControl_Writer writer;

    if (writer.Transfer(shape, STEPControl_AsIs) != IFSelect_RetDone)
        throw std::runtime_error("STEP transfer failed");

    if (writer.Write(path.string().c_str()) != IFSelect_RetDone)
        throw std::runtime_error("STEP export failed");
}
