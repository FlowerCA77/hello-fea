#include <filesystem>

#include <TopoDS_Shape.hxx>

namespace fea::geometry {
    void write_step(const TopoDS_Shape &shape, const std::filesystem::path &path);
}
