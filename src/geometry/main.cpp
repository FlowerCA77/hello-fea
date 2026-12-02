#include <stdexcept>

#include "cantilever.hpp"
#include "step.hpp"

int main(int argc, char **argv) {
    if (argc != 2)
        throw std::runtime_error("Usage: cantilever_geometry <output.step>");

    fea::cantilever::CantileverParameters p{
        .length = 100.0,
        .width = 10.0,
        .height = 10.0,
    };

    auto shape = fea::cantilever::geometry::make_cantilever(p);

    fea::geometry::write_step(shape, argv[1]);
}
