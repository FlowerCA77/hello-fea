#include <TopoDS_Shape.hxx>
#include <filesystem>

namespace fea::geometry {
    void write_step(const TopoDS_Shape &shape, const std::filesystem::path &path);
}
